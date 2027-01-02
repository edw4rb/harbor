// SPDX-FileCopyrightText: Copyright 2026 edw4rb
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <atomic>

#include "common/common_types.h"

namespace VideoCommon {

namespace Detail {
inline std::atomic<u64> descriptor_epoch{1};
}

/// While this does not change, a texture or sampler descriptor that was already resolved gives the
/// same result again, and the image behind it needs no work before being sampled.
///
/// The guest GPU caches descriptors, so guests have to invalidate those caches after changing one
/// that may be in use. The epoch also advances with every submission and semaphore wait, as the
/// guest CPU can't safely change a descriptor the GPU uses without synchronizing with either.
[[nodiscard]] inline u64 DescriptorEpoch() noexcept {
    return Detail::descriptor_epoch.load(std::memory_order_acquire);
}

/// Must be called after a change that can alter the result of resolving a descriptor.
inline void AdvanceDescriptorEpoch() noexcept {
    Detail::descriptor_epoch.fetch_add(1, std::memory_order_acq_rel);
}

} // namespace VideoCommon
