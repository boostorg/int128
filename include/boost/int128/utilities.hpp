// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_UTILITIES_HPP
#define BOOST_INT128_UTILITIES_HPP

#include <boost/int128/int128.hpp>
#include <boost/int128/bit.hpp>
#include <boost/int128/detail/config.hpp>

#ifndef BOOST_INT128_BUILD_MODULE

#include <cstddef>
#include <cstdint>
#include <limits>
#include <type_traits>

#endif

namespace boost {
namespace int128 {

namespace detail {

// Modular addition for 128-bit operands assuming 0 <= a, b < m
BOOST_INT128_HOST_DEVICE constexpr uint128 addmod(const uint128 a, const uint128 b, const uint128 m) noexcept
{
    const uint128 s {a + b};

    if (s < a || s >= m)
    {
        return s - m;
    }

    return s;
}

// Modular multiplication via shift-and-add for the full 128-bit modulus case
BOOST_int128EST_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 mulmod_shift(uint128 a, uint128 b, const uint128 m) noexcept
{
    uint128 result {0};

    while (b != 0U)
    {
        if (static_cast<bool>(b.low & 1U))
        {
            result = addmod(result, a, m);
        }

        a = addmod(a, a, m);
        b >>= 1;
    }

    return result;
}

// Modular multiplication when the modulus fits in 64 bits
BOOST_INT128_HOST_DEVICE constexpr std::uint64_t mulmod_word(const std::uint64_t a, const std::uint64_t b, const std::uint64_t m) noexcept
{
    return ((uint128{a} * uint128{b}) % uint128{m}).low;
}

} // namespace detail

// Computes (base ^ exp) mod m using fast modular exponentiation with
// optimizations specific to the boost::int128 library types
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 powm(uint128 base, uint128 exp, const uint128 m) noexcept
{
    if (BOOST_INT128_UNLIKELY(m == 0U))
    {
        return uint128{0};
    }

    if (m == 1U)
    {
        return uint128{0};
    }

    if (exp == 0U)
    {
        return uint128{1};
    }

    base %= m;

    if (base == 0U)
    {
        return uint128{0};
    }

    // Power-of-two modulus: reduction is just a bitmask.
    if (has_single_bit(m))
    {
        const uint128 mask {m - 1U};
        uint128 result {1};

        while (exp != 0U)
        {
            if (static_cast<bool>(exp.low & 1U))
            {
                result = (result * base) & mask;
            }

            base = (base * base) & mask;
            exp >>= 1;
        }

        return result;
    }

    // Modulus fits in 64 bits: stay in 64-bit lanes.
    if (m.high == 0U)
    {
        const auto mm {m.low};
        std::uint64_t result {1};
        auto b {base.low};

        while (exp != 0U)
        {
            if (static_cast<bool>(exp.low & 1U))
            {
                result = detail::mulmod_word(result, b, mm);
            }

            b = detail::mulmod_word(b, b, mm);
            exp >>= 1;
        }

        return uint128{result};
    }

    // General 128-bit modulus: shift-and-add for each squaring keeps every
    // intermediate strictly below m without needing a 256-bit product.
    uint128 result {1};

    while (exp != 0U)
    {
        if (static_cast<bool>(exp.low & 1U))
        {
            result = detail::mulmod_shift(result, base, m);
        }

        base = detail::mulmod_shift(base, base, m);
        exp >>= 1;
    }

    return result;
}

// Signed overload. Returns the non-negative residue in [0, m)
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 powm(const int128 base, const int128 exp, const int128 m) noexcept
{
    if (BOOST_INT128_UNLIKELY(m <= 0 || exp < 0))
    {
        return int128{0};
    }

    const uint128 um {static_cast<uint128>(m)};

    uint128 ub {};

    if (base.signed_high() < 0)
    {
        const uint128 magnitude {static_cast<uint128>(abs(base))};
        const uint128 r {magnitude % um};
        ub = r == 0U ? uint128{0} : um - r;
    }
    else
    {
        ub = static_cast<uint128>(base) % um;
    }

    return static_cast<int128>(powm(ub, static_cast<uint128>(exp), um));
}

// Computes base^exp using exponentiation by squaring. The result is reduced
// modulo 2^128, mirroring the wrap-around behavior of operator*.
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 ipow(uint128 base, std::uint64_t exp) noexcept
{
    uint128 result {1};

    while (exp != 0U)
    {
        if (static_cast<bool>(exp & 1U))
        {
            result *= base;
        }

        exp >>= 1;

        if (exp != 0U)
        {
            base *= base;
        }
    }

    return result;
}

// Signed overload. Wraps modulo 2^128 on overflow, matching operator*.
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 ipow(int128 base, std::uint64_t exp) noexcept
{
    int128 result {1};

    while (exp != 0U)
    {
        if (static_cast<bool>(exp & 1U))
        {
            result *= base;
        }

        exp >>= 1;

        if (exp != 0U)
        {
            base *= base;
        }
    }

    return result;
}

// Integer square root: returns floor(sqrt(n)).
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 isqrt(const uint128 n) noexcept
{
    if (n < 2U)
    {
        return n;
    }

    // 2^ceil(bit_width(n)/2) is the smallest power of two whose square exceeds n.
    uint128 x {uint128{1} << ((bit_width(n) + 1) / 2)};

    while (true)
    {
        const uint128 y {(x + n / x) >> 1};

        if (y >= x)
        {
            return x;
        }

        x = y;
    }
}

// Signed overload. Negative inputs are documented to return 0.
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 isqrt(const int128 n) noexcept
{
    if (BOOST_INT128_UNLIKELY(n < 0))
    {
        return int128{0};
    }

    return static_cast<int128>(isqrt(static_cast<uint128>(n)));
}

namespace detail {

// The C23 checked integer macros accept any integer type for their operands
// except bool, plain char, enumerated types, and bit-precise (_BitInt) types.
template <typename T>
struct valid_checked_type : std::integral_constant<bool, std::is_integral<T>::value &&
                                                         !std::is_same<T, bool>::value &&
                                                         !std::is_same<T, char>::value> {};

template <>
struct valid_checked_type<int128> : std::true_type {};

template <>
struct valid_checked_type<uint128> : std::true_type {};

// Widen an integer operand to its 128-bit two's complement bit pattern, returned as a uint128
template <typename T>
BOOST_INT128_HOST_DEVICE constexpr uint128 ckd_widen(const T value) noexcept
{
    BOOST_INT128_IF_CONSTEXPR (std::numeric_limits<T>::is_signed)
    {
        return static_cast<uint128>(static_cast<int128>(value));
    }
    else
    {
        return static_cast<uint128>(value);
    }
}

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4324) // Follow structs are padded
#endif

// Sign and magnitude of an operand together with its 128-bit two's complement
// image. magnitude is the absolute value; negative records the sign.
struct ckd_operand
{
    uint128 raw;
    uint128 magnitude;
    bool negative;
};

// Exact signed sum of two operands given as (magnitude, sign). carry marks a
// 129th bit, which no 128-bit or narrower target can represent.
struct ckd_sum_result
{
    uint128 magnitude;
    bool negative;
    bool carry;
};

#ifdef _MSC_VER
#pragma warning(pop)
#endif

template <typename T>
BOOST_INT128_HOST_DEVICE constexpr ckd_operand ckd_decompose(const T value) noexcept
{
    const uint128 raw {ckd_widen(value)};
    const bool negative {std::numeric_limits<T>::is_signed && ((raw >> 127) != 0U)};
    return ckd_operand{raw, negative ? uint128{0} - raw : raw, negative};
}

BOOST_INT128_HOST_DEVICE constexpr ckd_sum_result ckd_signed_sum(const uint128 a_magnitude, const bool a_negative,
                                                                 const uint128 b_magnitude, const bool b_negative) noexcept
{
    if (a_negative == b_negative)
    {
        // Equal signs: magnitudes add and may overflow into a 129th bit.
        const uint128 magnitude {a_magnitude + b_magnitude};
        return ckd_sum_result{magnitude, a_negative, magnitude < a_magnitude};
    }

    // Opposite signs: the smaller magnitude is subtracted and never carries.
    if (a_magnitude >= b_magnitude)
    {
        return ckd_sum_result{a_magnitude - b_magnitude, a_negative, false};
    }

    return ckd_sum_result{b_magnitude - a_magnitude, b_negative, false};
}

// Whether a result of the given sign and magnitude fits in T1. exceeds_width
// forces overflow when the true magnitude does not even fit in 128 bits.
template <typename T1>
BOOST_INT128_HOST_DEVICE constexpr bool ckd_overflows(const uint128 magnitude, const bool negative, const bool exceeds_width) noexcept
{
    if (exceeds_width)
    {
        return true;
    }

    const uint128 max_magnitude {static_cast<uint128>((std::numeric_limits<T1>::max)())};

    if (negative)
    {
        const uint128 min_magnitude {std::numeric_limits<T1>::is_signed ? max_magnitude + uint128{1} : uint128{0}};
        return magnitude > min_magnitude;
    }

    return magnitude > max_magnitude;
}

// Builtin 128-bit types keep their real width even if numeric_limits is unspecialized.
template <typename T>
struct ckd_is_signed : std::integral_constant<bool, std::numeric_limits<T>::is_signed> {};

template <typename T>
struct ckd_digits : std::integral_constant<int, std::numeric_limits<T>::digits> {};

template <typename T>
struct ckd_is_builtin_128 : std::false_type {};

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

template <>
struct ckd_is_signed<builtin_i128> : std::true_type {};

template <>
struct ckd_is_signed<builtin_u128> : std::false_type {};

template <>
struct ckd_digits<builtin_i128> : std::integral_constant<int, 127> {};

template <>
struct ckd_digits<builtin_u128> : std::integral_constant<int, 128> {};

template <>
struct ckd_is_builtin_128<builtin_i128> : std::true_type {};

template <>
struct ckd_is_builtin_128<builtin_u128> : std::true_type {};

#endif

template <typename T2, typename T3>
struct ckd_wider_digits : std::integral_constant<int,
    (ckd_digits<T2>::value > ckd_digits<T3>::value) ? ckd_digits<T2>::value : ckd_digits<T3>::value> {};

// Every sum of a T2 and a T3 fits in T1.
// The sum needs one more bit than the wider operand.
// An unsigned result cannot represent a negative operand.
template <typename T1, typename T2, typename T3>
struct ckd_add_never_overflows : std::integral_constant<bool,
    (ckd_digits<T1>::value > ckd_wider_digits<T2, T3>::value) &&
    (ckd_is_signed<T1>::value || (!ckd_is_signed<T2>::value && !ckd_is_signed<T3>::value))> {};

// Every difference a - b fits in T1.
// Some difference is negative, so T1 is signed.
// Two unsigned operands fit when T1 is at least as wide as the wider one.
// A signed operand needs one extra bit.
template <typename T1, typename T2, typename T3>
struct ckd_sub_never_overflows : std::integral_constant<bool,
    ckd_is_signed<T1>::value &&
    ((!ckd_is_signed<T2>::value && !ckd_is_signed<T3>::value)
        ? (ckd_digits<T1>::value >= ckd_wider_digits<T2, T3>::value)
        : (ckd_digits<T1>::value > ckd_wider_digits<T2, T3>::value))> {};

// Every product fits in T1.
// Unsigned operands need digits(T1) >= digits(T2) + digits(T3).
// Two signed operands need a strictly wider product: min * min is a power of two.
// A mixed pair can be negative, so T1 is signed and the product width is enough.
template <typename T1, typename T2, typename T3>
struct ckd_mul_never_overflows
{
    static constexpr int product_digits {ckd_digits<T2>::value + ckd_digits<T3>::value};
    static constexpr bool both_unsigned {!ckd_is_signed<T2>::value && !ckd_is_signed<T3>::value};
    static constexpr bool both_signed {ckd_is_signed<T2>::value && ckd_is_signed<T3>::value};

