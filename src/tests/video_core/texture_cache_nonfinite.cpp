// SPDX-FileCopyrightText: Copyright 2026 tobagin
// SPDX-License-Identifier: GPL-3.0-or-later

#include <array>
#include <cstring>
#include <span>

#include <catch2/catch_test_macros.hpp>

#include "common/common_types.h"
#include "video_core/surface.h"
#include "video_core/texture_cache/util.h"

namespace {

template <typename T, size_t N>
std::array<u8, sizeof(T) * N> ToBytes(const std::array<T, N>& values) {
    std::array<u8, sizeof(T) * N> bytes{};
    std::memcpy(bytes.data(), values.data(), bytes.size());
    return bytes;
}

template <typename T, size_t N>
std::array<T, N> FromBytes(const std::array<u8, sizeof(T) * N>& bytes) {
    std::array<T, N> values{};
    std::memcpy(values.data(), bytes.data(), bytes.size());
    return values;
}

} // namespace

TEST_CASE("HasNonFiniteTexels and ClearNonFiniteTexels handle B10G11R11_FLOAT", "[video_core]") {
    using VideoCore::Surface::PixelFormat;

    // 1.0 in 11-bit float: exponent 15 (0x0f << 6 = 0x3c0), mantissa 0
    // 1.0 in 10-bit float: exponent 15 (0x0f << 5 = 0x1e0), mantissa 0
    constexpr u32 finite_r = 0x3c0u;
    constexpr u32 finite_g = 0x3c0u << 11;
    constexpr u32 finite_b = 0x1e0u << 22;
    constexpr u32 all_finite = finite_r | finite_g | finite_b;

    constexpr u32 nan_r = (0x7c1u) | finite_g | finite_b;
    constexpr u32 inf_g = finite_r | (0x7c0u << 11) | finite_b;
    constexpr u32 nan_b = finite_r | finite_g | (0x3e1u << 22);

    auto clean_bytes = ToBytes<u32, 2>({all_finite, 0u});
    REQUIRE_FALSE(VideoCommon::HasNonFiniteTexels(PixelFormat::B10G11R11_FLOAT, clean_bytes));

    auto dirty_bytes = ToBytes<u32, 4>({all_finite, nan_r, inf_g, nan_b});
    REQUIRE(VideoCommon::HasNonFiniteTexels(PixelFormat::B10G11R11_FLOAT, dirty_bytes));

    VideoCommon::ClearNonFiniteTexels(PixelFormat::B10G11R11_FLOAT, dirty_bytes);
    REQUIRE_FALSE(VideoCommon::HasNonFiniteTexels(PixelFormat::B10G11R11_FLOAT, dirty_bytes));

    const auto cleaned = FromBytes<u32, 4>(dirty_bytes);
    CHECK(cleaned[0] == all_finite);
    CHECK(cleaned[1] == (finite_g | finite_b));
    CHECK(cleaned[2] == (finite_r | finite_b));
    CHECK(cleaned[3] == (finite_r | finite_g));
}

TEST_CASE("HasNonFiniteTexels and ClearNonFiniteTexels handle R16G16B16A16_FLOAT", "[video_core]") {
    using VideoCore::Surface::PixelFormat;

    constexpr u16 one = 0x3c00u;
    constexpr u16 neg_two = 0xc000u;
    constexpr u16 pos_inf = 0x7c00u;
    constexpr u16 neg_inf = 0xfc00u;
    constexpr u16 qnan = 0x7e00u;
    constexpr u16 neg_nan = 0xfe01u;

    auto clean_bytes = ToBytes<u16, 4>({one, neg_two, 0x0000u, one});
    REQUIRE_FALSE(VideoCommon::HasNonFiniteTexels(PixelFormat::R16G16B16A16_FLOAT, clean_bytes));

    auto dirty_bytes = ToBytes<u16, 8>({one, pos_inf, neg_inf, qnan, neg_nan, neg_two, 0x0000u, one});
    REQUIRE(VideoCommon::HasNonFiniteTexels(PixelFormat::R16G16B16A16_FLOAT, dirty_bytes));

    VideoCommon::ClearNonFiniteTexels(PixelFormat::R16G16B16A16_FLOAT, dirty_bytes);
    REQUIRE_FALSE(VideoCommon::HasNonFiniteTexels(PixelFormat::R16G16B16A16_FLOAT, dirty_bytes));

    const auto cleaned = FromBytes<u16, 8>(dirty_bytes);
    CHECK(cleaned[0] == one);
    CHECK(cleaned[1] == 0u);
    CHECK(cleaned[2] == 0u);
    CHECK(cleaned[3] == 0u);
    CHECK(cleaned[4] == 0u);
    CHECK(cleaned[5] == neg_two);
    CHECK(cleaned[6] == 0u);
    CHECK(cleaned[7] == one);
}

TEST_CASE("HasNonFiniteTexels ignores non-target formats", "[video_core]") {
    using VideoCore::Surface::PixelFormat;

    auto bytes = ToBytes<u32, 2>({0xffffffffu, 0x7fc00000u});
    CHECK_FALSE(VideoCommon::HasNonFiniteTexels(PixelFormat::A8B8G8R8_UNORM, bytes));
    CHECK_FALSE(VideoCommon::HasNonFiniteTexels(PixelFormat::R32G32B32A32_FLOAT, bytes));
    VideoCommon::ClearNonFiniteTexels(PixelFormat::A8B8G8R8_UNORM, bytes);
    const auto unchanged = FromBytes<u32, 2>(bytes);
    CHECK(unchanged[0] == 0xffffffffu);
    CHECK(unchanged[1] == 0x7fc00000u);
}
