// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

// Runs uint128 and int128 arithmetic on an 8-bit AVR under simavr. Every line written to UART0
// holds an operation, its two operands and the result in hex. check_avr_output.py recomputes
// each line with Python integers, so the reference is independent of this library.

#include <boost/int128/int128.hpp>
#include <boost/int128/cstdlib.hpp>

#include <avr/interrupt.h>
#include <avr/io.h>
#include <avr/sleep.h>

#include <cstdint>

using boost::int128::int128;
using boost::int128::uint128;

// The constexpr path is checked by the compiler for AVR as well
static_assert(uint128{1U, 0U} / uint128{0U, 3U} == uint128{0U, UINT64_C(0x5555555555555555)}, "unsigned division");
static_assert(uint128{1U, 0U} % uint128{0U, 3U} == uint128{0U, 1U}, "unsigned remainder");
static_assert(int128{-7} / int128{2} == int128{-3}, "signed division truncates toward zero");
static_assert(int128{-7} % int128{2} == int128{-1}, "signed remainder takes the sign of the dividend");
static_assert(boost::int128::div(int128{7}, int128{-2}).quot == int128{-3}, "cstdlib div quotient");
static_assert(boost::int128::div(int128{7}, int128{-2}).rem == int128{1}, "cstdlib div remainder");

