// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt
//
// Checks prefix and postfix ++/-- for uint128 and int128 at the word boundaries
// where the carry or borrow crosses into the high word, and inside loops the
// compiler may vectorize.

#ifndef BOOST_INT128_BUILD_MODULE

#include <boost/int128.hpp>

#else

import boost.int128;

#endif

#include <boost/core/lightweight_test.hpp>
#include <cstddef>
#include <cstdint>
#include <vector>

using boost::int128::int128;
using boost::int128::uint128;

namespace {

void check_uint_edges()
{
    uint128 v {UINT64_C(0), UINT64_MAX};
    BOOST_TEST_EQ((++v).high, UINT64_C(1));
    BOOST_TEST_EQ(v.low, UINT64_C(0));

    BOOST_TEST_EQ((--v).high, UINT64_C(0));
    BOOST_TEST_EQ(v.low, UINT64_MAX);

    v = uint128{UINT64_MAX, UINT64_MAX};
    ++v;
    BOOST_TEST_EQ(v.high, UINT64_C(0));
    BOOST_TEST_EQ(v.low, UINT64_C(0));

    --v;
    BOOST_TEST_EQ(v.high, UINT64_MAX);
    BOOST_TEST_EQ(v.low, UINT64_MAX);

    v = uint128{UINT64_C(0), UINT64_C(0)};
    const auto post_inc {v++};
    BOOST_TEST_EQ(post_inc.high, UINT64_C(0));
    BOOST_TEST_EQ(post_inc.low, UINT64_C(0));
    BOOST_TEST_EQ(v.low, UINT64_C(1));

    const auto post_dec {v--};
    BOOST_TEST_EQ(post_dec.low, UINT64_C(1));
    BOOST_TEST_EQ(v.low, UINT64_C(0));
}

void check_int_edges()
{
    int128 v {0, UINT64_MAX};
    BOOST_TEST_EQ((++v).high, UINT64_C(1));
    BOOST_TEST_EQ(v.low, UINT64_C(0));

    BOOST_TEST_EQ((--v).high, UINT64_C(0));
    BOOST_TEST_EQ(v.low, UINT64_MAX);

    // Crossing zero from the negative side: high was all ones, low was all ones
    v = int128{static_cast<std::int64_t>(~UINT64_C(0)), UINT64_MAX};
    ++v;
    BOOST_TEST_EQ(v.high, UINT64_C(0));
    BOOST_TEST_EQ(v.low, UINT64_C(0));

    --v;
    BOOST_TEST_EQ(v.high, ~UINT64_C(0));
    BOOST_TEST_EQ(v.low, UINT64_MAX);
}

void check_loops()
{
    constexpr std::size_t n {1024};
    std::vector<uint128> u(n);
    std::vector<int128> i(n);

    for (std::size_t idx {}; idx < n; ++idx)
    {
        const auto high {static_cast<std::uint64_t>(idx * 17U)};
        const auto low {idx & 1U ? UINT64_MAX : static_cast<std::uint64_t>(idx)};
        u[idx] = uint128{high, low};
        i[idx] = int128{static_cast<std::int64_t>(high), low};
    }

    std::vector<uint128> u_inc {u};
    std::vector<uint128> u_dec {u};
    std::vector<int128> i_inc {i};
    std::vector<int128> i_dec {i};

    for (std::size_t idx {}; idx < n; ++idx)
    {
        ++u_inc[idx];
    }

    for (std::size_t idx {}; idx < n; ++idx)
    {
        --u_dec[idx];
    }

    for (std::size_t idx {}; idx < n; ++idx)
    {
        ++i_inc[idx];
    }

    for (std::size_t idx {}; idx < n; ++idx)
    {
        --i_dec[idx];
    }

    for (std::size_t idx {}; idx < n; ++idx)
    {
        BOOST_TEST(u_inc[idx] == u[idx] + 1);
        BOOST_TEST(u_dec[idx] == u[idx] - 1);
        BOOST_TEST(i_inc[idx] == i[idx] + 1);
        BOOST_TEST(i_dec[idx] == i[idx] - 1);
    }
}

} // namespace

int main()
{
    check_uint_edges();
    check_int_edges();
    check_loops();

    return boost::report_errors();
}
