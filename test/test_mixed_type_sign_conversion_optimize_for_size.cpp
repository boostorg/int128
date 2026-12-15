// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

// Runs test_mixed_type_sign_conversion.cpp through the compact routines selected by BOOST_INT128_OPTIMIZE_FOR_SIZE,
// which is the default on AVR, so that they are checked on every host.

#define BOOST_INT128_OPTIMIZE_FOR_SIZE
#include "test_mixed_type_sign_conversion.cpp"
