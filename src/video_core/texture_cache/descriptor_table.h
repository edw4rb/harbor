// SPDX-FileCopyrightText: Copyright 2026 Eden Emulator Project
// SPDX-License-Identifier: GPL-3.0-or-later

// SPDX-FileCopyrightText: Copyright 2020 yuzu Emulator Project
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <algorithm>
#include <vector>

#include "common/alignment.h"
#include "common/common_types.h"
#include "common/div_ceil.h"
#include "common/assert.h"
#include "video_core/host_page_cache.h"
#include "video_core/memory_manager.h"
#include "video_core/rasterizer_interface.h"

namespace VideoCommon {

/// Guest descriptors seen so far, each with the host object it was resolved to
template <typename T, typename Id>
class DescriptorTable {
public:
    struct Slot {
        T descriptor;
        Id id;
    };

    [[nodiscard]] bool Synchronize(GPUVAddr gpu_addr, u32 limit) noexcept {
        bool ret = !(current_gpu_addr == gpu_addr && current_limit == limit);
        if (ret) {
            Refresh(gpu_addr, limit);
        }
        return ret;
    }

    void Invalidate() noexcept {
        std::ranges::fill(read_descriptors, 0);
    }

    /// Returns the slot of a descriptor and whether it is new or changed in guest memory. The
    /// caller has to store the resolved id of new descriptors.
    template <typename PageCache>
    [[nodiscard]] std::pair<Slot&, bool> Read(PageCache& page_cache,
                                              Tegra::MemoryManager const& gpu_memory,
                                              u32 index) noexcept {
        DEBUG_ASSERT(index <= current_limit);
        const GPUVAddr gpu_addr = current_gpu_addr + index * sizeof(T);
        Slot& slot = slots[index];
        const bool is_known = (read_descriptors[index / 64] & (1ULL << (index % 64))) != 0;
        const u8* const host = page_cache.Find(gpu_memory, gpu_addr, sizeof(T));
        if (is_known && host != nullptr && IsSame(slot.descriptor, host)) [[likely]] {
            return {slot, false};
        }
        return {slot, Update(gpu_memory, gpu_addr, index)};
    }

    void Refresh(GPUVAddr gpu_addr, u32 limit) noexcept {
        current_gpu_addr = gpu_addr;
        current_limit = limit;
        // Mario Brothership reallocates a lot of times, so use aggressive pre-alloc sizes
        // std::vector<T> by default uses quadratic growth, but that isn't even enough to satisfy brothership
        const size_t num_descriptors = ((limit + 0x80000) & (~0x7ffff)) + 1;
        size_t old_size = read_descriptors.size();
        read_descriptors.resize(Common::DivCeil(num_descriptors, 64U));
        old_size = (std::min)(old_size, read_descriptors.size());
        std::fill(read_descriptors.begin(), read_descriptors.begin() + old_size, 0);
        //
        slots.resize(num_descriptors);
    }

private:
    /// Compares in place, this runs for every texture of every draw
    [[nodiscard]] static bool IsSame(const T& descriptor, const u8* host) noexcept {
        static_assert(sizeof(descriptor.raw) == sizeof(T) && sizeof(descriptor.raw[0]) == 8);
        u64 difference = 0;
        for (size_t i = 0; i < descriptor.raw.size(); ++i) {
            u64 value;
            std::memcpy(&value, host + i * sizeof(u64), sizeof(u64));
            difference |= value ^ descriptor.raw[i];
        }
        return difference == 0;
    }

    /// Reads a descriptor that is unknown, changed or not plainly mapped. Returns true if it is new.
    [[nodiscard]] bool Update(Tegra::MemoryManager const& gpu_memory, GPUVAddr gpu_addr,
                              u32 index) noexcept {
        T descriptor;
        gpu_memory.ReadBlockUnsafe(gpu_addr, std::addressof(descriptor), sizeof(T));
        Slot& slot = slots[index];
        u64& word = read_descriptors[index / 64];
        const u64 bit = 1ULL << (index % 64);
        if ((word & bit) != 0 && descriptor == slot.descriptor) {
            return false;
        }
        word |= bit;
        slot.descriptor = descriptor;
        return true;
    }

public:
    std::vector<u64> read_descriptors;
    std::vector<Slot> slots;
    GPUVAddr current_gpu_addr{};
    u32 current_limit{};
};

} // namespace VideoCommon
