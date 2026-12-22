// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

// Uses the common uint128 and int128 operations together so the avr workflow can link them for
// an ATmega88PA (8 KB of flash). If a change makes the library no longer fit, the link fails.
// Each family of operations gets its own function, as a real program spreads its uses.
// See https://github.com/boostorg/int128/issues/554

#include <boost/int128/int128.hpp>

#include <cstdint>

using boost::int128::int128;
using boost::int128::uint128;

// volatile keeps the operands unknown and the results observable
volatile std::uint64_t input[4] {UINT64_C(1), UINT64_C(2), UINT64_C(3), UINT64_C(4)};
volatile std::uint64_t output[2] {};

namespace {

void store(const uint128 value)
{
    output[0] = value.low;
    output[1] = value.high;
}

uint128 load_a()
{
    return uint128{input[0], input[1]};
}

uint128 load_b()
{
    return uint128{input[2], input[3]};
}

__attribute__((noinline)) void arithmetic()
{
    const auto a {load_a()};
    const auto b {load_b()};

    store(a + b);
    store(a - b);
    store(a * b);
    store(a * static_cast<std::uint32_t>(input[1]));
}

__attribute__((noinline)) void division()
{
    const auto a {load_a()};
    const auto b {load_b()};
    const auto sa {static_cast<int128>(a)};
    const auto sb {static_cast<int128>(b)};

    store(a / b);
    store(a % b);
    store(static_cast<uint128>(sa / sb));
    store(static_cast<uint128>(sa % sb));
}

__attribute__((noinline)) void shifts()
{
    const auto a {load_a()};
    const auto amount {static_cast<int>(input[0] % 128U)};

    store(a << amount);
    store(a >> amount);
    store(static_cast<uint128>(static_cast<int128>(a) >> amount));
}

__attribute__((noinline)) void comparisons()
{
    const auto a {load_a()};
    const auto b {load_b()};
    const auto sa {static_cast<int128>(a)};
    const auto sb {static_cast<int128>(b)};

    store(uint128{0U, a < b ? 1U : 0U});
    store(uint128{0U, sa < sb ? 1U : 0U});
    store(uint128{0U, a == b ? 1U : 0U});
    store(uint128{0U, a < static_cast<std::uint32_t>(input[2]) ? 1U : 0U});
    store(uint128{0U, sa < static_cast<std::int32_t>(input[3]) ? 1U : 0U});
    store(uint128{0U, a != 0U ? 1U : 0U});
}

__attribute__((noinline)) void unary()
{
    const auto a {load_a()};
    const auto sa {static_cast<int128>(a)};

    store(static_cast<uint128>(-sa));
    store(static_cast<uint128>(abs(sa)));

    auto counter {a};
    ++counter;
    store(counter);
}

__attribute__((noinline)) void bitwise()
{
    const auto a {load_a()};
    const auto b {load_b()};

    store(a & b);
    store(a | b);
    store(static_cast<uint128>(static_cast<int128>(a) ^ static_cast<int128>(b)));
    store(~a);
}

} // namespace

int main()
{
    arithmetic();
    division();
    shifts();
    comparisons();
    unary();
    bitwise();

    return 0;
}
