// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#include <boost/int128.hpp>
#include <boost/int128/charconv.hpp>
#include <boost/charconv.hpp>
#include <boost/core/lightweight_test.hpp>
#include <string>
#include <limits>
#include <array>
#include <cstdint>

using namespace boost::int128;

// Independent of to_wstring: each expected unit is a wide literal, not a cast
// of the narrow code unit (__STDC_MB_MIGHT_NEQ_WC__).
wchar_t expected_wide(const char c)
{
    switch (c)
    {
        case '-': return L'-';
        case '0': return L'0';
        case '1': return L'1';
        case '2': return L'2';
        case '3': return L'3';
        case '4': return L'4';
        case '5': return L'5';
        case '6': return L'6';
        case '7': return L'7';
        case '8': return L'8';
        case '9': return L'9';
        default: break;
    }

    BOOST_ERROR("to_string produced a non-decimal character");
    return {};
}

template <typename T>
void test()
{
    constexpr T min {std::numeric_limits<T>::min()};
    constexpr T max {std::numeric_limits<T>::max()};
    constexpr std::array<T, 4> values = {{ min, max, T{0}, T{42} }};

    for (const auto value : values)
    {
        char buffer[64];
        const auto r {boost::charconv::to_chars(buffer, buffer + sizeof(buffer), value, 10)};
        BOOST_TEST(r);
        *r.ptr = '\0';

        const auto value_str {to_string(value)};

        BOOST_TEST_CSTR_EQ(buffer, value_str.c_str());

        // to_wstring must yield the same digits as to_string, in the wide literal encoding.
        const auto value_wstr {to_wstring(value)};
        std::wstring wide_ref;
        wide_ref.reserve(value_str.size());
        for (const auto c : value_str)
        {
            wide_ref.push_back(expected_wide(c));
        }

        BOOST_TEST(value_wstr == wide_ref);
    }
}

template <typename T, std::enable_if_t<std::is_signed<T>::value, bool> = true>
void test_builtin()
{
    constexpr T min {std::numeric_limits<T>::min()};
    constexpr T max {std::numeric_limits<T>::max()};
    constexpr std::array<T, 4> values = {{ min, max, T{0}, T{42} }};

    for (const auto value : values)
    {
        char buffer[64];
        const auto r {boost::charconv::to_chars(buffer, buffer + sizeof(buffer), value, 10)};
        BOOST_TEST(r);
        *r.ptr = '\0';

        const auto value_str {to_string(int128{value})};

        BOOST_TEST_CSTR_EQ(buffer, value_str.c_str());
        BOOST_TEST_CSTR_EQ(std::to_string(value).c_str(), value_str.c_str());

        const auto value_wstr {to_wstring(int128{value})};

        BOOST_TEST(value_wstr == std::to_wstring(value));
    }
}

template <typename T, std::enable_if_t<std::is_unsigned<T>::value, bool> = true>
void test_builtin()
{
    constexpr T min {std::numeric_limits<T>::min()};
    constexpr T max {std::numeric_limits<T>::max()};
    constexpr std::array<T, 4> values = {{ min, max, T{0}, T{42} }};

    for (const auto value : values)
    {
        char buffer[64];
        const auto r {boost::charconv::to_chars(buffer, buffer + sizeof(buffer), value, 10)};
        BOOST_TEST(r);
        *r.ptr = '\0';

        {
            const auto value_str {to_string(int128{value})};

            BOOST_TEST_CSTR_EQ(buffer, value_str.c_str());
            BOOST_TEST_CSTR_EQ(std::to_string(value).c_str(), value_str.c_str());

            const auto value_wstr {to_wstring(int128{value})};

            BOOST_TEST(value_wstr == std::to_wstring(value));
        }
        {
            const auto value_str {to_string(uint128{value})};

            BOOST_TEST_CSTR_EQ(buffer, value_str.c_str());
            BOOST_TEST_CSTR_EQ(std::to_string(value).c_str(), value_str.c_str());

            const auto value_wstr {to_wstring(uint128{value})};

            BOOST_TEST(value_wstr == std::to_wstring(value));
        }
    }
}

int main()
{
    const std::wstring zero {L"0"};
    const std::wstring minus_42 {L"-42"};
    const std::wstring plus_42 {L"42"};

    BOOST_TEST(to_wstring(int128{0}) == zero);
    BOOST_TEST(to_wstring(int128{-42}) == minus_42);
    BOOST_TEST(to_wstring(uint128{42U}) == plus_42);

    test<uint128>();
    test<int128>();

    test_builtin<std::int8_t>();
    test_builtin<std::uint8_t>();
    test_builtin<std::int16_t>();
    test_builtin<std::uint16_t>();
    test_builtin<std::int32_t>();
    test_builtin<std::uint32_t>();
    test_builtin<std::int64_t>();
    test_builtin<std::uint64_t>();

    return boost::report_errors();
}