    static constexpr bool value {
        both_unsigned ? (product_digits <= ckd_digits<T1>::value) :
        (ckd_is_signed<T1>::value &&
            (both_signed ? (product_digits < ckd_digits<T1>::value) : (product_digits <= ckd_digits<T1>::value)))};
};

enum ckd_fast_route
{
    ckd_fast_trivial,
    ckd_fast_unsigned_same,
    ckd_fast_signed_same,
    ckd_fast_general
};

// Same-type builtin 128-bit values stay on the general path. Their operators
// already are the operation, and numeric_limits is not portable for them.
template <typename T1, typename T2, typename T3, bool NeverOverflows>
struct ckd_route : std::integral_constant<int,
    NeverOverflows ? static_cast<int>(ckd_fast_trivial) :
    ((std::is_same<T1, T2>::value && std::is_same<T1, T3>::value && !ckd_is_builtin_128<T1>::value)
        ? (ckd_is_signed<T1>::value ? static_cast<int>(ckd_fast_signed_same) : static_cast<int>(ckd_fast_unsigned_same))
        : static_cast<int>(ckd_fast_general))> {};

// Two's-complement wrap. Signed overflow is undefined, so the bits are added as unsigned.
template <typename T, std::enable_if_t<std::is_same<T, int128>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr T ckd_wrap_add(const T a, const T b) noexcept
{
    return static_cast<T>(static_cast<uint128>(a) + static_cast<uint128>(b));
}

template <typename T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr T ckd_wrap_add(const T a, const T b) noexcept
{
    using unsigned_type = std::make_unsigned_t<T>;
    const unsigned_type bits {static_cast<unsigned_type>(static_cast<unsigned_type>(a) + static_cast<unsigned_type>(b))};
    return static_cast<T>(bits);
}

template <typename T, std::enable_if_t<std::is_same<T, int128>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr T ckd_wrap_sub(const T a, const T b) noexcept
{
    return static_cast<T>(static_cast<uint128>(a) - static_cast<uint128>(b));
}

template <typename T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr T ckd_wrap_sub(const T a, const T b) noexcept
{
    using unsigned_type = std::make_unsigned_t<T>;
    const unsigned_type bits {static_cast<unsigned_type>(static_cast<unsigned_type>(a) - static_cast<unsigned_type>(b))};
    return static_cast<T>(bits);
}

template <typename T, std::enable_if_t<std::is_same<T, int128>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr T ckd_wrap_mul(const T a, const T b) noexcept
{
    return static_cast<T>(static_cast<uint128>(a) * static_cast<uint128>(b));
}

template <typename T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr T ckd_wrap_mul(const T a, const T b) noexcept
{
    using unsigned_type = std::make_unsigned_t<T>;
    const unsigned_type bits {static_cast<unsigned_type>(static_cast<unsigned_type>(a) * static_cast<unsigned_type>(b))};
    return static_cast<T>(bits);
}

template <int Route>
struct ckd_add_dispatch;

template <>
struct ckd_add_dispatch<ckd_fast_trivial>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const T1 x {static_cast<T1>(a)};
        const T1 y {static_cast<T1>(b)};
        *result = static_cast<T1>(x + y);
        return false;
    }
};

