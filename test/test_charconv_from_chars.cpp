// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt
//
// boost::charconv::from_chars for int128 and uint128: the extremes and one past
// them in every base, and the error and pointer contract. The Jamfile also builds
// this with BOOST_INT128_NO_BUILTIN_INT128, which takes the local parsing loop.
// The texts are built in a char buffer: "-" + std::string trips GCC 12 -Wrestrict at -O3.

#include <boost/int128.hpp>
#include <boost/int128/charconv.hpp>
#include <boost/core/lightweight_test.hpp>

#include <limits>
#include <string>
#include <system_error>

namespace {

using boost::int128::int128;
using boost::int128::uint128;

constexpr auto uint128_max {(std::numeric_limits<uint128>::max)()};
constexpr auto int128_max_magnitude {static_cast<uint128>((std::numeric_limits<int128>::max)())};

// Digits of v in the given base from the uint128 to_chars overload, with an optional
// leading '-' and trailing '0'
std::string to_text(const uint128 v, const int base, const bool negative = false, const bool append_zero = false)
{
    char buffer[132] {};
    auto first {buffer};
    if (negative)
    {
        *first++ = '-';
    }

    auto r {boost::charconv::to_chars(first, buffer + sizeof(buffer) - 1, v, base)};
    BOOST_TEST(r.ec == std::errc());
    if (append_zero)
    {
        *r.ptr++ = '0';
    }

    return std::string {buffer, r.ptr};
}

// Parses text and checks the result code, the end pointer, and on success the value;
// on failure the value must be left untouched.
template <typename T>
void check(const std::string& text, const int base, const std::errc expected_ec, const std::size_t expected_consumed, const T expected_value)
{
    const T sentinel {42};
    auto value {sentinel};
    const auto r {boost::charconv::from_chars(text.data(), text.data() + text.size(), value, base)};

    BOOST_TEST(r.ec == expected_ec);
    BOOST_TEST(r.ptr == text.data() + expected_consumed);

    if (expected_ec == std::errc())
    {
        BOOST_TEST(value == expected_value);
    }
    else
    {
        BOOST_TEST(value == sentinel);
    }
}

void test_uint128_bounds(const int base)
{
    const auto max_text {to_text(uint128_max, base)};
    check<uint128>(max_text, base, std::errc(), max_text.size(), uint128_max);

    // One digit too many, and the smallest multiple of base above max
    const auto too_long {to_text(uint128_max, base, false, true)};
    check<uint128>(too_long, base, std::errc::result_out_of_range, too_long.size(), uint128 {0U});

    const auto past_max {to_text(uint128_max / static_cast<uint128>(base) + 1U, base, false, true)};
    check<uint128>(past_max, base, std::errc::result_out_of_range, past_max.size(), uint128 {0U});
}

void test_int128_bounds(const int base)
{
    const auto int128_max {(std::numeric_limits<int128>::max)()};
    const auto int128_min {(std::numeric_limits<int128>::min)()};

    const auto max_text {to_text(int128_max_magnitude, base)};
    check<int128>(max_text, base, std::errc(), max_text.size(), int128_max);

    const auto min_text {to_text(int128_max_magnitude + 1U, base, true)};
    check<int128>(min_text, base, std::errc(), min_text.size(), int128_min);

    const auto past_max {to_text(int128_max_magnitude + 1U, base)};
    check<int128>(past_max, base, std::errc::result_out_of_range, past_max.size(), int128 {0});

    const auto past_min {to_text(int128_max_magnitude + 2U, base, true)};
    check<int128>(past_min, base, std::errc::result_out_of_range, past_min.size(), int128 {0});

    const auto unsigned_max {to_text(uint128_max, base)};
    check<int128>(unsigned_max, base, std::errc::result_out_of_range, unsigned_max.size(), int128 {0});
}

void test_contract()
{
    // Nothing parsed: invalid_argument and the pointer stays at first
    check<uint128>("", 10, std::errc::invalid_argument, 0U, uint128 {0U});
    check<uint128>("-1", 10, std::errc::invalid_argument, 0U, uint128 {0U});
    check<uint128>("+1", 10, std::errc::invalid_argument, 0U, uint128 {0U});
    check<uint128>(" 1", 10, std::errc::invalid_argument, 0U, uint128 {0U});
    check<uint128>("z", 10, std::errc::invalid_argument, 0U, uint128 {0U});
    check<uint128>("1", 1, std::errc::invalid_argument, 0U, uint128 {0U});
    check<uint128>("1", 37, std::errc::invalid_argument, 0U, uint128 {0U});
    check<int128>("-", 10, std::errc::invalid_argument, 0U, int128 {0});
    check<int128>("-z", 10, std::errc::invalid_argument, 0U, int128 {0});
    check<int128>("+1", 10, std::errc::invalid_argument, 0U, int128 {0});

    // Parsing stops at the first character that is not a digit of the base
    check<uint128>("12a", 10, std::errc(), 2U, uint128 {12U});
    check<uint128>("ffz", 16, std::errc(), 2U, uint128 {255U});
    check<int128>("-12-", 10, std::errc(), 3U, int128 {-12});
    check<int128>("-0", 10, std::errc(), 2U, int128 {0});
}

} // namespace

int main()
{
    for (int base {2}; base <= 36; ++base)
    {
        test_uint128_bounds(base);
        test_int128_bounds(base);
    }

    test_contract();

    return boost::report_errors();
}
