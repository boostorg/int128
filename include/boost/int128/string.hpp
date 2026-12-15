// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_STRING_HPP
#define BOOST_INT128_STRING_HPP

#include <boost/int128/int128.hpp>
#include <boost/int128/detail/mini_to_chars.hpp>

#ifndef BOOST_INT128_BUILD_MODULE

#include <string>

#endif

namespace boost {
namespace int128 {
namespace detail {

// Maps '-' or a decimal digit from the ordinary literal encoding to the
// wide literal encoding. Those encodings can differ (__STDC_MB_MIGHT_NEQ_WC__).
constexpr wchar_t widen_decimal_char(const char c) noexcept
{
    if (c == '-')
    {
        return L'-';
    }

    // '0'..'9' are contiguous in both the ordinary and wide literal encodings.
    // wchar_t is unsigned on some targets (e.g. aarch64 Linux), so cast the offset first.
    return static_cast<wchar_t>(L'0' + static_cast<wchar_t>(c - '0'));
}

} // namespace detail

template <typename T>
auto to_string(const T& value) -> std::enable_if_t<(std::is_same<T, int128>::value || std::is_same<T, uint128>::value), std::string>
{
    char buffer[detail::mini_to_chars_buffer_size];
    const auto last {detail::mini_to_chars(buffer, value, 10, false)};
    return std::string{last, buffer + sizeof(buffer) - 1};
}

template <typename T>
auto to_wstring(const T& value) -> std::enable_if_t<(std::is_same<T, int128>::value || std::is_same<T, uint128>::value), std::wstring>
{
    char buffer[detail::mini_to_chars_buffer_size];
    const auto first {detail::mini_to_chars(buffer, value, 10, false)};
    const auto last {buffer + sizeof(buffer) - 1};

    wchar_t wide[detail::mini_to_chars_buffer_size];
    auto out {wide};
    for (auto it {first}; it != last; ++it, ++out)
    {
        *out = detail::widen_decimal_char(*it);
    }

    return std::wstring{wide, out};
}

} // namespace int128
} // namespace boost

#endif // BOOST_INT128_STRING_HPP