template <>
struct ckd_add_dispatch<ckd_fast_unsigned_same>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const T1 x {static_cast<T1>(a)};
        const T1 y {static_cast<T1>(b)};
        *result = static_cast<T1>(x + y);
        return *result < x;
    }
};

template <>
struct ckd_add_dispatch<ckd_fast_signed_same>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const T1 x {static_cast<T1>(a)};
        const T1 y {static_cast<T1>(b)};
        const T1 limit_max {(std::numeric_limits<T1>::max)()};
        const T1 limit_min {(std::numeric_limits<T1>::min)()};

        bool overflow {false};

        if (x >= 0 && y >= 0)
        {
            overflow = x > limit_max - y;
        }
        else if (x < 0 && y < 0)
        {
            overflow = x < limit_min - y;
        }

        *result = ckd_wrap_add(x, y);
        return overflow;
    }
};

template <>
struct ckd_add_dispatch<ckd_fast_general>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const auto op_a {ckd_decompose(a)};
        const auto op_b {ckd_decompose(b)};

        // The modular sum of the widened images is the exact sum mod 2^128, which
        // is all the wrapped result needs for any target no wider than 128 bits.
        *result = static_cast<T1>(op_a.raw + op_b.raw);

        const auto sum {ckd_signed_sum(op_a.magnitude, op_a.negative, op_b.magnitude, op_b.negative)};
        return ckd_overflows<T1>(sum.magnitude, sum.negative, sum.carry);
    }
};

