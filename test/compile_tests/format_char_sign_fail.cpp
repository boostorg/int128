// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt
//
// The c presentation type does not take a sign. The parser rejects it, and with a literal format
// string that is a compile error, as it is for the builtin integers.

#include <boost/int128/format.hpp>
#include <format>

int main()
{
    const auto text {std::format("{:+c}", boost::int128::uint128 {65U})};

    return static_cast<int>(text.size());
}