namespace {

void put_char(const char c)
{
    while ((UCSR0A & (1U << UDRE0)) == 0U)
    {
    }
    UDR0 = static_cast<std::uint8_t>(c);
}

void put_string(const char* s)
{
    while (*s != '\0')
    {
        put_char(*s);
        ++s;
    }
}

void put_word(const std::uint64_t word)
{
    constexpr char digits[] {"0123456789abcdef"};
    for (auto shift {60}; shift >= 0; shift -= 4)
    {
        put_char(digits[static_cast<std::uint8_t>(word >> shift) & 0xFU]);
    }
}

void put_value(const uint128 value)
{
    put_word(value.high);
    put_word(value.low);
}

void put_decimal(unsigned value)
{
    char buffer[6] {};
    auto i {sizeof(buffer) - 1U};
    do
    {
        buffer[--i] = static_cast<char>('0' + value % 10U);
        value /= 10U;
    } while (value != 0U);
    put_string(buffer + i);
}

unsigned line_count {};

void emit(const char* op, const uint128 lhs, const uint128 rhs, const uint128 result)
{
    put_string(op);
    put_char(' ');
    put_value(lhs);
    put_char(' ');
    put_value(rhs);
    put_char(' ');
    put_value(result);
    put_char('\n');
    ++line_count;
}

// splitmix64: a fixed seed keeps the run reproducible
std::uint64_t rng_state {UINT64_C(0x9E3779B97F4A7C15)};

std::uint64_t next_random()
{
    rng_state += UINT64_C(0x9E3779B97F4A7C15);
    auto z {rng_state};
    z = (z ^ (z >> 30)) * UINT64_C(0xBF58476D1CE4E5B9);
    z = (z ^ (z >> 27)) * UINT64_C(0x94D049BB133111EB);
    return z ^ (z >> 31);
}

// Operands of different widths reach every branch of the division and multiplication paths
uint128 random_operand()
{
    const auto shape {next_random() % 7U};
    uint128 value {};
    switch (shape)
    {
        case 0U:
            value = uint128{next_random(), next_random()};
            break;
        case 1U:
            value = uint128{0U, next_random()};
            break;
        case 2U:
            value = uint128{0U, next_random() & UINT32_MAX};
            break;
        case 3U:
            value = uint128{0U, next_random() & 0xFFU};
            break;
        case 4U:
            value = uint128{next_random() & 0xFFU, next_random()};
            break;
        case 5U:
            value = uint128{0U, 1U} << static_cast<int>(next_random() % 128U);
            break;
        default:
            value = uint128{next_random() >> 32U, 0U};
            break;
    }

    // Half of the narrow values become negative when read as int128
    if ((next_random() & 1U) != 0U)
    {
        value = uint128{0U, 0U} - value;
    }

    return value;
}

void run_case(const uint128 a, const uint128 b)
{
    const auto sa {static_cast<int128>(a)};
    const auto sb {static_cast<int128>(b)};
    const auto amount {static_cast<int>(b.low % 128U)};

    emit("add", a, b, a + b);
    emit("sub", a, b, a - b);
    emit("mul", a, b, a * b);
    emit("ult", a, b, uint128{0U, a < b ? 1U : 0U});
    emit("slt", a, b, uint128{0U, sa < sb ? 1U : 0U});
    emit("shl", a, b, a << amount);
    emit("shr", a, b, a >> amount);
    emit("sar", a, b, static_cast<uint128>(sa >> amount));

    if (b != 0U)
    {
        emit("udiv", a, b, a / b);
        emit("umod", a, b, a % b);

        const auto unsigned_res {boost::int128::div(a, b)};
        emit("udiv", a, b, unsigned_res.quot);
        emit("umod", a, b, unsigned_res.rem);
    }

    // The minimum value divided by -1 overflows, which is undefined for the builtin types too
    const auto overflows {sa == int128{INT64_MIN, 0U} && sb == int128{-1}};
    if (b != 0U && !overflows)
    {
        emit("sdiv", a, b, static_cast<uint128>(sa / sb));
        emit("smod", a, b, static_cast<uint128>(sa % sb));

        const auto signed_res {boost::int128::div(sa, sb)};
        emit("sdiv", a, b, static_cast<uint128>(signed_res.quot));
        emit("smod", a, b, static_cast<uint128>(signed_res.rem));
    }

    // Built-in integer operands go through their own overloads
    const auto narrow {static_cast<std::uint32_t>(b.low)};
    const auto narrow_u128 {uint128{0U, narrow}};
    emit("mul", a, narrow_u128, a * narrow);
    if (narrow != 0U)
    {
        emit("udiv", a, narrow_u128, a / narrow);
        emit("umod", a, narrow_u128, a % narrow);
    }
    if (b != 0U)
    {
        emit("udiv", narrow_u128, b, narrow / b);
        emit("umod", narrow_u128, b, narrow % b);
    }

    const auto signed_narrow {static_cast<std::int32_t>(narrow)};
    const auto signed_narrow_u128 {static_cast<uint128>(int128{signed_narrow})};
    if (signed_narrow != 0 && !(sa == int128{INT64_MIN, 0U} && signed_narrow == -1))
    {
        emit("sdiv", a, signed_narrow_u128, static_cast<uint128>(sa / signed_narrow));
        emit("smod", a, signed_narrow_u128, static_cast<uint128>(sa % signed_narrow));
    }
    if (b != 0U)
    {
        emit("sdiv", signed_narrow_u128, b, static_cast<uint128>(signed_narrow / sb));
        emit("smod", signed_narrow_u128, b, static_cast<uint128>(signed_narrow % sb));
    }
}

} // namespace

int main()
{
    UCSR0B = static_cast<std::uint8_t>(1U << TXEN0);

    const auto int128_min {uint128{UINT64_C(0x8000000000000000), 0U}};
    const auto all_ones {uint128{UINT64_MAX, UINT64_MAX}};
    const uint128 edge_values[] {uint128{0U, 0U}, uint128{0U, 1U}, uint128{0U, 2U}, all_ones, int128_min,
                                 int128_min + 1U, int128_min - 1U, uint128{1U, 0U}, uint128{0U, UINT64_MAX}};

    for (const auto& a : edge_values)
    {
        for (const auto& b : edge_values)
        {
            run_case(a, b);
        }
    }

    for (auto i {0}; i < 96; ++i)
    {
        run_case(random_operand(), random_operand());
    }

    put_string("DONE ");
    put_decimal(line_count);
    put_char('\n');

    // simavr exits when the core sleeps with interrupts disabled
    cli();
    sleep_mode();

    return 0;
}
