// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

// Out-of-line byte loops selected by BOOST_INT128_OPTIMIZE_FOR_SIZE (see config.hpp).
// On targets that emulate 64-bit arithmetic, such as 8-bit AVR, inlining the word-based
// operators costs hundreds of bytes per use, mostly for moving 16-byte values through registers.
// Each routine here exists once and works in place on the bytes of its operands, so that a call
// site only passes addresses. They run only at run time; constant evaluation keeps the default code.

#ifndef BOOST_INT128_DETAIL_SIZE_CORES_HPP
#define BOOST_INT128_DETAIL_SIZE_CORES_HPP

#include <boost/int128/detail/config.hpp>
#include <boost/int128/detail/traits.hpp>

// The parameter type of the 128-bit by 128-bit operators: a reference when the compact routines are
// in use, so that the operands are not copied to the stack just to be passed by address
#ifdef BOOST_INT128_SIZE_CORES
#  define BOOST_INT128_SIZE_ARG(T) const T&
#else
#  define BOOST_INT128_SIZE_ARG(T) const T
#endif

// At run time with the compact routines in use, returns the expression from the enclosing function.
// probe is an operand, used to recognize constant evaluation. It expands to nothing otherwise, which
// leaves the default code untouched, so it is written without a trailing semicolon.
#ifdef BOOST_INT128_SIZE_CORES
#  define BOOST_INT128_SIZE_RETURN(probe, ...) if (!BOOST_INT128_IS_CONSTANT_EVALUATED(probe)) { return __VA_ARGS__; }
#else
#  define BOOST_INT128_SIZE_RETURN(probe, ...)
#endif

#ifdef BOOST_INT128_SIZE_CORES

#ifndef BOOST_INT128_BUILD_MODULE

#include <cstdint>
#include <cstring>
#include <type_traits>

#endif

