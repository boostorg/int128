// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt
//
// Checks the same-type comparison operators of uint128 and int128 against a word level
// oracle, over every pair of an edge value set and over random pairs that share words.
// The operators have per compiler and per architecture paths, so each one is checked
// both as a scalar call and inside loops the compiler may vectorize.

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

constexpr std::uint64_t sign_bit {UINT64_C(0x8000000000000000)};

// Unsigned two word less than; the signed order is the same after flipping the sign bit
bool words_less(const std::uint64_t a_high, const std::uint64_t a_low, const std::uint64_t b_high, const std::uint64_t b_low)
{
    if (a_high != b_high)
    {
        return a_high < b_high;
    }

    return a_low < b_low;
}

struct expected_results
{
    bool equal;
    bool unsigned_less;
    bool unsigned_greater;
    bool signed_less;
    bool signed_greater;
};

expected_results expected(const std::uint64_t a_high, const std::uint64_t a_low, const std::uint64_t b_high, const std::uint64_t b_low)
{
    return {a_high == b_high && a_low == b_low,
            words_less(a_high, a_low, b_high, b_low),
            words_less(b_high, b_low, a_high, a_low),
            words_less(a_high ^ sign_bit, a_low, b_high ^ sign_bit, b_low),
            words_less(b_high ^ sign_bit, b_low, a_high ^ sign_bit, a_low)};
}

// The words go through volatile so the operators are not folded at compile time
void check_pair(const std::uint64_t a_high, const std::uint64_t a_low, const std::uint64_t b_high, const std::uint64_t b_low)
{
    volatile std::uint64_t v_a_high {a_high};
    volatile std::uint64_t v_a_low {a_low};
    volatile std::uint64_t v_b_high {b_high};
    volatile std::uint64_t v_b_low {b_low};

    const uint128 ua {v_a_high, v_a_low};
    const uint128 ub {v_b_high, v_b_low};
    const int128 ia {static_cast<std::int64_t>(v_a_high), v_a_low};
    const int128 ib {static_cast<std::int64_t>(v_b_high), v_b_low};

    const auto e {expected(a_high, a_low, b_high, b_low)};

    BOOST_TEST_EQ(ua == ub, e.equal);
    BOOST_TEST_EQ(ua != ub, !e.equal);
    BOOST_TEST_EQ(ua < ub, e.unsigned_less);
    BOOST_TEST_EQ(ua > ub, e.unsigned_greater);
    BOOST_TEST_EQ(ua <= ub, !e.unsigned_greater);
    BOOST_TEST_EQ(ua >= ub, !e.unsigned_less);

    BOOST_TEST_EQ(ia == ib, e.equal);
    BOOST_TEST_EQ(ia != ib, !e.equal);
    BOOST_TEST_EQ(ia < ib, e.signed_less);
    BOOST_TEST_EQ(ia > ib, e.signed_greater);
    BOOST_TEST_EQ(ia <= ib, !e.signed_greater);
    BOOST_TEST_EQ(ia >= ib, !e.signed_less);

    #ifdef BOOST_INT128_HAS_SPACESHIP_OPERATOR

    BOOST_TEST_EQ((ua <=> ub) < 0, e.unsigned_less);
    BOOST_TEST_EQ((ua <=> ub) == 0, e.equal);
    BOOST_TEST_EQ((ia <=> ib) < 0, e.signed_less);
    BOOST_TEST_EQ((ia <=> ib) == 0, e.equal);

    #endif
}

// Each operator in its own loop over arrays, the shape vectorizers transform
void check_loops(const std::vector<std::uint64_t>& words)
{
    const auto n {words.size() / 4U};

    std::vector<uint128> ua(n);
    std::vector<uint128> ub(n);
    std::vector<int128> ia(n);
    std::vector<int128> ib(n);

    for (std::size_t i {}; i < n; ++i)
    {
        ua[i] = uint128{words[4U * i], words[4U * i + 1U]};
        ub[i] = uint128{words[4U * i + 2U], words[4U * i + 3U]};
        ia[i] = int128{static_cast<std::int64_t>(words[4U * i]), words[4U * i + 1U]};
        ib[i] = int128{static_cast<std::int64_t>(words[4U * i + 2U]), words[4U * i + 3U]};
    }

    constexpr std::size_t ops {12U};
    std::vector<unsigned char> r(n * ops);

    for (std::size_t i {}; i < n; ++i)
    {
        r[ops * i] = ua[i] == ub[i];
    }

    for (std::size_t i {}; i < n; ++i)
    {
        r[ops * i + 1U] = ua[i] != ub[i];
    }

    for (std::size_t i {}; i < n; ++i)
    {
        r[ops * i + 2U] = ua[i] < ub[i];
    }

    for (std::size_t i {}; i < n; ++i)
    {
        r[ops * i + 3U] = ua[i] > ub[i];
    }

    for (std::size_t i {}; i < n; ++i)
    {
        r[ops * i + 4U] = ua[i] <= ub[i];
    }

    for (std::size_t i {}; i < n; ++i)
    {
        r[ops * i + 5U] = ua[i] >= ub[i];
    }

    for (std::size_t i {}; i < n; ++i)
    {
        r[ops * i + 6U] = ia[i] == ib[i];
    }

    for (std::size_t i {}; i < n; ++i)
    {
        r[ops * i + 7U] = ia[i] != ib[i];
    }

    for (std::size_t i {}; i < n; ++i)
    {
        r[ops * i + 8U] = ia[i] < ib[i];
    }

    for (std::size_t i {}; i < n; ++i)
    {
        r[ops * i + 9U] = ia[i] > ib[i];
    }

    for (std::size_t i {}; i < n; ++i)
    {
        r[ops * i + 10U] = ia[i] <= ib[i];
    }

    for (std::size_t i {}; i < n; ++i)
    {
        r[ops * i + 11U] = ia[i] >= ib[i];
    }

    for (std::size_t i {}; i < n; ++i)
    {
        const auto e {expected(words[4U * i], words[4U * i + 1U], words[4U * i + 2U], words[4U * i + 3U])};

        const bool want[ops] {e.equal, !e.equal, e.unsigned_less, e.unsigned_greater, !e.unsigned_greater, !e.unsigned_less,
                              e.equal, !e.equal, e.signed_less, e.signed_greater, !e.signed_greater, !e.signed_less};

        for (std::size_t k {}; k < ops; ++k)
        {
            BOOST_TEST_EQ(static_cast<bool>(r[ops * i + k]), want[k]);
        }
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

    std::vector<std::uint64_t> words;

    for (const auto a_high : edges)
    {
        for (const auto a_low : edges)
        {
            for (const auto b_high : edges)
            {
                for (const auto b_low : edges)
                {
                    check_pair(a_high, a_low, b_high, b_low);
                    words.insert(words.end(), {a_high, a_low, b_high, b_low});
                }
            }
        }
    }

    // Random pairs, three quarters of them sharing the high word, the low word or both
    std::mt19937_64 gen {42U};

    for (std::size_t i {}; i < 100000U; ++i)
    {
        const auto a_high {gen()};
        const auto a_low {gen()};
        auto b_high {gen()};
        auto b_low {gen()};

        const auto shape {gen() % 4U};
        if (shape == 1U)
        {
            b_high = a_high;
        }
        else if (shape == 2U)
        {
            b_high = a_high;
            b_low = a_low;
        }
        else if (shape == 3U)
        {
            b_low = a_low;
        }

        check_pair(a_high, a_low, b_high, b_low);
        words.insert(words.end(), {a_high, a_low, b_high, b_low});
    }

    check_loops(words);

    return boost::report_errors();
}
