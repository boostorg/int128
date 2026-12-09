// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt
//
// Checks the shift operators of uint128 and int128 against a word level oracle for every
// count in 0..127 on an edge value set and on random values. The operators have a
// vectorizable SHLD/SHRD spelling on x86-64, so each direction is also checked inside
// loops the compiler may vectorize.

#ifndef BOOST_INT128_BUILD_MODULE

#include <boost/int128.hpp>

#else

import boost.int128;

#endif

#include <boost/core/lightweight_test.hpp>
#include <cstddef>
#include <cstdint>
#include <random>
#include <vector>

using boost::int128::int128;
using boost::int128::uint128;

namespace {

struct words
{
    std::uint64_t high;
    std::uint64_t low;
};

// Classical two word left shift; independent of the SHLD spelling under test
words ref_u128_shl(const std::uint64_t high, const std::uint64_t low, const unsigned bits)
{
    if (bits == 0U)
    {
        return words{high, low};
    }

    if (bits >= 64U)
    {
        return words{low << (bits - 64U), UINT64_C(0)};
    }

    return words{(high << bits) | (low >> (64U - bits)), low << bits};
}

words ref_u128_shr(const std::uint64_t high, const std::uint64_t low, const unsigned bits)
{
    if (bits == 0U)
    {
        return words{high, low};
    }

    if (bits >= 64U)
    {
        return words{UINT64_C(0), high >> (bits - 64U)};
    }

    return words{high >> bits, (low >> bits) | (high << (64U - bits))};
}

words ref_i128_shr(const std::uint64_t high, const std::uint64_t low, const unsigned bits)
{
    const auto signed_high {static_cast<std::int64_t>(high)};

    if (bits == 0U)
    {
        return words{high, low};
    }

    if (bits >= 64U)
    {
        return words{signed_high < 0 ? ~UINT64_C(0) : UINT64_C(0),
                     static_cast<std::uint64_t>(signed_high >> (bits - 64U))};
    }

    return words{static_cast<std::uint64_t>(signed_high >> bits),
                 (low >> bits) | (high << (64U - bits))};
}

void check_shift(const std::uint64_t high, const std::uint64_t low, const unsigned bits)
{
    volatile std::uint64_t v_high {high};
    volatile std::uint64_t v_low {low};
    volatile unsigned v_bits {bits};

    const uint128 u {v_high, v_low};
    const int128 i {static_cast<std::int64_t>(v_high), v_low};
    const unsigned shift {v_bits};

    const auto want_shl {ref_u128_shl(high, low, bits)};
    const auto want_ushr {ref_u128_shr(high, low, bits)};
    const auto want_ishr {ref_i128_shr(high, low, bits)};

    const uint128 got_ushl {u << shift};
    const uint128 got_ushr {u >> shift};
    const int128 got_ishl {i << shift};
    const int128 got_ishr {i >> shift};

    BOOST_TEST_EQ(got_ushl.high, want_shl.high);
    BOOST_TEST_EQ(got_ushl.low, want_shl.low);
    BOOST_TEST_EQ(got_ushr.high, want_ushr.high);
    BOOST_TEST_EQ(got_ushr.low, want_ushr.low);

    BOOST_TEST_EQ(got_ishl.high, want_shl.high);
    BOOST_TEST_EQ(got_ishl.low, want_shl.low);
    BOOST_TEST_EQ(got_ishr.high, want_ishr.high);
    BOOST_TEST_EQ(got_ishr.low, want_ishr.low);

    const auto def_ushl {boost::int128::detail::default_ls_impl(u, bits)};
    const auto def_ushr {boost::int128::detail::default_rs_impl(u, bits)};
    const auto def_ishl {boost::int128::detail::default_ls_impl(i, bits)};
    const auto def_ishr {boost::int128::detail::default_rs_impl(i, bits)};

    BOOST_TEST_EQ(def_ushl.high, want_shl.high);
    BOOST_TEST_EQ(def_ushl.low, want_shl.low);
    BOOST_TEST_EQ(def_ushr.high, want_ushr.high);
    BOOST_TEST_EQ(def_ushr.low, want_ushr.low);
    BOOST_TEST_EQ(def_ishl.high, want_shl.high);
    BOOST_TEST_EQ(def_ishl.low, want_shl.low);
    BOOST_TEST_EQ(def_ishr.high, want_ishr.high);
    BOOST_TEST_EQ(def_ishr.low, want_ishr.low);
}

void check_value(const std::uint64_t high, const std::uint64_t low)
{
    for (unsigned bits {}; bits < 128U; ++bits)
    {
        check_shift(high, low, bits);
    }
}

// Each operator in its own loop over arrays, the shape vectorizers transform
void check_loops(const std::vector<std::uint64_t>& highs,
                 const std::vector<std::uint64_t>& lows,
                 const std::vector<unsigned>& bits)
{
    const auto n {highs.size()};

    std::vector<uint128> u(n);
    std::vector<int128> i(n);
    std::vector<uint128> ushl(n);
    std::vector<uint128> ushr(n);
    std::vector<int128> ishl(n);
    std::vector<int128> ishr(n);

    for (std::size_t idx {}; idx < n; ++idx)
    {
        u[idx] = uint128{highs[idx], lows[idx]};
        i[idx] = int128{static_cast<std::int64_t>(highs[idx]), lows[idx]};
    }

    for (std::size_t idx {}; idx < n; ++idx)
    {
        ushl[idx] = u[idx] << bits[idx];
    }

    for (std::size_t idx {}; idx < n; ++idx)
    {
        ushr[idx] = u[idx] >> bits[idx];
    }

    for (std::size_t idx {}; idx < n; ++idx)
    {
        ishl[idx] = i[idx] << bits[idx];
    }

    for (std::size_t idx {}; idx < n; ++idx)
    {
        ishr[idx] = i[idx] >> bits[idx];
    }

    for (std::size_t idx {}; idx < n; ++idx)
    {
        const auto want_shl {ref_u128_shl(highs[idx], lows[idx], bits[idx])};
        const auto want_ushr {ref_u128_shr(highs[idx], lows[idx], bits[idx])};
        const auto want_ishr {ref_i128_shr(highs[idx], lows[idx], bits[idx])};

        BOOST_TEST_EQ(ushl[idx].high, want_shl.high);
        BOOST_TEST_EQ(ushl[idx].low, want_shl.low);
        BOOST_TEST_EQ(ushr[idx].high, want_ushr.high);
        BOOST_TEST_EQ(ushr[idx].low, want_ushr.low);
        BOOST_TEST_EQ(ishl[idx].high, want_shl.high);
        BOOST_TEST_EQ(ishl[idx].low, want_shl.low);
        BOOST_TEST_EQ(ishr[idx].high, want_ishr.high);
        BOOST_TEST_EQ(ishr[idx].low, want_ishr.low);
    }
}

} // namespace