template <int Route>
struct ckd_sub_dispatch;

template <>
struct ckd_sub_dispatch<ckd_fast_trivial>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const T1 x {static_cast<T1>(a)};
        const T1 y {static_cast<T1>(b)};
        *result = static_cast<T1>(x - y);
        return false;
    }
};

template <>
struct ckd_sub_dispatch<ckd_fast_unsigned_same>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const T1 x {static_cast<T1>(a)};
        const T1 y {static_cast<T1>(b)};
        *result = static_cast<T1>(x - y);
        return x < y;
    }
};

template <>
struct ckd_sub_dispatch<ckd_fast_signed_same>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const T1 x {static_cast<T1>(a)};
        const T1 y {static_cast<T1>(b)};
        const T1 limit_max {(std::numeric_limits<T1>::max)()};
        const T1 limit_min {(std::numeric_limits<T1>::min)()};

        bool overflow {false};

        if (x >= 0 && y < 0)
        {
            overflow = x > limit_max + y;
        }
        else if (x < 0 && y >= 0)
        {
            overflow = x < limit_min + y;
        }

        *result = ckd_wrap_sub(x, y);
        return overflow;
    }
};

template <>
struct ckd_sub_dispatch<ckd_fast_general>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const auto op_a {ckd_decompose(a)};
        const auto op_b {ckd_decompose(b)};

        *result = static_cast<T1>(op_a.raw - op_b.raw);

        // a - b is a + (-b): negating b flips its sign while keeping its magnitude.
        const auto difference {ckd_signed_sum(op_a.magnitude, op_a.negative, op_b.magnitude, !op_b.negative)};
        return ckd_overflows<T1>(difference.magnitude, difference.negative, difference.carry);
    }
};

