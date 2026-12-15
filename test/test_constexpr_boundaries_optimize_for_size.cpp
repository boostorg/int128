// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

// Runs test_constexpr_boundaries.cpp through the compact division selected by BOOST_INT128_OPTIMIZE_FOR_SIZE,
// which is the default on AVR, so that it is checked on every host against the builtin types.

#define BOOST_INT128_OPTIMIZE_FOR_SIZE
#include "test_constexpr_boundaries.cpp"
