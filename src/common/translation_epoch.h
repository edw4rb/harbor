// SPDX-FileCopyrightText: Copyright 2026 edw4rb
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <atomic>

#include "common/common_types.h"

namespace Common {

namespace Detail {
inline std::atomic<u64> translation_epoch{1};
}

/// Changes every time a GPU or device memory mapping changes, so that translations can be cached.
[[nodiscard]] inline u64 TranslationEpoch() noexcept {
    return Detail::translation_epoch.load(std::memory_order_acquire);
}

/// Must be called after changing a mapping, never before.
inline void AdvanceTranslationEpoch() noexcept {
    Detail::translation_epoch.fetch_add(1, std::memory_order_acq_rel);
}

} // namespace Common