template <int Route>
struct ckd_mul_dispatch;

template <>
struct ckd_mul_dispatch<ckd_fast_trivial>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const T1 x {static_cast<T1>(a)};
        const T1 y {static_cast<T1>(b)};
        *result = static_cast<T1>(x * y);
        return false;
    }
};

template <>
struct ckd_mul_dispatch<ckd_fast_unsigned_same>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const T1 x {static_cast<T1>(a)};
        const T1 y {static_cast<T1>(b)};
        *result = static_cast<T1>(x * y);

        if (x == 0U || y == 0U)
        {
            return false;
        }

        return y > ((std::numeric_limits<T1>::max)() / x);
    }
};

template <>
struct ckd_mul_dispatch<ckd_fast_signed_same>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const T1 x {static_cast<T1>(a)};
        const T1 y {static_cast<T1>(b)};
        const T1 limit_max {(std::numeric_limits<T1>::max)()};
        const T1 limit_min {(std::numeric_limits<T1>::min)()};

        *result = ckd_wrap_mul(x, y);

        if (x == 0 || y == 0)
        {
            return false;
        }

        if (x > 0)
        {
            if (y > 0)
            {
                return x > limit_max / y;
            }

            return y < limit_min / x;
        }

        if (y > 0)
        {
            return x < limit_min / y;
        }

        // Both negative. min / -1 is undefined, and min times any negative overflows.
        if (x == limit_min || y == limit_min)
        {
            return true;
        }

        return x < limit_max / y;
    }
};