int main()
{
    const std::uint64_t edges[] {UINT64_C(0), UINT64_C(1), UINT64_C(2),
                                 UINT64_C(0x00000000FFFFFFFF), UINT64_C(0x0000000100000000),
                                 UINT64_C(0x7FFFFFFFFFFFFFFF), UINT64_C(0x8000000000000000),
                                 UINT64_C(0x8000000000000001), UINT64_C(0xFFFFFFFFFFFFFFFE),
                                 UINT64_C(0xFFFFFFFFFFFFFFFF)};

    for (const auto high : edges)
    {
        for (const auto low : edges)
        {
            check_value(high, low);
        }
    }

    std::mt19937_64 gen {42U};
    std::vector<std::uint64_t> highs;
    std::vector<std::uint64_t> lows;
    std::vector<unsigned> bits;

    highs.reserve(100000U);
    lows.reserve(100000U);
    bits.reserve(100000U);

    for (std::size_t i {}; i < 100000U; ++i)
    {
        const auto high {gen()};
        const auto low {gen()};
        const auto shift {static_cast<unsigned>(gen() & 127U)};

        check_shift(high, low, shift);
        highs.push_back(high);
        lows.push_back(low);
        bits.push_back(shift);
    }

    // Cover every shift count in the loop shape as well
    for (unsigned shift {}; shift < 128U; ++shift)
    {
        for (const auto high : edges)
        {
            for (const auto low : edges)
            {
                highs.push_back(high);
                lows.push_back(low);
                bits.push_back(shift);
            }
        }
    }

    check_loops(highs, lows, bits);

    return boost::report_errors();
}