namespace boost {
namespace int128 {
namespace detail {

// The object representation of a value, least significant byte first. Reading and writing it
// through unsigned char is well defined for these trivially copyable types.
template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE unsigned char* value_bytes(T& value) noexcept
{
    return reinterpret_cast<unsigned char*>(&value);
}

template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE const unsigned char* value_bytes(const T& value) noexcept
{
    return reinterpret_cast<const unsigned char*>(&value);
}

//=====================================
// Addition and subtraction
//=====================================

// r = a + b, or a - b when subtract is set. r may be a or b.
BOOST_INT128_HOST_DEVICE BOOST_INT128_NO_INLINE inline void add_sub_bytes(unsigned char* r, const unsigned char* a,
                                                                          const unsigned char* b, const bool subtract) noexcept
{
    // a - b is a + ~b + 1
    const auto flip {static_cast<unsigned char>(subtract ? 0xFFU : 0U)};
    unsigned carry {subtract ? 1U : 0U};
    for (std::uint8_t i {}; i < 16U; ++i)
    {
        const auto sum {static_cast<unsigned>(a[i]) + static_cast<unsigned char>(b[i] ^ flip) + carry};
        r[i] = static_cast<unsigned char>(sum);
        carry = sum >> 8U;
    }
}

template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_add(T lhs, const T& rhs) noexcept
{
    add_sub_bytes(value_bytes(lhs), value_bytes(lhs), value_bytes(rhs), false);
    return lhs;
}

template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_sub(T lhs, const T& rhs) noexcept
{
    add_sub_bytes(value_bytes(lhs), value_bytes(lhs), value_bytes(rhs), true);
    return lhs;
}

//=====================================
// Division and remainder
//=====================================

// Two's complement negation of the 16 bytes at b
BOOST_INT128_HOST_DEVICE BOOST_INT128_NO_INLINE inline void negate_bytes(unsigned char* b) noexcept
{
    unsigned carry {1U};
    for (std::uint8_t i {}; i < 16U; ++i)
    {
        const auto sum {static_cast<unsigned>(static_cast<unsigned char>(~b[i])) + carry};
        b[i] = static_cast<unsigned char>(sum);
        carry = sum >> 8U;
    }
}

// Restoring (shift-subtract) division, one quotient bit per step: q = a / b and r = a % b, b != 0.
// Either output may be null when it is not needed. With is_signed the quotient truncates toward zero
// and the remainder takes the sign of a. Negating the minimum value yields itself, which read
// unsigned is its magnitude, so INT128_MIN needs no special case.
BOOST_INT128_HOST_DEVICE BOOST_INT128_NO_INLINE inline void divmod_bytes(unsigned char* q, unsigned char* r, const unsigned char* a,
                                                                         const unsigned char* b, const bool is_signed) noexcept
{
    // The divisor and remainder carry one extra byte, see below
    unsigned char u[16] {};
    unsigned char v[17] {};
    unsigned char quo[16] {};
    unsigned char rem[17] {};
    std::memcpy(u, a, 16U);
    std::memcpy(v, b, 16U);

    const auto negative_u {is_signed && (u[15] & 0x80U) != 0U};
    const auto negative_v {is_signed && (v[15] & 0x80U) != 0U};
    if (negative_u)
    {
        negate_bytes(u);
    }
    if (negative_v)
    {
        negate_bytes(v);
    }

    // The remainder stays below the divisor, so after each shift it fits in the divisor's
    // significant bytes plus one. The inner loops only cover those, which is why small divisors are fast.
    // The guard keeps a zero divisor, which is undefined for the operators, from running off the array
    std::uint8_t v_len {16U};
    while (v_len != 0U && v[v_len - 1U] == 0U)
    {
        --v_len;
    }

    // Zero bytes at the top of the dividend only produce zero quotient bytes
    std::uint8_t k {16U};
    while (k != 0U && u[k - 1U] == 0U)
    {
        --k;
    }

    while (k != 0U)
    {
        --k;
        for (std::uint8_t mask {0x80U}; mask != 0U; mask = static_cast<std::uint8_t>(mask >> 1U))
        {
            // Shift the next dividend bit into the remainder
            auto carry {static_cast<unsigned char>((u[k] & mask) != 0U)};
            for (std::uint8_t i {}; i <= v_len; ++i)
            {
                const auto next {static_cast<unsigned char>(rem[i] >> 7U)};
                rem[i] = static_cast<unsigned char>((rem[i] << 1U) | carry);
                carry = next;
            }

            auto subtract {true};
            for (std::uint8_t i {static_cast<std::uint8_t>(v_len + 1U)}; i != 0U; --i)
            {
                if (rem[i - 1U] != v[i - 1U])
                {
                    subtract = rem[i - 1U] > v[i - 1U];
                    break;
                }
            }

            if (subtract)
            {
                unsigned borrow {};
                for (std::uint8_t i {}; i <= v_len; ++i)
                {
                    const auto diff {static_cast<unsigned>(rem[i]) - v[i] - borrow};
                    rem[i] = static_cast<unsigned char>(diff);
                    borrow = (diff >> 8U) & 1U;
                }
                quo[k] = static_cast<unsigned char>(quo[k] | mask);
            }
        }
    }

    if (q != nullptr)
    {
        if (negative_u != negative_v)
        {
            negate_bytes(quo);
        }
        std::memcpy(q, quo, 16U);
    }
    if (r != nullptr)
    {
        if (negative_u)
        {
            negate_bytes(rem);
        }
        std::memcpy(r, rem, 16U);
    }
}

template <bool is_signed, typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_div(const T& lhs, const T& rhs) noexcept
{
    T quotient {};
    divmod_bytes(value_bytes(quotient), nullptr, value_bytes(lhs), value_bytes(rhs), is_signed);
    return quotient;
}

template <bool is_signed, typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_mod(const T& lhs, const T& rhs) noexcept
{
    T remainder {};
    divmod_bytes(nullptr, value_bytes(remainder), value_bytes(lhs), value_bytes(rhs), is_signed);
    return remainder;
}

// The quot and rem pair of div()
template <typename Result, bool is_signed, typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE Result size_div_result(const T& lhs, const T& rhs) noexcept
{
    Result result {};
    divmod_bytes(value_bytes(result.quot), value_bytes(result.rem), value_bytes(lhs), value_bytes(rhs), is_signed);
    return result;
}

//=====================================
// Multiplication
//=====================================

// r = a * b modulo 2^128, which is the same bytes for signed and unsigned operands. r may be a or b.
// Schoolbook rows over the significant bytes of b, so small multipliers are fast.
BOOST_INT128_HOST_DEVICE BOOST_INT128_NO_INLINE inline void mul_bytes(unsigned char* r, const unsigned char* a,
                                                                      const unsigned char* b) noexcept
{
    std::uint8_t b_len {16U};
    while (b_len != 0U && b[b_len - 1U] == 0U)
    {
        --b_len;
    }

    unsigned char acc[16] {};
    for (std::uint8_t i {}; i < 16U; ++i)
    {
        if (a[i] == 0U)
        {
            continue;
        }

        // Never more than 16 - i columns fit, and 255 * 255 + 255 + 255 stays within 16 bits
        const auto columns {static_cast<std::uint8_t>(16U - i)};
        const auto count {b_len < columns ? b_len : columns};
        unsigned carry {};
        for (std::uint8_t j {}; j < count; ++j)
        {
            const auto sum {static_cast<unsigned>(acc[i + j]) + static_cast<unsigned>(a[i]) * static_cast<unsigned>(b[j]) + carry};
            acc[i + j] = static_cast<unsigned char>(sum);
            carry = sum >> 8U;
        }
        if (count < columns)
        {
            acc[i + count] = static_cast<unsigned char>(carry);
        }
    }

    std::memcpy(r, acc, 16U);
}

// r = a * b where b is the nb byte little-endian integer at b, extended to 16 bytes with fill
BOOST_INT128_HOST_DEVICE BOOST_INT128_NO_INLINE inline void mul_scalar_bytes(unsigned char* r, const unsigned char* a,
                                                                             const unsigned char* b, const std::uint8_t nb,
                                                                             const unsigned char fill) noexcept
{
    unsigned char wide[16] {};
    for (std::uint8_t i {}; i < 16U; ++i)
    {
        wide[i] = i < nb ? b[i] : fill;
    }

    mul_bytes(r, a, wide);
}

template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_mul(T lhs, const T& rhs) noexcept
{
    mul_bytes(value_bytes(lhs), value_bytes(lhs), value_bytes(rhs));
    return lhs;
}

// lhs * rhs for a builtin integer rhs, sign extended when rhs is signed
template <typename T, typename Integer>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_mul_scalar(T lhs, const Integer rhs) noexcept
{
    const auto negative {std::is_signed<Integer>::value && (value_bytes(rhs)[sizeof(Integer) - 1U] & 0x80U) != 0U};
    mul_scalar_bytes(value_bytes(lhs), value_bytes(lhs), value_bytes(rhs), static_cast<std::uint8_t>(sizeof(Integer)),
                     static_cast<unsigned char>(negative ? 0xFFU : 0U));
    return lhs;
}


//=====================================
// Shifts
//=====================================

// Shifts a by count (taken modulo 128) bits: left when left is set, else right, with sign fill when arithmetic.
// Whole bytes move first, then the remaining 0..7 bits are carried through the bytes. r may be a.
BOOST_INT128_HOST_DEVICE BOOST_INT128_NO_INLINE inline void shift_bytes(unsigned char* r, const unsigned char* a, const unsigned char count,
                                                                        const bool left, const bool arithmetic) noexcept
{
    const auto fill {static_cast<unsigned char>((arithmetic && (a[15] & 0x80U) != 0U) ? 0xFFU : 0U)};
    const auto skip {static_cast<std::uint8_t>((count & 127U) >> 3U)};
    const auto bits {static_cast<std::uint8_t>(count & 7U)};

    if (left)
    {
        for (std::uint8_t i {16U}; i != 0U; --i)
        {
            r[i - 1U] = (i > skip) ? a[i - 1U - skip] : static_cast<unsigned char>(0U);
        }

        unsigned carry {};
        for (std::uint8_t i {}; i < 16U; ++i)
        {
            const auto word {(static_cast<unsigned>(r[i]) << bits) | carry};
            r[i] = static_cast<unsigned char>(word);
            carry = word >> 8U;
        }
    }
    else
    {
        for (std::uint8_t i {}; i < 16U; ++i)
        {
            const auto j {static_cast<std::uint8_t>(i + skip)};
            r[i] = (j < 16U) ? a[j] : fill;
        }

        unsigned carry {fill};
        for (std::uint8_t i {16U}; i != 0U; --i)
        {
            const auto word {(carry << 8U) | r[i - 1U]};
            carry = r[i - 1U];
            r[i - 1U] = static_cast<unsigned char>(word >> bits);
        }
    }
}

template <bool left, bool arithmetic, typename T, typename Integer>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_shift(T lhs, const Integer rhs) noexcept
{
    shift_bytes(value_bytes(lhs), value_bytes(lhs), static_cast<unsigned char>(static_cast<std::uint64_t>(rhs)), left, arithmetic);
    return lhs;
}


//=====================================
// Comparison, bitwise, increment, decrement and negation
//=====================================

// Three way compare of the 16 bytes at a and b, scanning from the most significant byte.
// Returns a negative value, zero or a positive value. Signed order is unsigned order, so
// pass 0x80 as flip to flip the sign bit of the top byte, or 0 for an unsigned compare.
BOOST_INT128_HOST_DEVICE BOOST_INT128_NO_INLINE inline std::int8_t compare_bytes(const unsigned char* a, const unsigned char* b,
                                                                                 unsigned char flip) noexcept
{
    a += 16;
    b += 16;
    unsigned char x {};
    unsigned char y {};
    std::uint8_t n {16U};
    do
    {
        x = static_cast<unsigned char>(*--a ^ flip);
        y = static_cast<unsigned char>(*--b ^ flip);
        flip = 0U;
    } while (x == y && --n != 0U);

    return static_cast<std::int8_t>(x == y ? 0 : (x < y ? -1 : 1));
}

template <bool is_signed, typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE std::int8_t size_compare(const T& lhs, const T& rhs) noexcept
{
    return compare_bytes(value_bytes(lhs), value_bytes(rhs), is_signed ? 0x80U : 0U);
}

// Adds one to the 16 bytes at b, or subtracts one when decrement is set, wrapping around
BOOST_INT128_HOST_DEVICE BOOST_INT128_NO_INLINE inline void step_bytes(unsigned char* b, const bool decrement) noexcept
{
    const auto edge {static_cast<unsigned char>(decrement ? 0U : 0xFFU)};
    for (std::uint8_t i {}; i < 16U; ++i)
    {
        const auto before {b[i]};
        b[i] = static_cast<unsigned char>(decrement ? before - 1U : before + 1U);
        if (before != edge)
        {
            break;
        }
    }
}

// Adds one to value in place, or subtracts one when decrement is set, and returns it
template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T& size_step(T& value, const bool decrement) noexcept
{
    step_bytes(value_bytes(value), decrement);
    return value;
}

// Two's complement negation, wrapping: the minimum value negates to itself
template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_negate(T value) noexcept
{
    negate_bytes(value_bytes(value));
    return value;
}

// Absolute value of a signed T, the minimum value stays itself
template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_abs(T value) noexcept
{
    if ((value_bytes(value)[15] & 0x80U) != 0U)
    {
        negate_bytes(value_bytes(value));
    }

    return value;
}


//=====================================
// Bitwise and comparisons with builtin integers, on 32-bit words
//=====================================

// These stay inline: a shared routine costs more than it saves for such short operations.
// avr-gcc compiles them on 32-bit words far more compactly than on the two 64-bit members, and
// loading each word straight from the object avoids copying the value first.

// Word i of a value, least significant first
template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE std::uint32_t load_word(const T& value, const std::uint8_t i) noexcept
{
    std::uint32_t word {};
    std::memcpy(&word, value_bytes(value) + 4U * i, sizeof(word));
    return word;
}

template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE void store_word(T& value, const std::uint8_t i, const std::uint32_t word) noexcept
{
    std::memcpy(value_bytes(value) + 4U * i, &word, sizeof(word));
}

#if defined(_MSC_VER)
#  pragma warning(push)
#  pragma warning(disable : 4127) // Conditional expression is constant before C++17
#endif

// A builtin integer of up to 64 bits extended to 128 bits as the operators convert it: sign
// extended when its type is signed, zero extended otherwise. fill is each of the top two words.
struct scalar_parts
{
    std::uint32_t low;
    std::uint32_t high;
    std::uint32_t fill;
};

template <typename Integer>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE scalar_parts make_scalar_parts(const Integer value) noexcept
{
    const auto negative {is_signed_integer_v<Integer> && (value_bytes(value)[sizeof(Integer) - 1U] & 0x80U) != 0U};
    const auto fill {negative ? UINT32_MAX : UINT32_C(0)};
    const auto high {sizeof(Integer) > 4U ? static_cast<std::uint32_t>(static_cast<std::uint64_t>(value) >> 32U) : fill};

    return scalar_parts{static_cast<std::uint32_t>(value), high, fill};
}

// The bitwise operation op ('&', '|' or '^') of two words
template <char op>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE std::uint32_t bitwise_word(const std::uint32_t a, const std::uint32_t b) noexcept
{
    return op == '&' ? (a & b) : (op == '|' ? (a | b) : (a ^ b));
}

template <char op, typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_bitwise(T lhs, const T& rhs) noexcept
{
    // Constant word indices keep each access a plain load or store
    store_word(lhs, 0U, bitwise_word<op>(load_word(lhs, 0U), load_word(rhs, 0U)));
    store_word(lhs, 1U, bitwise_word<op>(load_word(lhs, 1U), load_word(rhs, 1U)));
    store_word(lhs, 2U, bitwise_word<op>(load_word(lhs, 2U), load_word(rhs, 2U)));
    store_word(lhs, 3U, bitwise_word<op>(load_word(lhs, 3U), load_word(rhs, 3U)));

    return lhs;
}

template <char op, typename T, typename Integer>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_bitwise_scalar(T lhs, const Integer rhs) noexcept
{
    // Only the builtin 128-bit types of a host are wider than 64 bits
    BOOST_INT128_IF_CONSTEXPR (sizeof(Integer) > 8U)
    {
        return size_bitwise<op>(lhs, static_cast<T>(rhs));
    }

    const auto parts {make_scalar_parts(rhs)};
    store_word(lhs, 0U, bitwise_word<op>(load_word(lhs, 0U), parts.low));
    store_word(lhs, 1U, bitwise_word<op>(load_word(lhs, 1U), parts.high));
    store_word(lhs, 2U, bitwise_word<op>(load_word(lhs, 2U), parts.fill));
    store_word(lhs, 3U, bitwise_word<op>(load_word(lhs, 3U), parts.fill));

    return lhs;
}

template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_not(T value) noexcept
{
    store_word(value, 0U, ~load_word(value, 0U));
    store_word(value, 1U, ~load_word(value, 1U));
    store_word(value, 2U, ~load_word(value, 2U));
    store_word(value, 3U, ~load_word(value, 3U));

    return value;
}

// Whether lhs equals rhs extended to 128 bits
template <typename T, typename Integer>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE bool size_equal_scalar(const T& lhs, const Integer rhs) noexcept
{
    BOOST_INT128_IF_CONSTEXPR (sizeof(Integer) > 8U)
    {
        return size_compare<false>(lhs, static_cast<T>(rhs)) == 0;
    }

    const auto parts {make_scalar_parts(rhs)};

    return ((load_word(lhs, 0U) ^ parts.low) | (load_word(lhs, 1U) ^ parts.high) |
            (load_word(lhs, 2U) ^ parts.fill) | (load_word(lhs, 3U) ^ parts.fill)) == 0U;
}

// Three-way comparison of lhs with rhs extended to 128 bits: negative, zero or positive.
// With is_signed the top words compare as signed (int128), otherwise as unsigned (uint128).
template <bool is_signed, typename T, typename Integer>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE int size_compare_scalar(const T& lhs, const Integer rhs) noexcept
{
    BOOST_INT128_IF_CONSTEXPR (sizeof(Integer) > 8U)
    {
        return size_compare<is_signed>(lhs, static_cast<T>(rhs));
    }

    const auto parts {make_scalar_parts(rhs)};
    const auto flip {is_signed ? UINT32_C(0x80000000) : UINT32_C(0)};

    const auto top {load_word(lhs, 3U) ^ flip};
    const auto top_rhs {parts.fill ^ flip};
    if (top != top_rhs)
    {
        return top < top_rhs ? -1 : 1;
    }

    const auto upper {load_word(lhs, 2U)};
    if (upper != parts.fill)
    {
        return upper < parts.fill ? -1 : 1;
    }

    const auto high {load_word(lhs, 1U)};
    if (high != parts.high)
    {
        return high < parts.high ? -1 : 1;
    }

    const auto low {load_word(lhs, 0U)};
    if (low != parts.low)
    {
        return low < parts.low ? -1 : 1;
    }

    return 0;
}

#if defined(_MSC_VER)
#  pragma warning(pop)
#endif

} // namespace detail
} // namespace int128
} // namespace boost

#endif // BOOST_INT128_SIZE_CORES

#endif // BOOST_INT128_DETAIL_SIZE_CORES_HPP