template <>
struct ckd_mul_dispatch<ckd_fast_general>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const auto op_a {ckd_decompose(a)};
        const auto op_b {ckd_decompose(b)};

        *result = static_cast<T1>(op_a.raw * op_b.raw);

        // The product magnitude needs more than 128 bits exactly when it exceeds
        // UINT128_MAX. Dividing the maximum by one magnitude tests that without
        // forming a 256-bit product.
        const bool exceeds_width {op_a.magnitude != 0U &&
                                  op_b.magnitude > ((std::numeric_limits<uint128>::max)() / op_a.magnitude)};

        const uint128 product_magnitude {op_a.magnitude * op_b.magnitude};
        const bool product_negative {op_a.negative != op_b.negative};

        return ckd_overflows<T1>(product_magnitude, product_negative, exceeds_width);
    }
};

} // namespace detail

// Checked addition following the C23 <stdckdint.h> ckd_add contract.
//
// Computes a + b as if both operands were represented in a signed integer
// type of infinite range and then converts that exact result to the type
// pointed to by result. *result always receives the exact result wrapped
// around to the width of *result. Returns false when *result represents the
// exact mathematical sum, and true when the sum did not fit and wrap-around
// occurred.
BOOST_INT128_EXPORT template <typename T1, typename T2, typename T3>
BOOST_INT128_HOST_DEVICE constexpr bool ckd_add(T1* result, const T2 a, const T3 b) noexcept
{
    static_assert(detail::valid_checked_type<T1>::value &&
                  detail::valid_checked_type<T2>::value &&
                  detail::valid_checked_type<T3>::value,
                  "ckd_add operands must be integer types other than bool and plain char.");

    return detail::ckd_add_dispatch<
        detail::ckd_route<T1, T2, T3, detail::ckd_add_never_overflows<T1, T2, T3>::value>::value>::call(result, a, b);
}

// Checked subtraction following the C23 <stdckdint.h> ckd_sub contract.
//
// Behaves as ckd_add for a - b: *result receives the exact difference wrapped
// to its width, and the return value reports whether that difference did not
// fit.
BOOST_INT128_EXPORT template <typename T1, typename T2, typename T3>
BOOST_INT128_HOST_DEVICE constexpr bool ckd_sub(T1* result, const T2 a, const T3 b) noexcept
{
    static_assert(detail::valid_checked_type<T1>::value &&
                  detail::valid_checked_type<T2>::value &&
                  detail::valid_checked_type<T3>::value,
                  "ckd_sub operands must be integer types other than bool and plain char.");

    return detail::ckd_sub_dispatch<
        detail::ckd_route<T1, T2, T3, detail::ckd_sub_never_overflows<T1, T2, T3>::value>::value>::call(result, a, b);
}

// Checked multiplication following the C23 <stdckdint.h> ckd_mul contract.
//
// Computes a * b as if both operands had infinite range, stores the result
// wrapped to the width of *result, and returns true when the exact product did
// not fit.
BOOST_INT128_EXPORT template <typename T1, typename T2, typename T3>
BOOST_INT128_HOST_DEVICE constexpr bool ckd_mul(T1* result, const T2 a, const T3 b) noexcept
{
    static_assert(detail::valid_checked_type<T1>::value &&
                  detail::valid_checked_type<T2>::value &&
                  detail::valid_checked_type<T3>::value,
                  "ckd_mul operands must be integer types other than bool and plain char.");

    return detail::ckd_mul_dispatch<
        detail::ckd_route<T1, T2, T3, detail::ckd_mul_never_overflows<T1, T2, T3>::value>::value>::call(result, a, b);
}

