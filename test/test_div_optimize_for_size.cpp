// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

// Runs test_div.cpp through the compact division selected by BOOST_INT128_OPTIMIZE_FOR_SIZE,
// which is the default on AVR, so that it is checked on every host against the builtin types.

#define BOOST_INT128_OPTIMIZE_FOR_SIZE
#include "test_div.cpp"

// Constant evaluation takes the byte unpacking and packing that run time skips on little-endian
// hosts. The expected values were computed with Python integers.
namespace constexpr_checks {

constexpr uint128 a {UINT64_C(0x0123456789ABCDEF), UINT64_C(0xFEDCBA9876543210)};
constexpr uint128 b {UINT64_C(0x00000000000000FF), UINT64_C(0x0011223344556677)};
constexpr uint128 c {UINT64_C(0), UINT64_C(0x0000000100000001)};

static_assert(a / b == uint128{UINT64_C(0), UINT64_C(0x00012469BDB54AE5)}, "unsigned 128 / 72 bit quotient");
static_assert(a % b == uint128{UINT64_C(0x7A), UINT64_C(0x840D3125592E239D)}, "unsigned 128 / 72 bit remainder");
static_assert(a / c == uint128{UINT64_C(0x0000000001234567), UINT64_C(0x8888888876543210)}, "unsigned 128 / 33 bit quotient");
static_assert(a % c == 0U, "unsigned 128 / 33 bit remainder");
static_assert(b / a == 0U, "divisor larger than the dividend");
static_assert(b % a == b, "remainder of a divisor larger than the dividend");

constexpr int128 sa {static_cast<int128>(a)};
constexpr int128 sb {static_cast<int128>(b)};
constexpr int128 sc {static_cast<int128>(c)};
constexpr int128 min_value {INT64_MIN, UINT64_C(0)};

static_assert(-sa / sb == int128{INT64_C(-1), UINT64_C(0xFFFEDB96424AB51B)}, "negative / positive");
static_assert(-sa % sb == int128{INT64_C(-123), UINT64_C(0x7BF2CEDAA6D1DC63)}, "remainder of a negative dividend");
static_assert(sa / -sc == int128{INT64_C(-0x1234568), UINT64_C(0x7777777789ABCDF0)}, "positive / negative");
static_assert(sa % -sc == 0, "remainder of a positive dividend by a negative divisor");
static_assert(-sa / -sb == int128{INT64_C(0), UINT64_C(0x00012469BDB54AE5)}, "negative / negative");
static_assert(-sa % -sb == int128{INT64_C(-123), UINT64_C(0x7BF2CEDAA6D1DC63)}, "remainder of negative / negative");
static_assert(min_value / 3 == int128{INT64_C(-0x2AAAAAAAAAAAAAAB), UINT64_C(0x5555555555555556)}, "minimum / 3");
static_assert(min_value % 3 == -2, "minimum % 3");
static_assert(min_value / -sc == int128{INT64_C(0x7FFFFFFF), UINT64_C(0x800000007FFFFFFF)}, "minimum / negative");
static_assert(min_value % -sc == int128{INT64_C(-1), UINT64_C(0xFFFFFFFF7FFFFFFF)}, "minimum % negative");
static_assert(boost::int128::div(min_value, int128{3}).quot == min_value / 3, "cstdlib div quotient");
static_assert(boost::int128::div(min_value, int128{3}).rem == -2, "cstdlib div remainder");
static_assert(boost::int128::div(a, b).rem == a % b, "cstdlib unsigned div");

} // namespace constexpr_checks
