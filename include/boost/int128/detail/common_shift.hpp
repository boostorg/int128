// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_DETAIL_COMMON_SHIFT_HPP
#define BOOST_INT128_DETAIL_COMMON_SHIFT_HPP

#include <boost/int128/detail/config.hpp>

#ifndef BOOST_INT128_BUILD_MODULE

#include <cstdint>

#endif

// The native 128-bit shifts and the MSVC intrinsics keep loops over these types scalar
// on x86-64. Emulating SHLD/SHRD with only 0..63 bit counts lets the compiler vectorize.
// ARM64 keeps the previous paths: a NEON register holds only one 128-bit value.
#if defined(__x86_64__) && !defined(_WIN32) && (defined(__clang__) || defined(__GNUC__))
#  define BOOST_INT128_HAS_VECTORIZABLE_SHIFT
#endif

namespace boost {
namespace int128 {
namespace detail {

// Two-word result of a 128-bit shift spelled for the vectorizer
struct shift_words
{
    std::uint64_t high;
    std::uint64_t low;
};

// All-ones mask when bit 6 of the count is set, else zero. Selects the high half
// of a 128-bit shift without a branch so AVX2 loops can blend instead of diverge.
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr std::uint64_t shift_half_mask(const std::uint64_t bits) noexcept
{
    return UINT64_C(0) - static_cast<std::uint64_t>((bits & 64U) != 0U);
}

// Left shift of (high, low) by bits in 0..127. Counts of 128 or more are undefined
// for the operators, as with the builtins. Emulates SHLD so every shift count stays in 0..63.
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr shift_words u128_shl_words(
    const std::uint64_t high, const std::uint64_t low, std::uint64_t bits) noexcept
{
    const auto amount {bits & 63U};
    const auto shifted_high {(high << amount) | ((low >> 1) >> (63U - amount))};
    const auto shifted_low {low << amount};
    const auto mask {shift_half_mask(bits)};

    return shift_words{(shifted_high & ~mask) | (shifted_low & mask), shifted_low & ~mask};
}

// Logical right shift of (high, low) by bits in 0..127. Emulates SHRD.
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr shift_words u128_shr_words(
    const std::uint64_t high, const std::uint64_t low, std::uint64_t bits) noexcept
{
    const auto amount {bits & 63U};
    const auto shifted_high {high >> amount};
    const auto shifted_low {(low >> amount) | ((high << 1) << (63U - amount))};
    const auto mask {shift_half_mask(bits)};

    return shift_words{shifted_high & ~mask, (shifted_low & ~mask) | (shifted_high & mask)};
}

// Arithmetic right shift of (high, low) by bits in 0..127. Emulates SHRD with sign fill.
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr shift_words i128_shr_words(
    const std::uint64_t high, const std::uint64_t low, std::uint64_t bits) noexcept
{
    const auto amount {bits & 63U};
    const auto signed_high {static_cast<std::int64_t>(high)};
    const auto shifted_high {static_cast<std::uint64_t>(signed_high >> amount)};
    const auto shifted_low {(low >> amount) | ((high << 1) << (63U - amount))};
    const auto sign_fill {static_cast<std::uint64_t>(signed_high >> 63)};
    const auto mask {shift_half_mask(bits)};

    return shift_words{(shifted_high & ~mask) | (sign_fill & mask),
                       (shifted_low & ~mask) | (shifted_high & mask)};
}

} // namespace detail
} // namespace int128
} // namespace boost

#endif // BOOST_INT128_DETAIL_COMMON_SHIFT_HPP