namespace detail {

// See: https://eel.is/c++draft/utility.intcmp
// [Note 1: These function templates cannot be used to compare byte, char, char8_t, char16_t, char32_t, wchar_t, and bool. end note]
template <typename T>
struct valid_comparison_type
{
    static constexpr bool value = std::is_integral<T>::value &&
                                  !std::is_same<T, char>::value &&
                                      !std::is_same<T, char16_t>::value &&
                                          !std::is_same<T, char32_t>::value &&
                                              !std::is_same<T, wchar_t>::value &&
                                                  !std::is_same<T, bool>::value
                                                    #if defined(__cpp_char8_t)
                                                    && !std::is_same<T, char8_t>::value
                                                    #endif
                                                    #if defined(__cpp_lib_byte) && __cpp_lib_byte >= 201603L
                                                    && !std::is_same<T, std::byte>::value
                                                    #endif
    ;
};

template <typename T>
BOOST_INT128_INLINE_CONSTEXPR bool is_valid_comparison_type_v = valid_comparison_type<T>::value;

// Allow the builtins to be used when available
template <typename T>
BOOST_INT128_INLINE_CONSTEXPR bool is_int128_type_v = std::is_same<T, int128>::value ||
                                                      std::is_same<T, uint128>::value
    #if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)
                                                      || std::is_same<T, builtin_i128>::value
                                                      || std::is_same<T, builtin_u128>::value
    #endif
                                                      ;

template <typename T>
BOOST_INT128_INLINE_CONSTEXPR bool is_valid_comparison_operand_v = is_valid_comparison_type_v<T> ||
                                                                   is_int128_type_v<T>;

// Maps the builtin 128-bit types onto the library equivalents
template <typename T>
struct comparison_canonical
{
    using type = T;
};

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

template <>
struct comparison_canonical<builtin_i128>
{
    using type = int128;
};

template <>
struct comparison_canonical<builtin_u128>
{
    using type = uint128;
};

#endif

template <typename T>
using comparison_canonical_t = typename comparison_canonical<T>::type;

template <typename T>
BOOST_INT128_HOST_DEVICE constexpr comparison_canonical_t<T> canonical_comparison_operand(const T value) noexcept
{
    return static_cast<comparison_canonical_t<T>>(value);
}

// Builtin 128-bit types share the signedness of the library type they map to.
template <typename T, typename U>
struct comparison_same_signedness : std::integral_constant<bool,
    std::numeric_limits<comparison_canonical_t<T>>::is_signed ==
    std::numeric_limits<comparison_canonical_t<U>>::is_signed>
{};

template <typename T, typename U>
BOOST_INT128_INLINE_CONSTEXPR bool comparison_same_signedness_v = comparison_same_signedness<T, U>::value;

// True when every value of T is representable in R, so in_range is constantly true.
// Same signedness needs R at least as wide. An unsigned T needs a strictly wider signed R.
template <typename R, typename T>
struct in_range_is_trivial
{
    using target_type = comparison_canonical_t<R>;
    using source_type = comparison_canonical_t<T>;

    static constexpr bool target_signed {std::numeric_limits<target_type>::is_signed};
    static constexpr bool source_signed {std::numeric_limits<source_type>::is_signed};
    static constexpr int target_digits {std::numeric_limits<target_type>::digits};
    static constexpr int source_digits {std::numeric_limits<source_type>::digits};

