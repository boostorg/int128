// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_IOSTREAM_HPP
#define BOOST_INT128_IOSTREAM_HPP

#include <boost/int128/int128.hpp>
#include <boost/int128/detail/mini_from_chars.hpp>
#include <boost/int128/detail/mini_to_chars.hpp>
#include <boost/int128/detail/utilities.hpp>
#include <boost/int128/detail/config.hpp>

#ifndef BOOST_INT128_BUILD_MODULE

#include <type_traits>
#include <iostream>
#include <iomanip>
#include <cstddef>
#include <cstring>
#include <limits>

// libstdc++ cancels a thread (pthread_cancel) by unwinding with abi::__forced_unwind, which
// must be rethrown by every handler that catches it
#if defined(__GLIBCXX__)
#include <cxxabi.h>
#endif

#endif

namespace boost {
namespace int128 {

namespace detail {

template <typename T>
struct streamable_overload
{
    static constexpr bool value = std::is_same<T, uint128>::value || std::is_same<T, int128>::value;
};

template <typename T>
BOOST_INT128_INLINE_CONSTEXPR bool is_streamable_overload_v = streamable_overload<T>::value;

} // namespace detail

#if defined(__GNUC__) && __GNUC__ >= 5 && __GNUC__ < 11
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wsign-conversion"
#endif

namespace detail {

// Reads the characters of a number one at a time from a stream buffer, the way std::num_get reads.
// A character is only peeked until it is known to belong to the number, so the first character
// that does not belong is never consumed and nothing is ever put back. A character that does not
// narrow to char unchanged (a wide letter whose low byte is a digit) is not part of the number.
// Returns the error state to set: eofbit if the end of input was reached, failbit if no value
// was read, in which case v is zero. A sign and a 0x prefix that were read stay consumed.
template <typename charT, typename traits, typename LibIntegerType>
auto extract_integer(std::basic_streambuf<charT, traits>* sb, const std::ios_base::fmtflags flags, LibIntegerType& v) -> std::ios_base::iostate
{
    bool hit_eof {false};

    // The next character as plain ASCII, or '\0' for the end of input or a character that is not
    const auto peek = [sb, &hit_eof]() -> char
    {
        const auto next {sb->sgetc()};
        if (traits::eq_int_type(next, traits::eof()))
        {
            hit_eof = true;
            return '\0';
        }

        const auto as_char {traits::to_char_type(next)};
        const auto narrowed {static_cast<char>(as_char)};
        return traits::eq(static_cast<charT>(narrowed), as_char) ? narrowed : '\0';
    };

    int base {10};
    if (flags & std::ios_base::oct)
    {
        // A leading zero is an ordinary digit in base 8
        base = 8;
    }
    else if (flags & std::ios_base::hex)
    {
        base = 16;
    }

    // The sign and the significant digits, ready for from_chars. Leading zeros are counted
    // but not stored, so the run of digits can be any length.
    char buffer[mini_to_chars_buffer_size] {};
    std::size_t length {0};
    std::size_t sign_length {0};
    std::size_t digits {0};
    bool first_digit_is_zero {false};
    bool prefix_seen {false};
    bool too_long {false};

    auto c {peek()};

    // An unsigned type does not accept a sign, so it is left in the stream and is not a digit
    BOOST_INT128_IF_CONSTEXPR (std::numeric_limits<LibIntegerType>::is_signed)
    {
        if (c == '-')
        {
            buffer[length++] = '-';
            sign_length = 1U;
            sb->sbumpc();
            c = peek();
        }
    }

    while (true)
    {
        const auto digit {static_cast<int>(impl::digit_from_char(c))};

        if (digit >= base)
        {
            // 0x or 0X directly after a single leading zero is a prefix, not part of the value
            if (base == 16 && !prefix_seen && digits == 1U && first_digit_is_zero && (c == 'x' || c == 'X'))
            {
                prefix_seen = true;
                digits = 0U;
                length = sign_length;
                sb->sbumpc();
                c = peek();
                continue;
            }

            break;
        }

        if (digits == 0U)
        {
            first_digit_is_zero = digit == 0;
        }

        ++digits;

        if (length > sign_length || digit != 0)
        {
            if (length + 1U < mini_to_chars_buffer_size)
            {
                buffer[length++] = c;
            }
            else
            {
                // More significant digits than any 128-bit value has in these bases
                too_long = true;
            }
        }

        sb->sbumpc();
        c = peek();
    }

    std::ios_base::iostate state {std::ios_base::goodbit};
    if (hit_eof)
    {
        state |= std::ios_base::eofbit;
    }

    // from_chars returns the negated number of characters consumed on success, so anything
    // not negative is an errno value (EDOM for a value that does not fit)
    bool good {digits != 0U && !too_long};
    LibIntegerType value {};

    if (good && length > sign_length)
    {
        good = from_chars(buffer, buffer + length, value, base) < 0;
    }

    if (good)
    {
        v = value;
    }
    else
    {
        v = LibIntegerType{};
        state |= std::ios_base::failbit;
    }

    return state;
}

// Sets badbit without letting the stream's exception mask throw. The handler is catch (...)
// because the std::ios_base::failure thrown by setstate can be a different type than the
// one named here (the old string ABI of GCC 5).
template <typename charT, typename traits>
void set_badbit_no_throw(std::basic_istream<charT, traits>& is)
{
    #ifndef BOOST_INT128_DISABLE_EXCEPTIONS

    try
    {
        is.setstate(std::ios_base::badbit);
    }
    catch (...)
    {
    }

    #else

    static_cast<void>(is);

    #endif
}

} // namespace detail

BOOST_INT128_EXPORT template <typename charT, typename traits, typename LibIntegerType>
auto operator>>(std::basic_istream<charT, traits>& is, LibIntegerType& v)
    -> std::enable_if_t<detail::is_streamable_overload_v<LibIntegerType>, std::basic_istream<charT, traits>&>
{
    // Skips leading whitespace only if skipws is set, and sets failbit (and eofbit at the end of
    // the input) when there is nothing to read
    const typename std::basic_istream<charT, traits>::sentry sentry {is, false};

    if (!sentry)
    {
        v = LibIntegerType{};
        return is;
    }

    std::ios_base::iostate state {std::ios_base::goodbit};

    #ifndef BOOST_INT128_DISABLE_EXCEPTIONS

    // Like the builtin types: an exception from the stream buffer sets badbit and is
    // rethrown only if badbit is in the exception mask
    try
    {
        state = detail::extract_integer(is.rdbuf(), is.flags(), v);
    }
    #if defined(__GLIBCXX__)
    catch (abi::__forced_unwind&)
    {
        detail::set_badbit_no_throw(is);
        throw;
    }
    #endif
    catch (...)
    {
        detail::set_badbit_no_throw(is);

        if ((is.exceptions() & std::ios_base::badbit) != 0)
        {
            throw;
        }
    }

    #else

    state = detail::extract_integer(is.rdbuf(), is.flags(), v);

    #endif

    if (state != std::ios_base::goodbit)
    {
        is.setstate(state);
    }

    return is;
}

#if defined(__GNUC__) && __GNUC__ >= 5 && __GNUC__ < 11
#  pragma GCC diagnostic pop
#endif

BOOST_INT128_EXPORT template <typename charT, typename traits, typename LibIntegerType>
auto operator<<(std::basic_ostream<charT, traits>& os, const LibIntegerType& v)
    -> std::enable_if_t<detail::is_streamable_overload_v<LibIntegerType>, std::basic_ostream<charT, traits>&>
{
    char buffer[detail::mini_to_chars_buffer_size] {};

    const auto flags {os.flags()};
    int base {10};
    bool uppercase {false};
    if (flags & std::ios_base::oct)
    {
        base = 8;
    }
    else if (flags & std::ios_base::hex)
    {
        base = 16;
    }

    if (flags & std::ios_base::uppercase)
    {
        uppercase = true;
    }

    // mini_to_chars already writes a leading '-' for a negative int128
    auto digits_first {detail::mini_to_chars(buffer, v, base, uppercase)};
    const bool negative {*digits_first == '-'};

    if (negative)
    {
        ++digits_first;
    }

    // "head" is the sign and the base prefix, kept as its own short run so that
    // std::internal can place the fill between it and the digits; the digits
    // themselves never move, unlike an earlier version of this function that spliced
    // the prefix in front of an already-written sign, which gave "0x-ff" instead of
    // "-0xff"
    char head[3] {};
    std::size_t head_len {0};

    if (negative)
    {
        head[head_len++] = '-';
    }
    else
    {
        // showpos prints a '+' for a non-negative int128 in decimal only, exactly like
        // the builtin signed integer types; uint128 (is_signed false) never prints one
        BOOST_INT128_IF_CONSTEXPR (std::numeric_limits<LibIntegerType>::is_signed)
        {
            if ((flags & std::ios_base::showpos) && base == 10)
            {
                head[head_len++] = '+';
            }
        }
    }

    // A zero prints as a bare "0" with showbase, the same as the builtin types
    if ((flags & std::ios_base::showbase) && v != 0U)
    {
        if (base == 8)
        {
            head[head_len++] = '0';
        }
        else if (base == 16)
        {
            head[head_len++] = '0';
            head[head_len++] = uppercase ? 'X' : 'x';
        }
    }

    const auto digits_len {static_cast<std::size_t>(detail::strlen(digits_first))};
    const auto total_len {head_len + digits_len};

    // A formatted output function always consumes the requested width, whether or not
    // any padding is actually needed
    const auto requested_width {os.width()};
    os.width(0);
    const std::size_t pad {(requested_width > 0 && static_cast<std::size_t>(requested_width) > total_len) ?
                            static_cast<std::size_t>(requested_width) - total_len : std::size_t{0}};

    const charT fill_char {os.fill()};
    const auto adjust {flags & std::ios_base::adjustfield};

    charT t_head[3] {};
    charT t_digits[detail::mini_to_chars_buffer_size] {};

    // Widened element by element even for char: a std::memcpy here makes GCC 15 ICE
    // (nonnull_arg_p) when this is instantiated from the module in a consumer
    for (std::size_t i {}; i < head_len; ++i)
    {
        t_head[i] = static_cast<charT>(head[i]);
    }

    for (std::size_t i {}; i < digits_len; ++i)
    {
        t_digits[i] = static_cast<charT>(digits_first[i]);
    }

    // Unformatted output (write, put): the width was already consumed above, so using
    // the formatted inserters here would pad a second time
    const auto write_fill = [&os, fill_char](const std::size_t n)
    {
        for (std::size_t i {}; i < n; ++i)
        {
            os.put(fill_char);
        }
    };

    if (adjust == std::ios_base::left)
    {
        os.write(t_head, static_cast<std::streamsize>(head_len));
        os.write(t_digits, static_cast<std::streamsize>(digits_len));
        write_fill(pad);
    }
    else if (adjust == std::ios_base::internal)
    {
        os.write(t_head, static_cast<std::streamsize>(head_len));
        write_fill(pad);
        os.write(t_digits, static_cast<std::streamsize>(digits_len));
    }
    else
    {
        // right, or no adjustfield flag set: the builtin signed and unsigned integer
        // types both pad before the whole sign-and-prefix-and-digits sequence here
        write_fill(pad);
        os.write(t_head, static_cast<std::streamsize>(head_len));
        os.write(t_digits, static_cast<std::streamsize>(digits_len));
    }

    return os;
}

} // namespace int128
} // namespace boost

#endif // BOOST_INT128_IOSTREAM_HPP
