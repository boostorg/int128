// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

// Uses the common uint128 and int128 operations together so the avr workflow can link them for
// an ATmega168 (16 KB of flash). If a change makes the library no longer fit, the link fails.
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

} // namespace

int main()
{
    const uint128 a {input[0], input[1]};
    const uint128 b {input[2], input[3]};
    const auto sa {static_cast<int128>(a)};
    const auto sb {static_cast<int128>(b)};
    const auto amount {static_cast<int>(input[0] % 128U)};

    store(a + b);
    store(a - b);
    store(a * b);
    store(a / b);
    store(a % b);
    store(static_cast<uint128>(sa / sb));
    store(static_cast<uint128>(sa % sb));
    store(a << amount);
    store(a >> amount);
    store(static_cast<uint128>(sa >> amount));
    store(uint128{0U, a < b ? 1U : 0U});
    store(uint128{0U, sa < sb ? 1U : 0U});

    return 0;
}