    static constexpr bool value {
        (target_signed == source_signed && target_digits >= source_digits) ||
        (target_signed && !source_signed && target_digits > source_digits)};
};

template <typename R, typename T>
BOOST_INT128_INLINE_CONSTEXPR bool in_range_is_trivial_v = in_range_is_trivial<R, T>::value;

// Identical types compare with their own operators. MSVC's std::_Signed128 and std::_Unsigned128
// are excluded: std::_Base128's operators are ambiguous with the library's mixed overloads.
template <typename T, typename U>
struct comparison_uses_own_operator : std::is_same<T, U> {};

#ifdef BOOST_INT128_HAS_MSVC_INT128

template <>
struct comparison_uses_own_operator<builtin_i128, builtin_i128> : std::false_type {};

template <>
struct comparison_uses_own_operator<builtin_u128, builtin_u128> : std::false_type {};

#endif

template <typename T, typename U>
BOOST_INT128_INLINE_CONSTEXPR bool comparison_uses_own_operator_v = comparison_uses_own_operator<T, U>::value;

// Identical type: operator== is already mathematical equality.
template <typename T, typename U, std::enable_if_t<comparison_same_signedness_v<T, U> && comparison_uses_own_operator_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_equal_impl(const T lhs, const U rhs) noexcept
{
    return lhs == rhs;
}

// Same signedness otherwise. Compare the canonical values so a builtin
// 128-bit operand and the library type share one operator.
template <typename T, typename U, std::enable_if_t<comparison_same_signedness_v<T, U> && !comparison_uses_own_operator_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_equal_impl(const T lhs, const U rhs) noexcept
{
    return canonical_comparison_operand(lhs) == canonical_comparison_operand(rhs);
}

// Opposite signedness: equality of the (sign, magnitude) decompositions.
template <typename T, typename U, std::enable_if_t<!comparison_same_signedness_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_equal_impl(const T lhs, const U rhs) noexcept
{
    const auto a {ckd_decompose(canonical_comparison_operand(lhs))};
    const auto b {ckd_decompose(canonical_comparison_operand(rhs))};

    return (a.negative == b.negative) && (a.magnitude == b.magnitude);
}

// Identical type: operator< is already the mathematical order.
template <typename T, typename U, std::enable_if_t<comparison_same_signedness_v<T, U> && comparison_uses_own_operator_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_less_impl(const T lhs, const U rhs) noexcept
{
    return lhs < rhs;
}

// Same signedness otherwise. Compare the canonical values so a builtin
// 128-bit operand and the library type share one operator.
template <typename T, typename U, std::enable_if_t<comparison_same_signedness_v<T, U> && !comparison_uses_own_operator_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_less_impl(const T lhs, const U rhs) noexcept
{
    return canonical_comparison_operand(lhs) < canonical_comparison_operand(rhs);
}

// Opposite signedness: order the (sign, magnitude) decompositions.
template <typename T, typename U, std::enable_if_t<!comparison_same_signedness_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_less_impl(const T lhs, const U rhs) noexcept
{
    const auto a {ckd_decompose(canonical_comparison_operand(lhs))};
    const auto b {ckd_decompose(canonical_comparison_operand(rhs))};

    if (a.negative != b.negative)
    {
        return a.negative;
    }

    return a.negative ? (a.magnitude > b.magnitude) : (a.magnitude < b.magnitude);
}

template <typename T, typename U>
BOOST_INT128_INLINE_CONSTEXPR bool enable_comparison_v = is_valid_comparison_operand_v<T> &&
                                                        is_valid_comparison_operand_v<U> &&
                                                        (is_int128_type_v<T> || is_int128_type_v<U>);

} // namespace detail

// C++26 integer comparison functions (https://eel.is/c++draft/utility.intcmp)
// extended to the library and builtin 128-bit types and available from C++14.

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::enable_comparison_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_equal(const T lhs, const U rhs) noexcept
{
    return detail::cmp_equal_impl(lhs, rhs);
}

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::enable_comparison_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_not_equal(const T lhs, const U rhs) noexcept
{
    return !detail::cmp_equal_impl(lhs, rhs);
}

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::enable_comparison_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_less(const T lhs, const U rhs) noexcept
{
    return detail::cmp_less_impl(lhs, rhs);
}

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::enable_comparison_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_greater(const T lhs, const U rhs) noexcept
{
    return detail::cmp_less_impl(rhs, lhs);
}

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::enable_comparison_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_less_equal(const T lhs, const U rhs) noexcept
{
    return !detail::cmp_less_impl(rhs, lhs);
}

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::enable_comparison_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_greater_equal(const T lhs, const U rhs) noexcept
{
    return !detail::cmp_less_impl(lhs, rhs);
}

// Whether t is representable in the target type R.
// Every value of T fits in R, so the check is a constant and emits no comparison.
BOOST_INT128_EXPORT template <typename R, typename T, std::enable_if_t<detail::enable_comparison_v<R, T> && detail::in_range_is_trivial_v<R, T>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool in_range(const T) noexcept
{
    return true;
}

// Whether t is representable in the target type R.
BOOST_INT128_EXPORT template <typename R, typename T, std::enable_if_t<detail::enable_comparison_v<R, T> && !detail::in_range_is_trivial_v<R, T>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool in_range(const T t) noexcept
{
    using limits = std::numeric_limits<detail::comparison_canonical_t<R>>;

    return !detail::cmp_less_impl(t, (limits::min)()) &&
           !detail::cmp_less_impl((limits::max)(), t);
}

} // namespace int128
} // namespace boost

#endif // BOOST_INT128_UTILITIES_HPP
