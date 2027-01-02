// SPDX-FileCopyrightText: Copyright 2026 edw4rb
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <array>
#include <cstddef>
#include <cstring>
#include <memory>

#include "common/common_types.h"
#include "common/translation_epoch.h"

namespace VideoCommon {

/// Remembers where guest GPU pages live in host memory, for code that reads many small values on
/// every draw. Only the location is remembered: the contents are always read from guest memory.
/// Any change to a mapping discards every entry. Not thread safe, the owner must serialize access.
template <size_t NUM_ENTRIES = 1024>
class HostPageCache {
    static_assert((NUM_ENTRIES & (NUM_ENTRIES - 1)) == 0);

    static constexpr u64 GUEST_PAGE_BITS = 12;
    static constexpr u64 GUEST_PAGE_SIZE = 1ULL << GUEST_PAGE_BITS;
    static constexpr u64 GUEST_PAGE_MASK = GUEST_PAGE_SIZE - 1;

    struct Entry {
        u64 epoch{}; ///< Zero is never a valid epoch
        u64 page{};
        u64 space{};
        const u8* host{};
    };

public:
    /// Returns a host pointer to the guest range, or null when the range crosses a page or is not
    /// plainly mapped. Callers must fall back to a regular read then.
    template <typename MemoryManager>
    [[nodiscard]] const u8* Find(const MemoryManager& gpu_memory, u64 gpu_addr,
                                 size_t size) noexcept {
        const u64 offset = gpu_addr & GUEST_PAGE_MASK;
        if (offset + size > GUEST_PAGE_SIZE) [[unlikely]] {
            return nullptr;
        }
        const u64 page = gpu_addr >> GUEST_PAGE_BITS;
        // Has to be read before translating: a mapping that changes meanwhile leaves an entry with
        // an old epoch, which the next lookup discards.
        const u64 epoch = Common::TranslationEpoch();
        const u64 space = gpu_memory.GetID();
        Entry& entry = (*entries)[page & (NUM_ENTRIES - 1)];
        if (entry.epoch != epoch || entry.page != page || entry.space != space) [[unlikely]] {
            const u8* const host = gpu_memory.TranslatePage(page << GUEST_PAGE_BITS);
            if (host == nullptr) {
                return nullptr;
            }
            entry = Entry{.epoch = epoch, .page = page, .space = space, .host = host};
        }
        return entry.host + offset;
    }

    /// Same result as MemoryManager::Read
    template <typename T, typename MemoryManager>
    [[nodiscard]] T Read(const MemoryManager& gpu_memory, u64 gpu_addr) noexcept {
        if (const u8* const host = Find(gpu_memory, gpu_addr, sizeof(T))) [[likely]] {
            T value;
            std::memcpy(&value, host, sizeof(T));
            return value;
        }
        return gpu_memory.template Read<T>(gpu_addr);
    }

    /// Reads for a single draw. Values that share a page are found without a lookup.
    template <typename MemoryManager>
    class Reader {
    public:
        explicit Reader(HostPageCache& cache_, const MemoryManager& gpu_memory_) noexcept
            : cache{cache_}, gpu_memory{gpu_memory_} {}

        template <typename T>
        [[nodiscard]] T Read(u64 gpu_addr) noexcept {
            const u64 offset = gpu_addr & GUEST_PAGE_MASK;
            if ((gpu_addr >> GUEST_PAGE_BITS) != page || offset + sizeof(T) > GUEST_PAGE_SIZE)
                [[unlikely]] {
                const u8* const found = cache.Find(gpu_memory, gpu_addr, sizeof(T));
                if (found == nullptr) {
                    return gpu_memory.template Read<T>(gpu_addr);
                }
                page = gpu_addr >> GUEST_PAGE_BITS;
                host = found - offset;
            }
            T value;
            std::memcpy(&value, host + offset, sizeof(T));
            return value;
        }

    private:
        HostPageCache& cache;
        const MemoryManager& gpu_memory;
        u64 page{~0ULL};
        const u8* host{};
    };

private:
    std::unique_ptr<std::array<Entry, NUM_ENTRIES>> entries{
        std::make_unique<std::array<Entry, NUM_ENTRIES>>()};
};

} // namespace VideoCommon
