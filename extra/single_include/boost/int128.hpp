// boost.int128 - amalgamated single-header build.
// Auto-generated: all internal boost/int128 headers inlined into one file
// for use in Compiler Explorer and other single-file environments.
// Do not edit by hand; regenerate with extra/amalgamate.py.
//
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

// ===== BEGIN boost/int128.hpp =====
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_HPP
#define BOOST_INT128_HPP

// ===== BEGIN boost/int128/int128.hpp =====
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_INT128_HPP
#define BOOST_INT128_INT128_HPP

// ===== BEGIN boost/int128/detail/fwd.hpp =====
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_DETAIL_FWD_HPP
#define BOOST_INT128_DETAIL_FWD_HPP

// ===== BEGIN boost/int128/detail/config.hpp =====
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_DETAIL_CONFIG_HPP
#define BOOST_INT128_DETAIL_CONFIG_HPP

// A handful of detail-namespace entities are exercised directly by the module
// test suite. BOOST_int128EST_EXPORT exports them only when the module is built
// for testing (BOOST_INT128_EXPORT_TESTING), so the normal module API stays limited
// to the public interface. It expands to nothing in ordinary (header) builds.
#if defined(BOOST_INT128_BUILD_MODULE) && defined(BOOST_INT128_EXPORT_TESTING)
#  define BOOST_int128EST_EXPORT export
#else
#  define BOOST_int128EST_EXPORT
#endif

// The SYCL device target (spir64) has no native 128-bit integer, so force the portable
// code path on the device pass. This mirrors a user-supplied BOOST_INT128_NO_BUILTIN_INT128
// and keeps host/device selection consistent even though __x86_64__ stays defined on device.
#if defined(__SYCL_DEVICE_ONLY__) && !defined(BOOST_INT128_NO_BUILTIN_INT128)
#  define BOOST_INT128_NO_BUILTIN_INT128
#endif

// Use 128-bit integers.
// The SYCL device target (spir64) has no native 128-bit integer, so on the device pass
// we fall back to the portable path (the same one used on platforms without __int128).
#if (defined(BOOST_HAS_INT128) || (defined(__SIZEOF_INT128__) && !defined(_MSC_VER))) && !defined(__SYCL_DEVICE_ONLY__) && !defined(BOOST_INT128_NO_BUILTIN_INT128)

#define BOOST_INT128_HAS_INT128

#define BOOST_INT128_BUILTIN_CONSTEXPR constexpr

namespace boost {
namespace int128 {
namespace detail {

// A module consumer receives these aliases from the import, so only declare them
// in ordinary builds and in the module interface unit itself; declaring them again
// in a consumer would give a second, distinct type and break overload resolution.
#if !defined(BOOST_INT128_BUILD_MODULE) || defined(BOOST_INT128_INTERFACE_UNIT)

// Avoids pedantic warnings
#ifdef __GNUC__

BOOST_int128EST_EXPORT __extension__ using builtin_i128 = __int128 ;
BOOST_int128EST_EXPORT __extension__ using builtin_u128 = unsigned __int128 ;

#else

BOOST_int128EST_EXPORT using builtin_i128 = __int128 ;
BOOST_int128EST_EXPORT using builtin_u128 = unsigned __int128;

#endif

#endif // declare builtin aliases

} // namespace detail
} // namespace int128
} // namespace boost

#elif __has_include(<__msvc_int128.hpp>) && _MSVC_LANG >= 202002L && !defined(__SYCL_DEVICE_ONLY__)

#ifndef BOOST_INT128_BUILD_MODULE
#include <__msvc_int128.hpp>
#endif

#define BOOST_INT128_HAS_MSVC_INT128

#if _MSC_VER >= 1945
#define BOOST_INT128_BUILTIN_CONSTEXPR constexpr
#else
#define BOOST_INT128_BUILTIN_CONSTEXPR inline
#endif

namespace boost {
namespace int128 {
namespace detail {

// See the note above: skip the re-declaration in a module consumer.
#if !defined(BOOST_INT128_BUILD_MODULE) || defined(BOOST_INT128_INTERFACE_UNIT)

BOOST_int128EST_EXPORT using builtin_i128 = std::_Signed128;
BOOST_int128EST_EXPORT using builtin_u128 = std::_Unsigned128;

#endif

} // namespace detail
} // namespace int128
} // namespace boost

// Sidesteps an MSVC ambiguity between uint128/int128's own operator<</operator| and
// std::_Unsigned128/_Signed128's hidden friends
#if !defined(BOOST_INT128_BUILD_MODULE) || defined(BOOST_INT128_INTERFACE_UNIT)

namespace boost {
namespace int128_detail {

BOOST_INT128_BUILTIN_CONSTEXPR std::_Unsigned128 builtin128_from_words(const unsigned long long hi, const unsigned long long lo) noexcept
{
    return (static_cast<std::_Unsigned128>(hi) << 64) | static_cast<std::_Unsigned128>(lo);
}

BOOST_INT128_BUILTIN_CONSTEXPR std::_Unsigned128 builtin128_shr_u(const std::_Unsigned128 v, const unsigned long long amount) noexcept
{
    return v >> amount;
}

BOOST_INT128_BUILTIN_CONSTEXPR std::_Signed128 builtin128_shr_i(const std::_Signed128 v, const unsigned long long amount) noexcept
{
    return v >> amount;
}

BOOST_INT128_BUILTIN_CONSTEXPR std::_Unsigned128 builtin128_shl_u(const std::_Unsigned128 v, const unsigned long long amount) noexcept
{
    return v << amount;
}

BOOST_INT128_BUILTIN_CONSTEXPR std::_Unsigned128 builtin128_and_u(const std::_Unsigned128 v, const std::_Unsigned128 mask) noexcept
{
    return v & mask;
}

BOOST_INT128_BUILTIN_CONSTEXPR std::_Signed128 builtin128_and_i(const std::_Signed128 v, const std::_Signed128 mask) noexcept
{
    return v & mask;
}

} // namespace int128_detail
} // namespace boost

#endif

#endif // builtin 128-bit detection

// Determine endianness
#if defined(_WIN32)

#define BOOST_INT128_ENDIAN_BIG_BYTE 0
#define BOOST_INT128_ENDIAN_LITTLE_BYTE 1

#elif defined(__BYTE_ORDER__)

#define BOOST_INT128_ENDIAN_BIG_BYTE (__BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#define BOOST_INT128_ENDIAN_LITTLE_BYTE (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)

#else

#error Could not determine endian type. Please file an issue at https://github.com/cppalliance/INT128 with your architecture

#endif // Determine endianness

// Is constant evaluated detection
#ifdef __cpp_lib_is_constant_evaluated
#  define BOOST_INT128_HAS_IS_CONSTANT_EVALUATED
#endif

#ifdef __has_builtin
#  if __has_builtin(__builtin_is_constant_evaluated)
#    define BOOST_INT128_HAS_BUILTIN_IS_CONSTANT_EVALUATED
#  endif
#endif

//
// MSVC also supports __builtin_is_constant_evaluated if it's recent enough:
//
#if defined(_MSC_FULL_VER) && (_MSC_FULL_VER >= 192528326)
#  define BOOST_INT128_HAS_BUILTIN_IS_CONSTANT_EVALUATED
#endif

//
// As does GCC-9:
//
#if defined(__GNUC__) && (__GNUC__ >= 9) && !defined(BOOST_INT128_HAS_BUILTIN_IS_CONSTANT_EVALUATED)
#  define BOOST_INT128_HAS_BUILTIN_IS_CONSTANT_EVALUATED
#endif

#if defined(BOOST_INT128_HAS_IS_CONSTANT_EVALUATED) && !(defined(__CUDACC__) && defined(BOOST_INT128_ENABLE_CUDA))
#  define BOOST_INT128_IS_CONSTANT_EVALUATED(x) std::is_constant_evaluated()
#elif defined(BOOST_INT128_HAS_BUILTIN_IS_CONSTANT_EVALUATED) && !(defined(__CUDACC__) && defined(BOOST_INT128_ENABLE_CUDA))
#  define BOOST_INT128_IS_CONSTANT_EVALUATED(x) __builtin_is_constant_evaluated()
#else
#  define BOOST_INT128_IS_CONSTANT_EVALUATED(x) false
#  define BOOST_INT128_NO_CONSTEVAL_DETECTION
#endif

// https://github.com/llvm/llvm-project/issues/55638
#if defined(__clang__) && __cplusplus > 202002L && __clang_major__ < 17
#  undef BOOST_INT128_IS_CONSTANT_EVALUATED
#  define BOOST_INT128_IS_CONSTANT_EVALUATED(x) false
#  define BOOST_INT128_NO_CONSTEVAL_DETECTION
#endif

#if defined(_MSC_VER)
#  define BOOST_INT128_FORCE_INLINE __forceinline
#elif defined(__GNUC__) || defined(__clang__)
#  define BOOST_INT128_FORCE_INLINE __attribute__((always_inline)) inline
#else
#  define BOOST_INT128_FORCE_INLINE inline
#endif

#if defined(_MSC_VER)
#  define BOOST_INT128_NO_INLINE __declspec(noinline)
#elif defined(__GNUC__) || defined(__clang__)
#  define BOOST_INT128_NO_INLINE __attribute__((noinline))
#else
#  define BOOST_INT128_NO_INLINE
#endif

// Favor code size over speed on targets that emulate 64-bit arithmetic in software, such as 8-bit AVR.
// BOOST_INT128_NO_OPTIMIZE_FOR_SIZE opts back out of the automatic selection.
#if defined(__AVR__) && !defined(BOOST_INT128_OPTIMIZE_FOR_SIZE) && !defined(BOOST_INT128_NO_OPTIMIZE_FOR_SIZE)
#  define BOOST_INT128_OPTIMIZE_FOR_SIZE
#endif

// The compact routines work on the bytes of the objects at run time, which needs little-endian
// storage and a way to recognize constant evaluation. Constant evaluation keeps the default code.
#if defined(BOOST_INT128_OPTIMIZE_FOR_SIZE) && BOOST_INT128_ENDIAN_LITTLE_BYTE && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION)
#  define BOOST_INT128_SIZE_CORES
#endif

// MinGW defines the MSVC platform macros (_M_AMD64, _M_IX86, _M_ARM64) for source
// compatibility, but it provides the GNU intrinsics rather than the MSVC ones. Every
// guard selecting an MSVC-only intrinsic (__shiftleft128, _umul128, __umulh, _BitScan*,
// __popcnt*, ...) therefore has to exclude GNU-mode compilers with !defined(__GNUC__).
#ifdef __x86_64__

#ifndef BOOST_INT128_BUILD_MODULE
#  include <x86intrin.h>
#  include <emmintrin.h>
#endif

#  ifdef __ADX__
#    define BOOST_INT128_ADD_CARRY _addcarryx_u64
#    define BOOST_INT128_SUB_BORROW _subborrow_u64
#  else
#    define BOOST_INT128_ADD_CARRY _addcarry_u64
#    define BOOST_INT128_SUB_BORROW _subborrow_u64
#  endif

#elif defined(_M_AMD64)

#ifndef BOOST_INT128_BUILD_MODULE
#  include <intrin.h>
#endif

#  ifdef __ADX__
#    define BOOST_INT128_ADD_CARRY _addcarryx_u64
#    define BOOST_INT128_SUB_BORROW _subborrow_u64
#  else
#    define BOOST_INT128_ADD_CARRY _addcarry_u64
#    define BOOST_INT128_SUB_BORROW _subborrow_u64
#  endif

#elif defined(__i386__)

#ifndef BOOST_INT128_BUILD_MODULE
#  include <emmintrin.h>
#endif

#elif defined(_M_IX86)

#ifndef BOOST_INT128_BUILD_MODULE
#  include <intrin.h>
#endif

#endif // Platform macros

// GCC on ARM64 branches on the high word test of the two word ordering comparisons, which
// mispredicts on mixed data and keeps loops scalar, so it uses the branch free form instead.
// Clang (any target) and x86-64 measured slower with that form, so they keep their paths
#if defined(__aarch64__) && defined(__GNUC__) && !defined(__clang__)
#  define BOOST_INT128_HAS_BRANCHLESS_ORDERING
#endif

// Hardware 128-bit by 64-bit unsigned division via the x86-64 DIV instruction
// Excluded on the CUDA and SYCL device passes (the device target is not x86-64)
#if defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__)) && !defined(_MSC_VER) && !defined(__CUDA_ARCH__) && !defined(__SYCL_DEVICE_ONLY__)
#  define BOOST_INT128_HAS_X86_64_DIVQ
#endif

// The builtin is only constexpr from clang-7 or GCC-10. Excluded on the CUDA/SYCL
// device pass: __has_builtin can report true there while the implementation is
// host-only, which silently produces a zero result on device (matches int256's F8 fix)
#if defined(__has_builtin) && !defined(__CUDA_ARCH__) && !defined(__SYCL_DEVICE_ONLY__)
#  if __has_builtin(__builtin_sub_overflow) && ((defined(__clang__) && __clang_major__ >= 7) || (defined(__GNUC__) && __GNUC__ >= 10))
#    define BOOST_INT128_HAS_BUILTIN_SUB_OVERFLOW
#  endif
#  if __has_builtin(__builtin_add_overflow) && ((defined(__clang__) && __clang_major__ >= 7) || (defined(__GNUC__) && __GNUC__ >= 10))
#    define BOOST_INT128_HAS_BUILTIN_ADD_OVERFLOW
#  endif
#endif

#if defined(__cpp_if_constexpr) && __cpp_if_constexpr >= 201606L
#  define BOOST_INT128_HAS_IF_CONSTEXPR
#endif // if constexpr detection

#ifndef BOOST_INT128_BUILD_MODULE
#include <cassert>
#endif

#define BOOST_INT128_ASSERT(x) assert(x)
#define BOOST_INT128_ASSERT_MSG(expr, msg) assert((expr)&&(msg))

#ifdef _MSC_VER
#  define BOOST_INT128_ASSUME(expr) __assume(expr)
#elif defined(__clang__)
#  define BOOST_INT128_ASSUME(expr) __builtin_assume(expr)
#elif defined(__GNUC__)
#  if __GNUC__ >= 5 && __GNUC__ < 13
#    define BOOST_INT128_ASSUME(expr) if (expr) {} else { __builtin_unreachable(); }
#  else
#    define BOOST_INT128_ASSUME(expr) __attribute__((assume(expr)))
#  endif
#elif defined(__has_cpp_attribute)
#  if __has_cpp_attribute(assume)
#    define BOOST_INT128_ASSUME(expr) [[assume(expr)]]
#  else
#    define BOOST_INT128_ASSUME(expr) BOOST_INT128_ASSERT(expr)
#  endif
#else
#  define BOOST_INT128_ASSUME(expr) BOOST_INT128_ASSERT(expr)
#endif

#if defined(__has_builtin)
#define BOOST_INT128_HAS_BUILTIN(x) __has_builtin(x)
#else
#define BOOST_INT128_HAS_BUILTIN(x) false
#endif

#if BOOST_INT128_HAS_BUILTIN(__builtin_expect)
#  define BOOST_INT128_LIKELY(x) __builtin_expect(x, 1)
#  define BOOST_INT128_UNLIKELY(x) __builtin_expect(x, 0)
#else
#  define BOOST_INT128_LIKELY(x) x
#  define BOOST_INT128_UNLIKELY(x) x
#endif

#if !defined(__cpp_if_constexpr) || (__cpp_if_constexpr < 201606L)
#  define BOOST_INT128_NO_CXX17_IF_CONSTEXPR
#endif

#ifndef BOOST_INT128_NO_CXX17_IF_CONSTEXPR
#  define BOOST_INT128_IF_CONSTEXPR if constexpr
#else
#  define BOOST_INT128_IF_CONSTEXPR if
#endif

#if defined(__GNUC__) || defined(__clang__)
#  define BOOST_INT128_UNREACHABLE __builtin_unreachable()
#elif defined(_MSC_VER)
#  define BOOST_INT128_UNREACHABLE __assume(0)
#else
#  define BOOST_INT128_UNREACHABLE std::abort()
#endif

#ifdef BOOST_INT128_BUILD_MODULE
#  define BOOST_INT128_INLINE_CONSTEXPR inline constexpr
#  define BOOST_INT128_EXPORT export
#else
#  define BOOST_INT128_INLINE_CONSTEXPR static constexpr
#  define BOOST_INT128_EXPORT
#endif

// Detect if we can throw or not
// First check if the user said no explicitly
// Then check if it's been disabled elsewhere

#ifdef BOOST_INT128_DISABLE_EXCEPTIONS

#  define BOOST_INT128_THROW_EXCEPTION(expr)

#else

#  ifdef _MSC_VER
#    ifdef _CPPUNWIND
#      define BOOST_INT128_THROW_EXCEPTION(expr) throw expr;
#    else
#      define BOOST_INT128_THROW_EXCEPTION(expr)
#      define BOOST_INT128_DISABLE_EXCEPTIONS
#    endif
#  else
#    ifdef __EXCEPTIONS
#      define BOOST_INT128_THROW_EXCEPTION(expr) throw expr;
#    else
#      define BOOST_INT128_THROW_EXCEPTION(expr)
#      define BOOST_INT128_DISABLE_EXCEPTIONS
#    endif
#endif

#endif // Exceptions

#if defined(__cpp_impl_three_way_comparison) && __cpp_impl_three_way_comparison >= 201907L && __has_include(<compare>)
#  define BOOST_INT128_HAS_SPACESHIP_OPERATOR
#  ifndef BOOST_INT128_BUILD_MODULE
#    include <compare>
#  endif
#endif

// GPU device support. CUDA is auto-detected via __CUDACC__ (opt-in with
// BOOST_INT128_ENABLE_CUDA). SYCL is fully opt-in via BOOST_INT128_ENABLE_SYCL;
// <sycl/sycl.hpp> must be included before <boost/int128.hpp> so SYCL_EXTERNAL exists.
#if defined(__CUDACC__) && defined(BOOST_INT128_ENABLE_CUDA)
#  define BOOST_INT128_CUDA_ENABLED __host__ __device__
#  define BOOST_INT128_HAS_GPU_SUPPORT
#elif defined(BOOST_INT128_ENABLE_SYCL)
#  define BOOST_INT128_SYCL_ENABLED SYCL_EXTERNAL
#  define BOOST_INT128_HAS_GPU_SUPPORT
#endif

#ifndef BOOST_INT128_CUDA_ENABLED
#  define BOOST_INT128_CUDA_ENABLED
#endif
#ifndef BOOST_INT128_SYCL_ENABLED
#  define BOOST_INT128_SYCL_ENABLED
#endif

// Exactly one sub-macro is ever non-empty; expands to "__host__ __device__" (CUDA),
// "SYCL_EXTERNAL" (SYCL), or nothing (host).
#define BOOST_INT128_HOST_DEVICE BOOST_INT128_CUDA_ENABLED BOOST_INT128_SYCL_ENABLED

#if defined(__cpp_consteval)
#  if __cpp_consteval >= 201811L && !defined(BOOST_INT128_HAS_GPU_SUPPORT)
#    define BOOST_INT128_CONSTEVAL consteval
#    define BOOST_INT128_HAS_CONSTEVAL_LITERALS
#  endif
#endif

#ifndef BOOST_INT128_CONSTEVAL
#  define BOOST_INT128_CONSTEVAL constexpr
#endif

// C++23 <stdfloat> extended floating-point types each have their own macro that needs to be checked
#if (__cplusplus > 202002L || (defined(_MSVC_LANG) && _MSVC_LANG > 202002L)) && !defined(BOOST_INT128_HAS_GPU_SUPPORT) && defined(__has_include)
#  if __has_include(<stdfloat>)
#    ifndef BOOST_INT128_BUILD_MODULE
#      include <stdfloat>
#    endif
#    define BOOST_INT128_HAS_STDFLOAT
#  endif
#endif

#endif // BOOST_INT128_DETAIL_CONFIG_HPP
// ===== END boost/int128/detail/config.hpp =====

namespace boost {
namespace int128 {

BOOST_INT128_EXPORT struct uint128;
BOOST_INT128_EXPORT struct int128;

} // namespace int128
} // namespace boost

#endif // BOOST_INT128_DETAIL_FWD_HPP
// ===== END boost/int128/detail/fwd.hpp =====
// ===== BEGIN boost/int128/detail/int128_imp.hpp =====
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_DETAIL_INT128_HPP
#define BOOST_INT128_DETAIL_INT128_HPP

// [amalgamate] skipped duplicate include of boost/int128/detail/fwd.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/config.hpp
// ===== BEGIN boost/int128/detail/traits.hpp =====
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_DETAIL_TRAITS_HPP
#define BOOST_INT128_DETAIL_TRAITS_HPP

// [amalgamate] skipped duplicate include of boost/int128/detail/config.hpp

#ifndef BOOST_INT128_BUILD_MODULE

#include <type_traits>
#include <cstdint>

#endif

namespace boost {
namespace int128 {
namespace detail {

template <typename T>
struct signed_integer
{
    static constexpr bool value = (std::is_signed<T>::value && std::is_integral<T>::value)
    #ifdef BOOST_INT128_HAS_INT128
    || std::is_same<T, builtin_i128>::value;
    #else
    ;
    #endif
};

template <typename T>
BOOST_INT128_INLINE_CONSTEXPR bool is_signed_integer_v = signed_integer<T>::value;

template <typename T>
struct unsigned_integer
{
    static constexpr bool value = (std::is_unsigned<T>::value && std::is_integral<T>::value)
    #ifdef BOOST_INT128_HAS_INT128
    || std::is_same<T, builtin_u128>::value;
    #else
    ;
    #endif
};

template <typename T>
BOOST_INT128_INLINE_CONSTEXPR bool is_unsigned_integer_v = unsigned_integer<T>::value;

template <typename T>
BOOST_INT128_INLINE_CONSTEXPR bool is_any_integer_v = signed_integer<T>::value || unsigned_integer<T>::value;

template <typename T>
struct floating_point
{
    static constexpr bool value = std::is_same<T, float>::value || std::is_same<T, double>::value
    #ifndef BOOST_INT128_HAS_GPU_SUPPORT
    || std::is_same<T, long double>::value
    #if defined(BOOST_INT128_HAS_STDFLOAT) && defined(__STDCPP_FLOAT16_T__)
    || std::is_same<T, std::float16_t>::value
    #endif
    #if defined(BOOST_INT128_HAS_STDFLOAT) && defined(__STDCPP_FLOAT32_T__)
    || std::is_same<T, std::float32_t>::value
    #endif
    #if defined(BOOST_INT128_HAS_STDFLOAT) && defined(__STDCPP_FLOAT64_T__)
    || std::is_same<T, std::float64_t>::value
    #endif
    #if defined(BOOST_INT128_HAS_STDFLOAT) && defined(__STDCPP_FLOAT128_T__)
    || std::is_same<T, std::float128_t>::value
    #endif
    #if defined(BOOST_INT128_HAS_STDFLOAT) && defined(__STDCPP_BFLOAT16_T__)
    || std::is_same<T, std::bfloat16_t>::value
    #endif
    ;
    #else
    ;
    #endif
};

template <typename T>
BOOST_INT128_INLINE_CONSTEXPR bool is_floating_point_v = floating_point<T>::value;

// True only for a C++23 <stdfloat> types
template <typename T>
BOOST_INT128_INLINE_CONSTEXPR bool is_extended_floating_point_v = floating_point<T>::value
    && !std::is_same<T, float>::value && !std::is_same<T, double>::value && !std::is_same<T, long double>::value;

// The type integral promotion gives an operand of type T, which is the result type of a
// shift with T on the left. The rule depends on the rank of T and not only on its size, so
// long and char32_t differ where both are the width of an int; asking the compiler is exact
template <typename T>
struct promoted
{
    using type = decltype(+T{});
};

// Unary plus on a bool draws a warning from MSVC, and the answer is always int
template <>
struct promoted<bool>
{
    using type = int;
};

template <typename T>
using promoted_t = typename promoted<T>::type;

// Decides if we can use a u32 or u64 implementation for some operations

#ifdef BOOST_INT128_HAS_INT128

template <typename T>
using evaluation_type_t = std::conditional_t<sizeof(T) <= sizeof(std::uint32_t), std::uint32_t,
                            std::conditional_t<sizeof(T) <= sizeof(std::uint64_t), std::uint64_t, builtin_u128>>;

#else

template <typename T>
using evaluation_type_t = std::conditional_t<sizeof(T) <= sizeof(std::uint32_t), std::uint32_t, std::uint64_t>;

#endif

} // namespace detail
} // namespace int128
} // namespace boost

#define BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT typename SignedInteger, std::enable_if_t<detail::is_signed_integer_v<SignedInteger>, bool> = true
#define BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT typename UnsignedInteger, std::enable_if_t<detail::is_unsigned_integer_v<UnsignedInteger>, bool> = true
#define BOOST_INT128_DEFAULTED_INTEGER_CONCEPT typename Integer, std::enable_if_t<detail::is_any_integer_v<Integer>, bool> = true
#define BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT typename Float, std::enable_if_t<detail::is_floating_point_v<Float>, bool> = true

#define BOOST_INT128_SIGNED_INTEGER_CONCEPT typename SignedInteger, std::enable_if_t<detail::is_signed_integer_v<SignedInteger>, bool>
#define BOOST_INT128_UNSIGNED_INTEGER_CONCEPT typename UnsignedInteger, std::enable_if_t<detail::is_unsigned_integer_v<UnsignedInteger>, bool>
#define BOOST_INT128_INTEGER_CONCEPT typename Integer, std::enable_if_t<detail::is_any_integer_v<Integer>, bool>
#define BOOST_INT128_FLOATING_POINT_CONCEPT typename Float, std::enable_if_t<detail::is_floating_point_v<Float>, bool>

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

#define BOOST_INT128_DEFAULTED_SIGNED_128BIT_INTEGER_CONCEPT typename SignedInteger, std::enable_if_t<std::is_same<SignedInteger, detail::builtin_i128>::value, bool> = true
#define BOOST_INT128_DEFAULTED_UNSIGNED_128BIT_INTEGER_CONCEPT typename UnsignedInteger, std::enable_if_t<std::is_same<UnsignedInteger, detail::builtin_u128>::value, bool> = true
#define BOOST_INT128_DEFAULTED_128BIT_INTEGER_CONCEPT typename Integer, std::enable_if_t<std::is_same<Integer, detail::builtin_u128>::value || std::is_same<Integer, detail::builtin_i128>::value, bool> = true

#define BOOST_INT128_SIGNED_128BIT_INTEGER_CONCEPT typename SignedInteger, std::enable_if_t<std::is_same<SignedInteger, detail::builtin_i128>::value, bool>
#define BOOST_INT128_UNSIGNED_128BIT_INTEGER_CONCEPT typename UnsignedInteger, std::enable_if_t<std::is_same<UnsignedInteger, detail::builtin_u128>::value, bool>
#define BOOST_INT128_128BIT_INTEGER_CONCEPT typename Integer, std::enable_if_t<std::is_same<Integer, detail::builtin_u128>::value || std::is_same<Integer, detail::builtin_i128>::value, bool>

#endif

#endif // BOOST_INT128_DETAIL_TRAITS_HPP
// ===== END boost/int128/detail/traits.hpp =====
// ===== BEGIN boost/int128/detail/constants.hpp =====
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_DETAIL_CONSTANTS_HPP
#define BOOST_INT128_DETAIL_CONSTANTS_HPP

#ifndef BOOST_INT128_BUILD_MODULE

#include <cstdint>
#include <limits>

#endif

namespace boost {
namespace int128 {
namespace detail {

BOOST_INT128_INLINE_CONSTEXPR std::uint64_t low_word_mask {(std::numeric_limits<std::uint64_t>::max)()};

template <typename T>
BOOST_INT128_INLINE_CONSTEXPR T offset_value_v = static_cast<T>(18446744073709551616.0); // UINT64_MAX as double

} // namespace detail
} // namespace int128
} // namespace boost

#endif // BOOST_INT128_DETAIL_CONSTANTS_HPP
// ===== END boost/int128/detail/constants.hpp =====
// ===== BEGIN boost/int128/detail/clz.hpp =====
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_DETAIL_CLZ_HPP
#define BOOST_INT128_DETAIL_CLZ_HPP

// [amalgamate] skipped duplicate include of boost/int128/detail/config.hpp

#ifndef BOOST_INT128_BUILD_MODULE

#include <limits>
#include <cstdint>

#endif

namespace boost {
namespace int128 {
namespace detail {

// The whole impl namespace is exported when building the module for testing so
// the low-level bit helpers can be exercised directly; it is an ordinary
// namespace in every other build.
BOOST_int128EST_EXPORT namespace impl {

#if !(defined(__CUDACC__) && defined(BOOST_INT128_ENABLE_CUDA))

// See: http://graphics.stanford.edu/~seander/bithacks.html#IntegerLogDeBruijn
BOOST_INT128_INLINE_CONSTEXPR int index64[64] = {
    0, 47,  1, 56, 48, 27,  2, 60,
    57, 49, 41, 37, 28, 16,  3, 61,
    54, 58, 35, 52, 50, 42, 21, 44,
    38, 32, 29, 23, 17, 11,  4, 62,
    46, 55, 26, 59, 40, 36, 15, 53,
    34, 51, 20, 43, 31, 22, 10, 45,
    25, 39, 14, 33, 19, 30,  9, 24,
    13, 18,  8, 12,  7,  6,  5, 63
};

#endif

BOOST_INT128_HOST_DEVICE constexpr int bit_scan_reverse(std::uint64_t bb) noexcept
{
    #if defined(__CUDACC__) && defined(BOOST_INT128_ENABLE_CUDA)

    constexpr int index64[64] = {
        0, 47,  1, 56, 48, 27,  2, 60,
        57, 49, 41, 37, 28, 16,  3, 61,
        54, 58, 35, 52, 50, 42, 21, 44,
        38, 32, 29, 23, 17, 11,  4, 62,
        46, 55, 26, 59, 40, 36, 15, 53,
        34, 51, 20, 43, 31, 22, 10, 45,
        25, 39, 14, 33, 19, 30,  9, 24,
        13, 18,  8, 12,  7,  6,  5, 63
    };

    #endif

    constexpr auto debruijn64 {UINT64_C(0x03f79d71b4cb0a89)};

    BOOST_INT128_ASSUME(bb != 0); // LCOV_EXCL_LINE

    bb |= bb >> 1;
    bb |= bb >> 2;
    bb |= bb >> 4;
    bb |= bb >> 8;
    bb |= bb >> 16;
    bb |= bb >> 32;

    return index64[(bb * debruijn64) >> 58];
}

#if !(defined(__CUDACC__) && defined(BOOST_INT128_ENABLE_CUDA))

BOOST_INT128_INLINE_CONSTEXPR int countl_mod37[37] = {
    32, 31, 6, 30, 9, 5, 0, 29,
    16, 8, 2, 4, 21, 0, 19, 28,
    25, 15, 0, 7, 10, 1, 17, 3,
    22, 20, 26, 0, 11, 18, 23,
    27, 12, 24, 13, 14, 0
};

#endif

BOOST_INT128_HOST_DEVICE constexpr int backup_countl_impl(std::uint32_t x) noexcept
{
    #if defined(__CUDACC__) && defined(BOOST_INT128_ENABLE_CUDA)

    constexpr int countl_mod37[37] = {
        32, 31, 6, 30, 9, 5, 0, 29,
        16, 8, 2, 4, 21, 0, 19, 28,
        25, 15, 0, 7, 10, 1, 17, 3,
        22, 20, 26, 0, 11, 18, 23,
        27, 12, 24, 13, 14, 0
    };

    #endif

    x |= x >> 1;
    x |= x >> 2;
    x |= x >> 4;
    x |= x >> 8;
    x |= x >> 16;

    return countl_mod37[x % 37];
}

#if BOOST_INT128_HAS_BUILTIN(__builtin_clz) && !(defined(__CUDACC__) && defined(BOOST_INT128_ENABLE_CUDA))

constexpr int countl_impl(unsigned int x) noexcept
{
    return x ? __builtin_clz(x) : std::numeric_limits<unsigned int>::digits;
}

constexpr int countl_impl(unsigned long x) noexcept
{
    return x ? __builtin_clzl(x) : std::numeric_limits<unsigned long>::digits;
}

constexpr int countl_impl(unsigned long long x) noexcept
{
    return x ? __builtin_clzll(x) : std::numeric_limits<unsigned long long>::digits;
}

#elif (defined(_M_AMD64) || defined(_M_ARM64)) && !defined(__GNUC__) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION) && !(defined(__CUDACC__) && defined(BOOST_INT128_ENABLE_CUDA))

constexpr int countl_impl(std::uint32_t x) noexcept
{
    if (BOOST_INT128_IS_CONSTANT_EVALUATED(x))
    {
        return backup_countl_impl(x); // LCOV_EXCL_LINE
    }
    else
    {
        unsigned long r {};

        if (_BitScanReverse(&r, x))
        {
            return 31 - static_cast<int>(r);
        }
        else
        {
            return 32;
        }
    }
}

constexpr int countl_impl(std::uint64_t x) noexcept
{
    if (BOOST_INT128_IS_CONSTANT_EVALUATED(x))
    {
        return x ? bit_scan_reverse(static_cast<std::uint64_t>(x)) ^ 63 : std::numeric_limits<std::uint64_t>::digits; // LCOV_EXCL_LINE
    }
    else
    {
        unsigned long r {};

        if (_BitScanReverse64(&r, x))
        {
            return 63 - static_cast<int>(r);
        }
        else
        {
            return 64;
        }
    }
}

#elif defined(_M_IX86) && !defined(__GNUC__) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION)

constexpr int countl_impl(std::uint32_t x) noexcept
{
    if (BOOST_INT128_IS_CONSTANT_EVALUATED(x))
    {
        return backup_countl_impl(x); // LCOV_EXCL_LINE
    }
    else
    {
        unsigned long r {};

        if (_BitScanReverse(&r, x))
        {
            return 31 - static_cast<int>(r);
        }
        else
        {
            return 32;
        }
    }
}

BOOST_INT128_HOST_DEVICE constexpr int countl_impl(std::uint64_t x) noexcept
{
    return x ? bit_scan_reverse(static_cast<std::uint64_t>(x)) ^ 63 : std::numeric_limits<std::uint64_t>::digits;
}

#else

template <typename T>
BOOST_INT128_HOST_DEVICE constexpr int countl_impl(T x) noexcept
{
    return x ? bit_scan_reverse(static_cast<std::uint64_t>(x)) ^ 63 : std::numeric_limits<T>::digits;
}

BOOST_INT128_HOST_DEVICE constexpr int countl_impl(std::uint32_t x) noexcept
{
    return backup_countl_impl(x);
}


#endif

} // namespace impl

template <typename T>
BOOST_INT128_HOST_DEVICE constexpr int countl_zero(T x) noexcept
{
    static_assert(std::numeric_limits<T>::is_integer && !std::numeric_limits<T>::is_signed,
                  "Can only count with unsigned integers");

    return impl::countl_impl(x);
}

} // namespace detail
} // namespace int128
} // namespace boost

#endif // BOOST_INT128_DETAIL_CLZ_HPP
// ===== END boost/int128/detail/clz.hpp =====
// ===== BEGIN boost/int128/detail/common_add.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_DETAIL_COMMON_ADD_HPP
#define BOOST_INT128_DETAIL_COMMON_ADD_HPP

// [amalgamate] skipped duplicate include of boost/int128/detail/config.hpp

#ifndef BOOST_INT128_BUILD_MODULE

#include <cstdint>

#endif

// The builtin 128-bit types and the overflow builtins keep loops over the two word types scalar
// on x86-64, because GCC and Clang only vectorize a carry that is spelled as a plain comparison.
// GCC before 14 does not turn that comparison back into adc/sbb inside loops, so it keeps the
// old paths. On ARM64 NEON holds only one 128-bit value per register and vectorizing loses
#if defined(__x86_64__) && !defined(_WIN32) && (defined(__clang__) || (defined(__GNUC__) && __GNUC__ >= 14))
#  define BOOST_INT128_HAS_VECTORIZABLE_ADD
#endif

namespace boost {
namespace int128 {
namespace detail {

// Carry out of the low word of a two word addition, where sum = a + b.
// GCC only emits adc for the comparison against the sum, while Clang scalarizes that same
// comparison when it vectorizes with AVX2 but handles the comparison of the inputs well
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr std::uint64_t add_carry_word(const std::uint64_t a, const std::uint64_t b, const std::uint64_t sum) noexcept
{
    #ifdef __clang__

    static_cast<void>(sum);
    return static_cast<std::uint64_t>(~a < b);

    #else

    static_cast<void>(b);
    return static_cast<std::uint64_t>(sum < a);

    #endif
}

// High word of the two's complement negation of (high, low); the low word is always 0 - low.
// Both spellings are branch free, and each is the faster one for its compiler and target
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr std::uint64_t negate_high_word(const std::uint64_t high, const std::uint64_t low) noexcept
{
    #if defined(__aarch64__) && defined(__clang__)

    return UINT64_C(0) - high - static_cast<std::uint64_t>(low != UINT64_C(0));

    #else

    return ~high + static_cast<std::uint64_t>(low == UINT64_C(0));

    #endif
}

} // namespace detail
} // namespace int128
} // namespace boost

#endif // BOOST_INT128_DETAIL_COMMON_ADD_HPP
// ===== END boost/int128/detail/common_add.hpp =====
// ===== BEGIN boost/int128/detail/common_shift.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_DETAIL_COMMON_SHIFT_HPP
#define BOOST_INT128_DETAIL_COMMON_SHIFT_HPP

// [amalgamate] skipped duplicate include of boost/int128/detail/config.hpp

#ifndef BOOST_INT128_BUILD_MODULE

#include <cstdint>

#endif

// The native 128-bit shifts and the MSVC intrinsics keep loops over these types scalar
// on x86-64. Emulating SHLD/SHRD with only 0..63 bit counts lets the compiler vectorize.
// ARM64 keeps the previous paths: a NEON register holds only one 128-bit value.
#if defined(__x86_64__) && !defined(_WIN32) && (defined(__clang__) || defined(__GNUC__))
#  define BOOST_INT128_HAS_VECTORIZABLE_SHIFT
#endif

namespace boost {
namespace int128 {
namespace detail {

// Two-word result of a 128-bit shift spelled for the vectorizer
struct shift_words
{
    std::uint64_t high;
    std::uint64_t low;
};

// All-ones mask when bit 6 of the count is set, else zero. Selects the high half
// of a 128-bit shift without a branch so AVX2 loops can blend instead of diverge.
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr std::uint64_t shift_half_mask(const std::uint64_t bits) noexcept
{
    return UINT64_C(0) - static_cast<std::uint64_t>((bits & 64U) != 0U);
}

// Left shift of (high, low) by bits in 0..127. Counts of 128 or more are undefined
// for the operators, as with the builtins. Emulates SHLD so every shift count stays in 0..63.
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr shift_words u128_shl_words(
    const std::uint64_t high, const std::uint64_t low, std::uint64_t bits) noexcept
{
    const auto amount {bits & 63U};
    const auto shifted_high {(high << amount) | ((low >> 1) >> (63U - amount))};
    const auto shifted_low {low << amount};
    const auto mask {shift_half_mask(bits)};

    return shift_words{(shifted_high & ~mask) | (shifted_low & mask), shifted_low & ~mask};
}

// Logical right shift of (high, low) by bits in 0..127. Emulates SHRD.
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr shift_words u128_shr_words(
    const std::uint64_t high, const std::uint64_t low, std::uint64_t bits) noexcept
{
    const auto amount {bits & 63U};
    const auto shifted_high {high >> amount};
    const auto shifted_low {(low >> amount) | ((high << 1) << (63U - amount))};
    const auto mask {shift_half_mask(bits)};

    return shift_words{shifted_high & ~mask, (shifted_low & ~mask) | (shifted_high & mask)};
}

// Arithmetic right shift of (high, low) by bits in 0..127. Emulates SHRD with sign fill.
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr shift_words i128_shr_words(
    const std::uint64_t high, const std::uint64_t low, std::uint64_t bits) noexcept
{
    const auto amount {bits & 63U};
    const auto signed_high {static_cast<std::int64_t>(high)};
    const auto shifted_high {static_cast<std::uint64_t>(signed_high >> amount)};
    const auto shifted_low {(low >> amount) | ((high << 1) << (63U - amount))};
    const auto sign_fill {static_cast<std::uint64_t>(signed_high >> 63)};
    const auto mask {shift_half_mask(bits)};

    return shift_words{(shifted_high & ~mask) | (sign_fill & mask),
                       (shifted_low & ~mask) | (shifted_high & mask)};
}

} // namespace detail
} // namespace int128
} // namespace boost

#endif // BOOST_INT128_DETAIL_COMMON_SHIFT_HPP
// ===== END boost/int128/detail/common_shift.hpp =====
// ===== BEGIN boost/int128/detail/common_mul.hpp =====
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_DETAIL_COMMON_MUL_HPP
#define BOOST_INT128_DETAIL_COMMON_MUL_HPP

// [amalgamate] skipped duplicate include of boost/int128/detail/config.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/fwd.hpp

#ifndef BOOST_INT128_BUILD_MODULE

#include <cstdint>

#endif

namespace boost {
namespace int128 {
namespace detail {

template <typename>
struct ctor_high_word
{
    using type = std::uint64_t;
};

template <>
struct ctor_high_word<int128>
{
    using type = std::int64_t;
};

template <typename T>
using ctor_high_word_t = typename ctor_high_word<T>::type;

// High 64 bits of the 64x64 -> 128 product, computed with four 32-bit partial products
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr std::uint64_t umulh_generic(const std::uint64_t a, const std::uint64_t b) noexcept
{
    const std::uint64_t a_lo {a & UINT32_MAX};
    const std::uint64_t a_hi {a >> 32U};
    const std::uint64_t b_lo {b & UINT32_MAX};
    const std::uint64_t b_hi {b >> 32U};

    const std::uint64_t lo_lo {a_lo * b_lo};
    const std::uint64_t hi_lo {a_hi * b_lo};
    const std::uint64_t lo_hi {a_lo * b_hi};
    const std::uint64_t hi_hi {a_hi * b_hi};

    const std::uint64_t cross {(lo_lo >> 32U) + (hi_lo & UINT32_MAX) + (lo_hi & UINT32_MAX)};

    return hi_hi + (hi_lo >> 32U) + (lo_hi >> 32U) + (cross >> 32U);
}

// Full 64x64 -> 128 product
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr std::uint64_t umul(const std::uint64_t a, const std::uint64_t b, std::uint64_t& hi) noexcept
{
    #ifndef BOOST_INT128_NO_CONSTEVAL_DETECTION

    if (!BOOST_INT128_IS_CONSTANT_EVALUATED(a))
    {
        #if defined(BOOST_INT128_HAS_INT128)

        const detail::builtin_u128 product {static_cast<detail::builtin_u128>(a) * static_cast<detail::builtin_u128>(b)};
        hi = static_cast<std::uint64_t>(product >> 64U);
        return static_cast<std::uint64_t>(product);

        #elif defined(_M_AMD64) && !defined(__GNUC__) && !defined(__CUDA_ARCH__) && !defined(__SYCL_DEVICE_ONLY__)

        return _umul128(a, b, &hi);

        #elif defined(_M_ARM64) && !defined(__GNUC__) && !defined(__CUDA_ARCH__) && !defined(__SYCL_DEVICE_ONLY__)

        hi = __umulh(a, b);
        return a * b;

        #endif
    }

    #endif

    hi = umulh_generic(a, b);
    return a * b;
}

// Low 128 bits of a 128x128 product
template <typename ReturnType, typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr ReturnType low_word_mul(const T& lhs, const T& rhs) noexcept
{
    std::uint64_t result_high {};
    const std::uint64_t result_low {umul(lhs.low, rhs.low, result_high)};

    result_high += lhs.low * static_cast<std::uint64_t>(rhs.high);
    result_high += static_cast<std::uint64_t>(lhs.high) * rhs.low;

    return ReturnType{static_cast<ctor_high_word_t<ReturnType>>(result_high), result_low};
}

// Low 128 bits of a 128x64 product
template <typename ReturnType, typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr ReturnType low_word_mul(const T& lhs, const std::uint64_t rhs) noexcept
{
    std::uint64_t result_high {};
    const std::uint64_t result_low {umul(lhs.low, rhs, result_high)};

    result_high += static_cast<std::uint64_t>(lhs.high) * rhs;

    return ReturnType{static_cast<ctor_high_word_t<ReturnType>>(result_high), result_low};
}

// Low 128 bits of a 128x32 product
template <typename ReturnType, typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr ReturnType low_word_mul(const T& lhs, const std::uint32_t rhs) noexcept
{
    return low_word_mul<ReturnType>(lhs, static_cast<std::uint64_t>(rhs));
}

} // namespace detail
} // namespace int128
} // namespace boost

#endif // BOOST_INT128_DETAIL_COMMON_MUL_HPP
// ===== END boost/int128/detail/common_mul.hpp =====
// ===== BEGIN boost/int128/detail/common_div.hpp =====
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_DETAIL_COMMON_DIV_HPP
#define BOOST_INT128_DETAIL_COMMON_DIV_HPP

// [amalgamate] skipped duplicate include of boost/int128/detail/config.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/clz.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/common_mul.hpp

#ifndef BOOST_INT128_BUILD_MODULE

#include <cstdint>
#include <cstring>

#endif

namespace boost {
namespace int128 {
namespace detail {

#if defined(__clang__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wassume"
#endif

template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr void half_word_div(const T& lhs, const std::uint32_t rhs, T& quotient, T& remainder) noexcept
{
    using high_word_type = decltype(T{}.high);

    BOOST_INT128_ASSUME(rhs != 0); // LCOV_EXCL_LINE

    // Use Barrett reduction-inspired approach
    const std::uint64_t divisor {rhs};

    const auto q_high {static_cast<std::uint64_t>(lhs.high) / divisor};
    auto r {static_cast<std::uint64_t>(lhs.high) % divisor};

    const auto low_high {static_cast<std::uint32_t>(lhs.low >> 32U)};
    const auto low_low {static_cast<std::uint32_t>(lhs.low)};

    r = (r << 32U) | low_high;
    const auto q_mid {r / divisor};
    r %= divisor;

    r = (r << 32U) | low_low;
    const auto q_low {r / divisor};
    r %= divisor;

    quotient.high = static_cast<high_word_type>(q_high);
    quotient.low = (q_mid << 32U) | q_low;
    remainder.low = r;
}

template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr void half_word_div(const T& lhs, const std::uint32_t rhs, T& quotient) noexcept
{
    using high_word_type = decltype(T{}.high);

    BOOST_INT128_ASSUME(rhs != 0); // LCOV_EXCL_LINE

    quotient.high = static_cast<high_word_type>(static_cast<std::uint64_t>(lhs.high) / rhs);
    auto remainder {((static_cast<std::uint64_t>(lhs.high) % rhs) << 32) | (lhs.low >> 32)};
    quotient.low = (remainder / rhs) << 32;
    remainder = ((remainder % rhs) << 32) | (lhs.low & UINT32_MAX);
    quotient.low |= (remainder / rhs) & UINT32_MAX;
}

// Portable 128-bit by 64-bit unsigned division producing a 64-bit quotient and remainder.
// This is the classic Hacker's Delight divlu (two 32-bit "digit" steps over 64-bit words).
// Precondition: u1 < d so the quotient is guaranteed to fit in 64 bits. It is constexpr-safe
// and serves as the fallback for udiv_2by1 on every target without a hardware 128/64 divide.
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr std::uint64_t divlu(std::uint64_t u1, std::uint64_t u0, std::uint64_t d, std::uint64_t& r) noexcept
{
    constexpr std::uint64_t b {UINT64_C(1) << 32U}; // Number base (2^32)

    BOOST_INT128_ASSUME(u1 < d); // LCOV_EXCL_LINE

    // D.1: normalize so that the divisor's most significant bit is set
    const auto s {countl_zero(d)};
    d <<= s;

    const auto vn1 {d >> 32U};
    const auto vn0 {d & UINT32_MAX};

    // Shift the dividend left by s. The (64 - s) shift is undefined when s == 0, so guard it.
    const auto un32 {s == 0 ? u1 : ((u1 << s) | (u0 >> (64 - s)))};
    const auto un10 {u0 << s};

    const auto un1 {un10 >> 32U};
    const auto un0 {un10 & UINT32_MAX};

    // First quotient digit
    auto q1 {un32 / vn1};
    auto rhat {un32 - (q1 * vn1)};

    while (q1 >= b || (q1 * vn0) > ((b * rhat) + un1))
    {
        --q1;
        rhat += vn1;
        if (rhat >= b)
        {
            break;
        }
    }

    const auto un21 {(un32 * b) + un1 - (q1 * d)};

    // Second quotient digit
    auto q0 {un21 / vn1};
    rhat = un21 - (q0 * vn1);

    while (q0 >= b || (q0 * vn0) > ((b * rhat) + un0))
    {
        --q0;
        rhat += vn1;
        if (rhat >= b)
        {
            break;
        }
    }

    // The remainder is shifted back down by the normalization amount
    r = ((un21 * b) + un0 - (q0 * d)) >> s;
    return (q1 * b) + q0;
}

#if defined(BOOST_INT128_HAS_X86_64_DIVQ)

// Inline asm cannot appear in a constexpr function body before C++20, so the x86-64 DIV
// instruction is wrapped in a non-constexpr helper that udiv_2by1 only calls at runtime.
BOOST_INT128_FORCE_INLINE std::uint64_t udiv_2by1_divq(const std::uint64_t u1, const std::uint64_t u0, const std::uint64_t d, std::uint64_t& r) noexcept
{
    std::uint64_t q {};
    __asm__("divq %[d]" : "=a"(q), "=d"(r) : [d] "r"(d), "a"(u0), "d"(u1) : "cc");
    return q;
}

#endif // BOOST_INT128_HAS_X86_64_DIVQ

// Divides the 128-bit value (u1:u0) by d, returning a 64-bit quotient and the true remainder.
// Precondition: u1 < d. Mirrors common_mul.hpp::umul: a hardware instruction at runtime where
// one exists, and the portable divlu in constexpr evaluation and everywhere else.
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr std::uint64_t udiv_2by1(const std::uint64_t u1, const std::uint64_t u0, const std::uint64_t d, std::uint64_t& r) noexcept
{
    BOOST_INT128_ASSUME(u1 < d); // LCOV_EXCL_LINE

    #if (defined(BOOST_INT128_HAS_X86_64_DIVQ) || (defined(_M_AMD64) && !defined(__GNUC__) && !defined(__clang__) && _MSC_VER >= 1920)) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION)

    if (!BOOST_INT128_IS_CONSTANT_EVALUATED(u1))
    {
        #if defined(BOOST_INT128_HAS_X86_64_DIVQ)

        return udiv_2by1_divq(u1, u0, d, r);

        #else

        return _udiv128(u1, u0, d, &r);

        #endif
    }

    #endif

    return divlu(u1, u0, d, r);
}

#if defined(_MSC_VER)
#  pragma warning(push)
#  pragma warning(disable : 4127) // Pre c++17 the if constexpr remainder part will hit this
#endif

// Divides the 128-bit value (uh:ul) by the 128-bit divisor (vh:vl) where vh != 0. Because the
// divisor is >= 2^64 the quotient is guaranteed to fit in a single 64-bit word, which is
// returned. When need_remainder is true the 128-bit remainder is written to (rem_hi:rem_lo).
//
// This is one normalized quotient digit (Knuth Algorithm D specialized to a 2-word divisor).
// The top-limb estimate qhat (reusing udiv_2by1, a hardware divq on x86-64) is bounded by
// Knuth Theorem B to q <= qhat <= q + 2; the D3 refinement against d0 tightens it to q <= qhat
// <= q + 1, and the conditional add-back then corrects the remaining off-by-one.
template <bool need_remainder>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr std::uint64_t div3by2(const std::uint64_t uh, const std::uint64_t ul,
    const std::uint64_t vh, const std::uint64_t vl, std::uint64_t& rem_hi, std::uint64_t& rem_lo) noexcept
{
    BOOST_INT128_ASSUME(vh != 0); // LCOV_EXCL_LINE

    // D.1: normalize so the divisor's most significant bit is set
    const auto s {countl_zero(vh)};
    const auto cs {64 - s};

    std::uint64_t d1 {};
    std::uint64_t d0 {};
    std::uint64_t u2 {};
    std::uint64_t u1 {};
    std::uint64_t u0 {};

    if (s == 0)
    {
        d1 = vh;
        d0 = vl;
        u2 = 0;
        u1 = uh;
        u0 = ul;
    }
    else
    {
        d1 = (vh << s) | (vl >> cs);
        d0 = vl << s;
        u2 = uh >> cs;
        u1 = (uh << s) | (ul >> cs);
        u0 = ul << s;
    }

    BOOST_INT128_ASSUME(u2 <= d1); // LCOV_EXCL_LINE

    // D.3: estimate the single quotient digit qhat = floor((u2:u1) / d1), clamped to 2^64 - 1.
    // rhat is the remainder of that estimate.
    std::uint64_t qhat {};
    std::uint64_t rhat {};
    bool rhat_overflow {false};
    if (u2 < d1)
    {
        qhat = udiv_2by1(u2, u1, d1, rhat);
    }
    else
    {
        // u2 == d1: floor((u2:u1)/d1) clamps to 2^64 - 1, leaving rhat == u1 + d1 (may carry).
        qhat = UINT64_MAX;
        rhat = u1 + d1;
        rhat_overflow = rhat < u1;
    }

    std::uint64_t qd0_hi {};
    auto qd0_lo {umul(qhat, d0, qd0_hi)};

    // Refine qhat against d0 (Knuth D3). The top-limb estimate alone can exceed the true quotient
    // by up to 2; this brings it down to at most one too large, which the add-back below corrects.
    // At most two iterations run, and only while the running remainder rhat stays below 2^64.
    if (!rhat_overflow)
    {
        while (qd0_hi > rhat || (qd0_hi == rhat && qd0_lo > u0))
        {
            --qhat;
            rhat += d1;
            const auto rhat_carry {rhat < d1};
            qd0_lo = umul(qhat, d0, qd0_hi);
            if (rhat_carry)
            {
                break;
            }
        }
    }

    // D.4: multiply and subtract (u2:u1:u0) - qhat * (d1:d0). qd0 already holds qhat * d0.
    std::uint64_t qd1_hi {};
    const auto qd1_lo {umul(qhat, d1, qd1_hi)};

    const auto p0 {qd0_lo};
    const auto p1 {qd0_hi + qd1_lo};
    const auto p2 {qd1_hi + static_cast<std::uint64_t>(p1 < qd0_hi)};

    const auto r0 {u0 - p0};
    const auto borrow0 {static_cast<std::uint64_t>(u0 < p0)};
    const auto t1 {u1 - p1};
    auto r1 {t1 - borrow0};
    const auto borrow1 {static_cast<std::uint64_t>(u1 < p1) + static_cast<std::uint64_t>(t1 < borrow0)};

    // D.5/D.6: if the top limb borrowed, qhat was one too large. Correct it and add the divisor
    // back into the remainder. The probability of this branch is small.
    auto r0_final {r0};
    if (BOOST_INT128_UNLIKELY((u2 < p2) || ((u2 - p2) < borrow1)))
    {
        --qhat;                                                  // LCOV_EXCL_LINE
        const auto sum0 {r0 + d0};                               // LCOV_EXCL_LINE
        r0_final = sum0;                                         // LCOV_EXCL_LINE
        r1 = r1 + d1 + static_cast<std::uint64_t>(sum0 < r0);    // LCOV_EXCL_LINE
    }

    BOOST_INT128_IF_CONSTEXPR (need_remainder)
    {
        if (s == 0)
        {
            rem_hi = r1;
            rem_lo = r0_final;
        }
        else
        {
            rem_lo = (r0_final >> s) | (r1 << cs);
            rem_hi = r1 >> s;
        }
    }
    else
    {
        static_cast<void>(rem_hi);
        static_cast<void>(rem_lo);
    }

    return qhat;
}

#if defined(_MSC_VER)
#  pragma warning(pop)
#endif

namespace impl {

#if defined(_MSC_VER)
#  pragma warning(push)
#  pragma warning(disable : 4127) // Pre c++17 the if constexpr remainder part will hit this
#elif defined(__GNUC__) && __GNUC__ == 5
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Warray-bounds"
#endif

// See: The Art of Computer Programming Volume 2 (Semi-numerical algorithms) section 4.3.1
// Algorithm D: Division of Non-negative integers
//
// Divides the m word dividend u by the n word divisor v (m >= n >= 2, v[n - 1] != 0) on 32-bit words
// and writes the quotient to q. With need_remainder the remainder is left in u, otherwise u is scratch.
// The word counts are template parameters so the same routine serves 128-bit operands here and the
// 256-bit operands of Boost.Decimal.
template <bool need_remainder, std::size_t u_size, std::size_t v_size, std::size_t q_size>
BOOST_INT128_HOST_DEVICE constexpr void knuth_divide(std::uint32_t (&u)[u_size], const std::size_t m,
                            const std::uint32_t (&v)[v_size], const std::size_t n,
                            std::uint32_t (&q)[q_size]) noexcept
{
    static_assert(v_size >= 2, "Algorithm D needs at least two divisor words");
    static_assert(u_size >= v_size, "The dividend can not be narrower than the divisor");
    static_assert(q_size >= u_size, "The quotient buffer must be as wide as the dividend");

    // D.1: normalize so the top word of the divisor has its most significant bit set
    const auto s {countl_zero(v[n - 1])};
    const auto complement_s {32 - s};
    const bool needs_shift {s > 0};

    // Create normalized versions of u and v
    std::uint32_t un[u_size + 1] {};
    std::uint32_t vn[v_size] {};

    for (std::size_t i {n - 1}; i > 0; --i)
    {
        vn[i] = needs_shift ? ((v[i] << s) | (v[i - 1] >> complement_s)) : v[i];
    }
    vn[0] = needs_shift ? (v[0] << s) : v[0];

    un[m] = needs_shift ? (u[m - 1] >> complement_s) : 0;
    for (std::size_t i {m - 1}; i > 0; --i)
    {
        un[i] = needs_shift ? ((u[i] << s) | (u[i - 1] >> complement_s)) : u[i];
    }
    un[0] = needs_shift ? (u[0] << s) : u[0];

    // D.2
    for (std::size_t j {m - n}; j != static_cast<std::size_t>(-1); --j)
    {
        // D.3
        const auto dividend {(static_cast<std::uint64_t>(un[j+n]) << 32) | un[j+n-1]};
        const auto divisor {static_cast<std::uint64_t>(vn[n-1])};
        auto q_hat {dividend / divisor};
        auto r_hat {dividend % divisor};

        while (q_hat > UINT32_MAX ||
               (q_hat * vn[n-2]) > ((r_hat << 32) | un[j+n-2]))
        {
            --q_hat;
            r_hat += vn[n-1];
            if (r_hat > UINT32_MAX)
            {
                break;
            }
        }

        // D.4
        std::int64_t borrow {};
        for (std::size_t i {}; i < n; ++i)
        {
            const auto p {q_hat * vn[i]};
            const auto p_lo {static_cast<std::uint32_t>(p & UINT32_MAX)};
            const auto p_hi {static_cast<std::uint32_t>(p >> 32)};

            borrow += static_cast<std::int64_t>(un[j+i]) - static_cast<std::int64_t>(p_lo);
            un[j+i] = static_cast<std::uint32_t>(borrow & UINT32_MAX);
            borrow >>= 32;

            borrow -= p_hi;
        }
        borrow += un[j+n];
        un[j+n] = static_cast<std::uint32_t>(borrow & UINT32_MAX);

        // D.5
        q[j] = static_cast<std::uint32_t>(q_hat & UINT32_MAX);
        if (BOOST_INT128_UNLIKELY(borrow < 0))
        {
            // D.6
            // The probability of hitting this path is about 4.7e-10
            --q[j];                                                             // LCOV_EXCL_LINE
            std::uint64_t carry {};                                             // LCOV_EXCL_LINE
            for (std::size_t i = 0; i < n; ++i)                                 // LCOV_EXCL_LINE
            {                                                                   // LCOV_EXCL_LINE
                carry += static_cast<std::uint64_t>(un[j+i]) + vn[i];           // LCOV_EXCL_LINE
                un[j+i] = static_cast<std::uint32_t>(carry & UINT32_MAX);       // LCOV_EXCL_LINE
                carry >>= 32U;                                                  // LCOV_EXCL_LINE
            }                                                                   // LCOV_EXCL_LINE
            un[j+n] += static_cast<std::uint32_t>(carry & UINT32_MAX);          // LCOV_EXCL_LINE
        }
    }

    // D.8
    // If we are only calculating division we can completely skip this step
    BOOST_INT128_IF_CONSTEXPR (need_remainder)
    {
        if (s > 0)
        {
            for (std::size_t i {}; i < n-1; i++)
            {
                u[i] = (un[i] >> s) | (un[i+1] << (32 - s));
            }
            u[n-1] = un[n-1] >> s;
        }
        else
        {
            for (std::size_t i {}; i < n; i++)
            {
                u[i] = un[i];
            }
        }

        // Clear anything left in u
        for (std::size_t i {n}; i < m; i++)
        {
            u[i] = 0;
        }
    }
}

#if defined(_MSC_VER)
#  pragma warning(pop)
#elif defined(__GNUC__) && __GNUC__ == 5
#  pragma GCC diagnostic pop
#endif

template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr std::size_t to_words(const T& x, std::uint32_t (&words)[4]) noexcept
{
    #if !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION) && !BOOST_INT128_ENDIAN_BIG_BYTE
    if (!BOOST_INT128_IS_CONSTANT_EVALUATED(x))
    {
        std::memcpy(&words, &x, sizeof(T));
    }
    else
    #endif
    {
        words[0] = static_cast<std::uint32_t>(x.low & UINT32_MAX);                              // LCOV_EXCL_LINE
        words[1] = static_cast<std::uint32_t>(x.low >> 32);                                     // LCOV_EXCL_LINE
        words[2] = static_cast<std::uint32_t>(static_cast<std::uint64_t>(x.high) & UINT32_MAX); // LCOV_EXCL_LINE
        words[3] = static_cast<std::uint32_t>(static_cast<std::uint64_t>(x.high) >> 32);        // LCOV_EXCL_LINE
    }

    BOOST_INT128_ASSERT_MSG(x != static_cast<T>(0), "Division by 0");

    std::size_t word_count {4};
    while (words[word_count - 1U] == 0U)
    {
        word_count--;
    }

    return word_count;
}

BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr std::size_t to_words(const std::uint64_t x, std::uint32_t (&words)[2]) noexcept
{
    #if !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION) && !BOOST_INT128_ENDIAN_BIG_BYTE
    if (!BOOST_INT128_IS_CONSTANT_EVALUATED(x))
    {
        std::memcpy(&words, &x, sizeof(std::uint64_t));
    }
    else
    #endif
    {
        words[0] = static_cast<std::uint32_t>(x & UINT32_MAX);  // LCOV_EXCL_LINE
        words[1] = static_cast<std::uint32_t>(x >> 32);         // LCOV_EXCL_LINE
    }

    return x > UINT32_MAX ? 2 : 1;
}

BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr std::size_t to_words(const std::uint32_t x, std::uint32_t (&words)[1]) noexcept
{
    words[0] = x;

    return 1;
}

template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr T from_words(const std::uint32_t (&words)[4]) noexcept
{
    const auto low {static_cast<std::uint64_t>(words[0]) | (static_cast<std::uint64_t>(words[1]) << 32)};
    const auto high {static_cast<std::uint64_t>(words[2]) | (static_cast<std::uint64_t>(words[3]) << 32)};

    return {static_cast<ctor_high_word_t<T>>(high), low};
}

} // namespace impl

// We only need to take the time to process the remainder in the modulo case
// In the division case it is a waste of cycles
//
// 128/64 -> 128-bit quotient (and optional 64-bit remainder) by two-step long division.
// The leading 64/64 yields the high quotient word and a remainder r < rhs, which satisfies
// the udiv_2by1 precondition for the low quotient word. This covers every rhs (including
// rhs <= UINT32_MAX) through the single hardware-or-portable udiv_2by1 primitive.

template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr void one_word_div(const T& lhs, const std::uint64_t rhs, T& quotient) noexcept
{
    using high_word_type = decltype(T{}.high);

    BOOST_INT128_ASSUME(rhs != 0); // LCOV_EXCL_LINE

    const auto u_high {static_cast<std::uint64_t>(lhs.high)};

    quotient.high = static_cast<high_word_type>(u_high / rhs);
    auto r {u_high % rhs};
    quotient.low = udiv_2by1(r, lhs.low, rhs, r);
}

template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr void one_word_div(const T& lhs, const std::uint64_t rhs, T& quotient, T& remainder) noexcept
{
    using high_word_type = decltype(T{}.high);

    BOOST_INT128_ASSUME(rhs != 0); // LCOV_EXCL_LINE

    const auto u_high {static_cast<std::uint64_t>(lhs.high)};

    quotient.high = static_cast<high_word_type>(u_high / rhs);
    auto r {u_high % rhs};
    quotient.low = udiv_2by1(r, lhs.low, rhs, r);

    remainder.high = static_cast<high_word_type>(0);
    remainder.low = r;
}

template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr void one_word_div(const T& lhs, const std::uint32_t rhs, T& quotient, T& remainder) noexcept
{
    one_word_div(lhs, static_cast<std::uint64_t>(rhs), quotient, remainder);
}

template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr void one_word_div(const T& lhs, const std::uint32_t rhs, T& quotient) noexcept
{
    one_word_div(lhs, static_cast<std::uint64_t>(rhs), quotient);
}

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4127) // Conditional expression is constant is true pre-C++17
#  pragma warning(disable : 4804) // Unsafe comparison with bool
#endif

template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr T knuth_div(const T& dividend, const T& divisor) noexcept
{
    BOOST_INT128_ASSUME(divisor != static_cast<T>(0));

    std::uint64_t rem_hi {};
    std::uint64_t rem_lo {};

    const auto q {div3by2<false>(static_cast<std::uint64_t>(dividend.high), dividend.low,
                                 static_cast<std::uint64_t>(divisor.high), divisor.low, rem_hi, rem_lo)};

    return T{static_cast<ctor_high_word_t<T>>(0), q};
}

template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr T knuth_div(const T& dividend, const T& divisor, T& remainder) noexcept
{
    BOOST_INT128_ASSUME(divisor != static_cast<T>(0));

    std::uint64_t rem_hi {};
    std::uint64_t rem_lo {};

    const auto q {div3by2<true>(static_cast<std::uint64_t>(dividend.high), dividend.low,
                                static_cast<std::uint64_t>(divisor.high), divisor.low, rem_hi, rem_lo)};

    remainder = T{static_cast<ctor_high_word_t<T>>(rem_hi), rem_lo};

    return T{static_cast<ctor_high_word_t<T>>(0), q};
}

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

#if defined(__clang__)
#  pragma clang diagnostic pop
#endif


} // namespace detail
} // namespace int128
} // namespace boost

#endif // BOOST_INT128_DETAIL_COMMON_DIV_HPP
// ===== END boost/int128/detail/common_div.hpp =====
// ===== BEGIN boost/int128/detail/size_cores.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

// Out-of-line byte loops selected by BOOST_INT128_OPTIMIZE_FOR_SIZE (see config.hpp).
// On targets that emulate 64-bit arithmetic, such as 8-bit AVR, inlining the word-based
// operators costs hundreds of bytes per use, mostly for moving 16-byte values through registers.
// Each routine here exists once and works in place on the bytes of its operands, so that a call
// site only passes addresses. They run only at run time; constant evaluation keeps the default code.

#ifndef BOOST_INT128_DETAIL_SIZE_CORES_HPP
#define BOOST_INT128_DETAIL_SIZE_CORES_HPP

// [amalgamate] skipped duplicate include of boost/int128/detail/config.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/traits.hpp

// The parameter type of the 128-bit by 128-bit operators: a reference when the compact routines are
// in use, so that the operands are not copied to the stack just to be passed by address
#ifdef BOOST_INT128_SIZE_CORES
#  define BOOST_INT128_SIZE_ARG(T) const T&
#else
#  define BOOST_INT128_SIZE_ARG(T) const T
#endif

// At run time with the compact routines in use, returns the expression from the enclosing function.
// probe is an operand, used to recognize constant evaluation. It expands to nothing otherwise, which
// leaves the default code untouched, so it is written without a trailing semicolon.
#ifdef BOOST_INT128_SIZE_CORES
#  define BOOST_INT128_SIZE_RETURN(probe, ...) if (!BOOST_INT128_IS_CONSTANT_EVALUATED(probe)) { return __VA_ARGS__; }
#else
#  define BOOST_INT128_SIZE_RETURN(probe, ...)
#endif

#ifdef BOOST_INT128_SIZE_CORES

#ifndef BOOST_INT128_BUILD_MODULE

#include <cstdint>
#include <cstring>
#include <type_traits>

#endif

namespace boost {
namespace int128 {
namespace detail {

// The object representation of a value, least significant byte first. Reading and writing it
// through unsigned char is well defined for these trivially copyable types.
template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE unsigned char* value_bytes(T& value) noexcept
{
    return reinterpret_cast<unsigned char*>(&value);
}

template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE const unsigned char* value_bytes(const T& value) noexcept
{
    return reinterpret_cast<const unsigned char*>(&value);
}

//=====================================
// Addition and subtraction
//=====================================

// r = a + b, or a - b when subtract is set. r may be a or b.
BOOST_INT128_HOST_DEVICE BOOST_INT128_NO_INLINE inline void add_sub_bytes(unsigned char* r, const unsigned char* a,
                                                                          const unsigned char* b, const bool subtract) noexcept
{
    // a - b is a + ~b + 1
    const auto flip {static_cast<unsigned char>(subtract ? 0xFFU : 0U)};
    unsigned carry {subtract ? 1U : 0U};
    for (std::uint8_t i {}; i < 16U; ++i)
    {
        const auto sum {static_cast<unsigned>(a[i]) + static_cast<unsigned char>(b[i] ^ flip) + carry};
        r[i] = static_cast<unsigned char>(sum);
        carry = sum >> 8U;
    }
}

template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_add(T lhs, const T& rhs) noexcept
{
    add_sub_bytes(value_bytes(lhs), value_bytes(lhs), value_bytes(rhs), false);
    return lhs;
}

template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_sub(T lhs, const T& rhs) noexcept
{
    add_sub_bytes(value_bytes(lhs), value_bytes(lhs), value_bytes(rhs), true);
    return lhs;
}

//=====================================
// Division and remainder
//=====================================

// Two's complement negation of the 16 bytes at b
BOOST_INT128_HOST_DEVICE BOOST_INT128_NO_INLINE inline void negate_bytes(unsigned char* b) noexcept
{
    unsigned carry {1U};
    for (std::uint8_t i {}; i < 16U; ++i)
    {
        const auto sum {static_cast<unsigned>(static_cast<unsigned char>(~b[i])) + carry};
        b[i] = static_cast<unsigned char>(sum);
        carry = sum >> 8U;
    }
}

// Restoring (shift-subtract) division, one quotient bit per step: q = a / b and r = a % b, b != 0.
// Either output may be null when it is not needed. With is_signed the quotient truncates toward zero
// and the remainder takes the sign of a. Negating the minimum value yields itself, which read
// unsigned is its magnitude, so INT128_MIN needs no special case.
BOOST_INT128_HOST_DEVICE BOOST_INT128_NO_INLINE inline void divmod_bytes(unsigned char* q, unsigned char* r, const unsigned char* a,
                                                                         const unsigned char* b, const bool is_signed) noexcept
{
    // The divisor and remainder carry one extra byte, see below
    unsigned char u[16] {};
    unsigned char v[17] {};
    unsigned char quo[16] {};
    unsigned char rem[17] {};
    std::memcpy(u, a, 16U);
    std::memcpy(v, b, 16U);

    const auto negative_u {is_signed && (u[15] & 0x80U) != 0U};
    const auto negative_v {is_signed && (v[15] & 0x80U) != 0U};
    if (negative_u)
    {
        negate_bytes(u);
    }
    if (negative_v)
    {
        negate_bytes(v);
    }

    // The remainder stays below the divisor, so after each shift it fits in the divisor's
    // significant bytes plus one. The inner loops only cover those, which is why small divisors are fast.
    // The guard keeps a zero divisor, which is undefined for the operators, from running off the array
    std::uint8_t v_len {16U};
    while (v_len != 0U && v[v_len - 1U] == 0U)
    {
        --v_len;
    }

    // Zero bytes at the top of the dividend only produce zero quotient bytes
    std::uint8_t k {16U};
    while (k != 0U && u[k - 1U] == 0U)
    {
        --k;
    }

    while (k != 0U)
    {
        --k;
        for (std::uint8_t mask {0x80U}; mask != 0U; mask = static_cast<std::uint8_t>(mask >> 1U))
        {
            // Shift the next dividend bit into the remainder
            auto carry {static_cast<unsigned char>((u[k] & mask) != 0U)};
            for (std::uint8_t i {}; i <= v_len; ++i)
            {
                const auto next {static_cast<unsigned char>(rem[i] >> 7U)};
                rem[i] = static_cast<unsigned char>((rem[i] << 1U) | carry);
                carry = next;
            }

            auto subtract {true};
            for (std::uint8_t i {static_cast<std::uint8_t>(v_len + 1U)}; i != 0U; --i)
            {
                if (rem[i - 1U] != v[i - 1U])
                {
                    subtract = rem[i - 1U] > v[i - 1U];
                    break;
                }
            }

            if (subtract)
            {
                unsigned borrow {};
                for (std::uint8_t i {}; i <= v_len; ++i)
                {
                    const auto diff {static_cast<unsigned>(rem[i]) - v[i] - borrow};
                    rem[i] = static_cast<unsigned char>(diff);
                    borrow = (diff >> 8U) & 1U;
                }
                quo[k] = static_cast<unsigned char>(quo[k] | mask);
            }
        }
    }

    if (q != nullptr)
    {
        if (negative_u != negative_v)
        {
            negate_bytes(quo);
        }
        std::memcpy(q, quo, 16U);
    }
    if (r != nullptr)
    {
        if (negative_u)
        {
            negate_bytes(rem);
        }
        std::memcpy(r, rem, 16U);
    }
}

template <bool is_signed, typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_div(const T& lhs, const T& rhs) noexcept
{
    T quotient {};
    divmod_bytes(value_bytes(quotient), nullptr, value_bytes(lhs), value_bytes(rhs), is_signed);
    return quotient;
}

template <bool is_signed, typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_mod(const T& lhs, const T& rhs) noexcept
{
    T remainder {};
    divmod_bytes(nullptr, value_bytes(remainder), value_bytes(lhs), value_bytes(rhs), is_signed);
    return remainder;
}

// The quot and rem pair of div()
template <typename Result, bool is_signed, typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE Result size_div_result(const T& lhs, const T& rhs) noexcept
{
    Result result {};
    divmod_bytes(value_bytes(result.quot), value_bytes(result.rem), value_bytes(lhs), value_bytes(rhs), is_signed);
    return result;
}

//=====================================
// Multiplication
//=====================================

// r = a * b modulo 2^128, which is the same bytes for signed and unsigned operands. r may be a or b.
// Schoolbook rows over the significant bytes of b, so small multipliers are fast.
BOOST_INT128_HOST_DEVICE BOOST_INT128_NO_INLINE inline void mul_bytes(unsigned char* r, const unsigned char* a,
                                                                      const unsigned char* b) noexcept
{
    std::uint8_t b_len {16U};
    while (b_len != 0U && b[b_len - 1U] == 0U)
    {
        --b_len;
    }

    unsigned char acc[16] {};
    for (std::uint8_t i {}; i < 16U; ++i)
    {
        if (a[i] == 0U)
        {
            continue;
        }

        // Never more than 16 - i columns fit, and 255 * 255 + 255 + 255 stays within 16 bits
        const auto columns {static_cast<std::uint8_t>(16U - i)};
        const auto count {b_len < columns ? b_len : columns};
        unsigned carry {};
        for (std::uint8_t j {}; j < count; ++j)
        {
            const auto sum {static_cast<unsigned>(acc[i + j]) + static_cast<unsigned>(a[i]) * static_cast<unsigned>(b[j]) + carry};
            acc[i + j] = static_cast<unsigned char>(sum);
            carry = sum >> 8U;
        }
        if (count < columns)
        {
            acc[i + count] = static_cast<unsigned char>(carry);
        }
    }

    std::memcpy(r, acc, 16U);
}

// r = a * b where b is the nb byte little-endian integer at b, extended to 16 bytes with fill
BOOST_INT128_HOST_DEVICE BOOST_INT128_NO_INLINE inline void mul_scalar_bytes(unsigned char* r, const unsigned char* a,
                                                                             const unsigned char* b, const std::uint8_t nb,
                                                                             const unsigned char fill) noexcept
{
    unsigned char wide[16] {};
    for (std::uint8_t i {}; i < 16U; ++i)
    {
        wide[i] = i < nb ? b[i] : fill;
    }

    mul_bytes(r, a, wide);
}

template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_mul(T lhs, const T& rhs) noexcept
{
    mul_bytes(value_bytes(lhs), value_bytes(lhs), value_bytes(rhs));
    return lhs;
}

// lhs * rhs for a builtin integer rhs, sign extended when rhs is signed
template <typename T, typename Integer>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_mul_scalar(T lhs, const Integer rhs) noexcept
{
    const auto negative {std::is_signed<Integer>::value && (value_bytes(rhs)[sizeof(Integer) - 1U] & 0x80U) != 0U};
    mul_scalar_bytes(value_bytes(lhs), value_bytes(lhs), value_bytes(rhs), static_cast<std::uint8_t>(sizeof(Integer)),
                     static_cast<unsigned char>(negative ? 0xFFU : 0U));
    return lhs;
}


//=====================================
// Shifts
//=====================================

// Shifts a by count (taken modulo 128) bits: left when left is set, else right, with sign fill when arithmetic.
// Whole bytes move first, then the remaining 0..7 bits are carried through the bytes. r may be a.
BOOST_INT128_HOST_DEVICE BOOST_INT128_NO_INLINE inline void shift_bytes(unsigned char* r, const unsigned char* a, const unsigned char count,
                                                                        const bool left, const bool arithmetic) noexcept
{
    const auto fill {static_cast<unsigned char>((arithmetic && (a[15] & 0x80U) != 0U) ? 0xFFU : 0U)};
    const auto skip {static_cast<std::uint8_t>((count & 127U) >> 3U)};
    const auto bits {static_cast<std::uint8_t>(count & 7U)};

    if (left)
    {
        for (std::uint8_t i {16U}; i != 0U; --i)
        {
            r[i - 1U] = (i > skip) ? a[i - 1U - skip] : static_cast<unsigned char>(0U);
        }

        unsigned carry {};
        for (std::uint8_t i {}; i < 16U; ++i)
        {
            const auto word {(static_cast<unsigned>(r[i]) << bits) | carry};
            r[i] = static_cast<unsigned char>(word);
            carry = word >> 8U;
        }
    }
    else
    {
        for (std::uint8_t i {}; i < 16U; ++i)
        {
            const auto j {static_cast<std::uint8_t>(i + skip)};
            r[i] = (j < 16U) ? a[j] : fill;
        }

        unsigned carry {fill};
        for (std::uint8_t i {16U}; i != 0U; --i)
        {
            const auto word {(carry << 8U) | r[i - 1U]};
            carry = r[i - 1U];
            r[i - 1U] = static_cast<unsigned char>(word >> bits);
        }
    }
}

template <bool left, bool arithmetic, typename T, typename Integer>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_shift(T lhs, const Integer rhs) noexcept
{
    shift_bytes(value_bytes(lhs), value_bytes(lhs), static_cast<unsigned char>(static_cast<std::uint64_t>(rhs)), left, arithmetic);
    return lhs;
}


//=====================================
// Comparison, bitwise, increment, decrement and negation
//=====================================

// Three way compare of the 16 bytes at a and b, scanning from the most significant byte.
// Returns a negative value, zero or a positive value. Signed order is unsigned order, so
// pass 0x80 as flip to flip the sign bit of the top byte, or 0 for an unsigned compare.
BOOST_INT128_HOST_DEVICE BOOST_INT128_NO_INLINE inline std::int8_t compare_bytes(const unsigned char* a, const unsigned char* b,
                                                                                 unsigned char flip) noexcept
{
    a += 16;
    b += 16;
    unsigned char x {};
    unsigned char y {};
    std::uint8_t n {16U};
    do
    {
        x = static_cast<unsigned char>(*--a ^ flip);
        y = static_cast<unsigned char>(*--b ^ flip);
        flip = 0U;
    } while (x == y && --n != 0U);

    return static_cast<std::int8_t>(x == y ? 0 : (x < y ? -1 : 1));
}

template <bool is_signed, typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE std::int8_t size_compare(const T& lhs, const T& rhs) noexcept
{
    return compare_bytes(value_bytes(lhs), value_bytes(rhs), is_signed ? 0x80U : 0U);
}

// Adds one to the 16 bytes at b, or subtracts one when decrement is set, wrapping around
BOOST_INT128_HOST_DEVICE BOOST_INT128_NO_INLINE inline void step_bytes(unsigned char* b, const bool decrement) noexcept
{
    const auto edge {static_cast<unsigned char>(decrement ? 0U : 0xFFU)};
    for (std::uint8_t i {}; i < 16U; ++i)
    {
        const auto before {b[i]};
        b[i] = static_cast<unsigned char>(decrement ? before - 1U : before + 1U);
        if (before != edge)
        {
            break;
        }
    }
}

// Adds one to value in place, or subtracts one when decrement is set, and returns it
template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T& size_step(T& value, const bool decrement) noexcept
{
    step_bytes(value_bytes(value), decrement);
    return value;
}

// Two's complement negation, wrapping: the minimum value negates to itself
template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_negate(T value) noexcept
{
    negate_bytes(value_bytes(value));
    return value;
}

// Absolute value of a signed T, the minimum value stays itself
template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_abs(T value) noexcept
{
    if ((value_bytes(value)[15] & 0x80U) != 0U)
    {
        negate_bytes(value_bytes(value));
    }

    return value;
}


//=====================================
// Bitwise and comparisons with builtin integers, on 32-bit words
//=====================================

// These stay inline: a shared routine costs more than it saves for such short operations.
// avr-gcc compiles them on 32-bit words far more compactly than on the two 64-bit members, and
// loading each word straight from the object avoids copying the value first.

// Word i of a value, least significant first
template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE std::uint32_t load_word(const T& value, const std::uint8_t i) noexcept
{
    std::uint32_t word {};
    std::memcpy(&word, value_bytes(value) + 4U * i, sizeof(word));
    return word;
}

template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE void store_word(T& value, const std::uint8_t i, const std::uint32_t word) noexcept
{
    std::memcpy(value_bytes(value) + 4U * i, &word, sizeof(word));
}

#if defined(_MSC_VER)
#  pragma warning(push)
#  pragma warning(disable : 4127) // Conditional expression is constant before C++17
#endif

// A builtin integer of up to 64 bits extended to 128 bits as the operators convert it: sign
// extended when its type is signed, zero extended otherwise. fill is each of the top two words.
struct scalar_parts
{
    std::uint32_t low;
    std::uint32_t high;
    std::uint32_t fill;
};

template <typename Integer>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE scalar_parts make_scalar_parts(const Integer value) noexcept
{
    const auto negative {is_signed_integer_v<Integer> && (value_bytes(value)[sizeof(Integer) - 1U] & 0x80U) != 0U};
    const auto fill {negative ? UINT32_MAX : UINT32_C(0)};
    const auto high {sizeof(Integer) > 4U ? static_cast<std::uint32_t>(static_cast<std::uint64_t>(value) >> 32U) : fill};

    return scalar_parts{static_cast<std::uint32_t>(value), high, fill};
}

// The bitwise operation op ('&', '|' or '^') of two words
template <char op>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE std::uint32_t bitwise_word(const std::uint32_t a, const std::uint32_t b) noexcept
{
    return op == '&' ? (a & b) : (op == '|' ? (a | b) : (a ^ b));
}

template <char op, typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_bitwise(T lhs, const T& rhs) noexcept
{
    // Constant word indices keep each access a plain load or store
    store_word(lhs, 0U, bitwise_word<op>(load_word(lhs, 0U), load_word(rhs, 0U)));
    store_word(lhs, 1U, bitwise_word<op>(load_word(lhs, 1U), load_word(rhs, 1U)));
    store_word(lhs, 2U, bitwise_word<op>(load_word(lhs, 2U), load_word(rhs, 2U)));
    store_word(lhs, 3U, bitwise_word<op>(load_word(lhs, 3U), load_word(rhs, 3U)));

    return lhs;
}

template <char op, typename T, typename Integer>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_bitwise_scalar(T lhs, const Integer rhs) noexcept
{
    // Only the builtin 128-bit types of a host are wider than 64 bits
    BOOST_INT128_IF_CONSTEXPR (sizeof(Integer) > 8U)
    {
        return size_bitwise<op>(lhs, static_cast<T>(rhs));
    }

    const auto parts {make_scalar_parts(rhs)};
    store_word(lhs, 0U, bitwise_word<op>(load_word(lhs, 0U), parts.low));
    store_word(lhs, 1U, bitwise_word<op>(load_word(lhs, 1U), parts.high));
    store_word(lhs, 2U, bitwise_word<op>(load_word(lhs, 2U), parts.fill));
    store_word(lhs, 3U, bitwise_word<op>(load_word(lhs, 3U), parts.fill));

    return lhs;
}

template <typename T>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE T size_not(T value) noexcept
{
    store_word(value, 0U, ~load_word(value, 0U));
    store_word(value, 1U, ~load_word(value, 1U));
    store_word(value, 2U, ~load_word(value, 2U));
    store_word(value, 3U, ~load_word(value, 3U));

    return value;
}

// Whether lhs equals rhs extended to 128 bits
template <typename T, typename Integer>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE bool size_equal_scalar(const T& lhs, const Integer rhs) noexcept
{
    BOOST_INT128_IF_CONSTEXPR (sizeof(Integer) > 8U)
    {
        return size_compare<false>(lhs, static_cast<T>(rhs)) == 0;
    }

    const auto parts {make_scalar_parts(rhs)};

    return ((load_word(lhs, 0U) ^ parts.low) | (load_word(lhs, 1U) ^ parts.high) |
            (load_word(lhs, 2U) ^ parts.fill) | (load_word(lhs, 3U) ^ parts.fill)) == 0U;
}

// Three-way comparison of lhs with rhs extended to 128 bits: negative, zero or positive.
// With is_signed the top words compare as signed (int128), otherwise as unsigned (uint128).
template <bool is_signed, typename T, typename Integer>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE int size_compare_scalar(const T& lhs, const Integer rhs) noexcept
{
    BOOST_INT128_IF_CONSTEXPR (sizeof(Integer) > 8U)
    {
        return size_compare<is_signed>(lhs, static_cast<T>(rhs));
    }

    const auto parts {make_scalar_parts(rhs)};
    const auto flip {is_signed ? UINT32_C(0x80000000) : UINT32_C(0)};

    const auto top {load_word(lhs, 3U) ^ flip};
    const auto top_rhs {parts.fill ^ flip};
    if (top != top_rhs)
    {
        return top < top_rhs ? -1 : 1;
    }

    const auto upper {load_word(lhs, 2U)};
    if (upper != parts.fill)
    {
        return upper < parts.fill ? -1 : 1;
    }

    const auto high {load_word(lhs, 1U)};
    if (high != parts.high)
    {
        return high < parts.high ? -1 : 1;
    }

    const auto low {load_word(lhs, 0U)};
    if (low != parts.low)
    {
        return low < parts.low ? -1 : 1;
    }

    return 0;
}

#if defined(_MSC_VER)
#  pragma warning(pop)
#endif

} // namespace detail
} // namespace int128
} // namespace boost

#endif // BOOST_INT128_SIZE_CORES

#endif // BOOST_INT128_DETAIL_SIZE_CORES_HPP
// ===== END boost/int128/detail/size_cores.hpp =====
// ===== BEGIN boost/int128/detail/float_conversion.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_DETAIL_FLOAT_CONVERSION_HPP
#define BOOST_INT128_DETAIL_FLOAT_CONVERSION_HPP

// [amalgamate] skipped duplicate include of boost/int128/detail/config.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/constants.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/clz.hpp

#ifndef BOOST_INT128_BUILD_MODULE

#include <cstdint>
#include <limits>
#include <type_traits>

#endif

namespace boost {
namespace int128 {
namespace detail {

// 2^exp as a T, exactly, for 0 <= exp <= 127. Splitting at 2^64 keeps both factors inside the
// range of an exact conversion from a 64-bit integer, so no rounding happens here
template <typename T>
BOOST_INT128_HOST_DEVICE constexpr T exact_power_of_two(const int exp) noexcept
{
    return exp < 64 ? static_cast<T>(UINT64_C(1) << exp)
                    : static_cast<T>(UINT64_C(1) << (exp - 64)) * offset_value_v<T>;
}

// A significand of 64 bits or more holds each word exactly, and holds the scaled high word
// exactly as well, so the addition is the only rounding and the two term form is already
// correctly rounded. x87 80-bit (64), IEEE binary128 (113) and IBM double-double (106) all
// take this path
template <typename T>
BOOST_INT128_HOST_DEVICE constexpr T unsigned_words_to_float_impl(const std::uint64_t high, const std::uint64_t low,
                                                                 std::true_type) noexcept
{
    return static_cast<T>(high) * offset_value_v<T> + static_cast<T>(low);
}

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4127) // conditional expression is constant
#endif

// float and double cannot hold the high word or the sum exactly, so high * 2^64 + low rounds
// as many as three times and lands up to one ulp away from the correctly rounded result.
// Round the 128-bit value to exactly digits bits here instead, once, then apply an exact
// power of two. See the note on ties in the body
//
// The two BOOST_INT128_IF_CONSTEXPR blocks handle types less wide than float
template <typename T>
BOOST_INT128_HOST_DEVICE constexpr T unsigned_words_to_float_impl(const std::uint64_t high, const std::uint64_t low,
                                                                 std::false_type) noexcept
{
    constexpr int digits {std::numeric_limits<T>::digits};

    if (high == UINT64_C(0))
    {
        BOOST_INT128_IF_CONSTEXPR (std::numeric_limits<T>::max_exponent < 64)
        {
            if (low == UINT64_C(0))
            {
                return T{0};
            }

            const auto shift_lo {static_cast<unsigned>(countl_zero(low))};
            const auto bit_length_lo {64 - static_cast<int>(shift_lo)};

            if (bit_length_lo > std::numeric_limits<T>::max_exponent)
            {
                return std::numeric_limits<T>::infinity();
            }

            // low fits in digits bits exactly (no bit below the top bit_length_lo bits
            // is ever set), so a single int to float conversion is already correctly
            // rounded and, thanks to the check above, always in range
            if (bit_length_lo <= digits)
            {
                return static_cast<T>(low);
            }

            constexpr int residue_bits_lo {64 - digits};
            const std::uint64_t residue_mask_lo {(UINT64_C(1) << residue_bits_lo) - UINT64_C(1)};
            const std::uint64_t halfway_lo {UINT64_C(1) << (residue_bits_lo - 1)};

            const auto norm {low << shift_lo};
            const auto significand_lo {norm >> residue_bits_lo};
            const auto residue_lo {norm & residue_mask_lo};

            const bool round_up_lo {residue_lo > halfway_lo ||
                                    (residue_lo == halfway_lo && (significand_lo & UINT64_C(1)) != UINT64_C(0))};

            const auto rounded_lo {significand_lo + (round_up_lo ? UINT64_C(1) : UINT64_C(0))};

            // bit_length_lo > digits here, so this exponent is always strictly positive
            return static_cast<T>(rounded_lo) * exact_power_of_two<T>(bit_length_lo - digits);
        }

        // Anything below 2^64 is one conversion the compiler already rounds correctly,
        // and T's range covers it (this branch is unreachable otherwise)
        return static_cast<T>(low);
    }

    // Normalize so bit 127 of the pair is set, which puts the significand at the top of the
    // high word. high is non-zero here, so the distance is always less than 64
    const auto shift {static_cast<unsigned>(countl_zero(high))};

    BOOST_INT128_IF_CONSTEXPR (std::numeric_limits<T>::max_exponent < 128)
    {
        if (128 - static_cast<int>(shift) > std::numeric_limits<T>::max_exponent)
        {
            return std::numeric_limits<T>::infinity();
        }
    }

    constexpr int residue_bits {64 - digits};
    constexpr std::uint64_t residue_mask {(UINT64_C(1) << residue_bits) - UINT64_C(1)};
    constexpr std::uint64_t halfway {UINT64_C(1) << (residue_bits - 1)};

    const auto norm_high {shift == 0U ? high : ((high << shift) | (low >> (64U - shift)))};
    const auto norm_low {shift == 0U ? low : (low << shift)};

    const auto significand {norm_high >> residue_bits};
    const auto residue {norm_high & residue_mask};

    // Round to nearest, ties to even. The discarded part is residue * 2^64 + norm_low, so it
    // is above the halfway point when residue is, and it is exactly the halfway point only
    // when residue equals halfway and every lower bit is clear
    const bool round_up {residue > halfway ||
                         (residue == halfway && (norm_low != UINT64_C(0) || (significand & UINT64_C(1)) != UINT64_C(0)))};

    const auto rounded {significand + (round_up ? UINT64_C(1) : UINT64_C(0))};

    // rounded holds digits bits, or digits + 1 when it carried, in which case it is a power of
    // two. Either way the conversion and the scaling are exact, so the product is the value
    // rounded exactly once. bit_length > digits always here (bit_length >= 65, and digits < 64
    // is this overload's precondition), so the exponent is always strictly positive
    return static_cast<T>(rounded) * exact_power_of_two<T>(static_cast<int>(64U - shift) + residue_bits);
}

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

// Converts the 128-bit value (high, low) to T, correctly rounded to nearest with ties to even
template <typename T>
BOOST_INT128_HOST_DEVICE constexpr T unsigned_words_to_float(const std::uint64_t high, const std::uint64_t low) noexcept
{
    return unsigned_words_to_float_impl<T>(high, low,
                                           std::integral_constant<bool, (std::numeric_limits<T>::digits >= 64)>{});
}

template <typename T>
BOOST_INT128_HOST_DEVICE constexpr T signed_words_to_float(const std::int64_t high, const std::uint64_t low) noexcept
{
    if (high < 0)
    {
        // Two's complement magnitude of the full 128-bit value.
        // INT128_MIN needs no special case since it yields high = 2^63, low = 0
        const auto abs_low {~low + UINT64_C(1)};
        const auto abs_high {~static_cast<std::uint64_t>(high) + (abs_low == UINT64_C(0) ? UINT64_C(1) : UINT64_C(0))};

        // The magnitude is rounded once and the negation is exact
        return -unsigned_words_to_float<T>(abs_high, abs_low);
    }

    return unsigned_words_to_float<T>(static_cast<std::uint64_t>(high), low);
}

// The other direction: a value in [0, 2^64) truncated toward zero into a 64-bit word.
// A cast straight to an unsigned type takes the compiler's unsigned conversion path, which
// subtracts 2^63 and puts the top bit back afterwards. Clang 7 emits that subtraction inside the
// window where it has already set the x87 control word to single precision, so an 80-bit long
// double loses every significand bit past the 24th. Splitting at 2^63 here keeps both conversions
// inside the signed range, where the conversion is one instruction on every compiler
template <typename T>
BOOST_INT128_HOST_DEVICE constexpr std::uint64_t float_to_uint64(const T value) noexcept
{
    constexpr T two_63 {static_cast<T>(UINT64_C(1) << 63)};

    // value - two_63 is exact: it is a multiple of the ulp of value, and it is below 2^63
    return value < two_63
           ? static_cast<std::uint64_t>(static_cast<std::int64_t>(value))
           : static_cast<std::uint64_t>(static_cast<std::int64_t>(value - two_63)) | (UINT64_C(1) << 63);
}

} // namespace detail
} // namespace int128
} // namespace boost

#endif // BOOST_INT128_DETAIL_FLOAT_CONVERSION_HPP
// ===== END boost/int128/detail/float_conversion.hpp =====

#ifndef BOOST_INT128_BUILD_MODULE

#include <cstdint>
#include <cstring>

#endif

namespace boost {
namespace int128 {

struct
    #if (defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)) && !defined(_M_IX86)
    alignas(alignof(detail::builtin_i128))
    #endif
int128
{
    #if BOOST_INT128_ENDIAN_LITTLE_BYTE
    std::uint64_t low {};
    std::uint64_t high {};
    #else

    #ifdef __GNUC__
    #  pragma GCC diagnostic push
    #  pragma GCC diagnostic ignored "-Wreorder"
    #endif

    std::uint64_t high {};
    std::uint64_t low {};

    #ifdef __GNUC__
    #  pragma GCC diagnostic pop
    #endif

    #endif

    // Defaulted basic construction
    constexpr int128() noexcept = default;
    constexpr int128(const int128&) noexcept = default;
    constexpr int128(int128&&) noexcept = default;
    constexpr int128& operator=(const int128&) noexcept = default;
    constexpr int128& operator=(int128&&) noexcept = default;

    // Requires a conversion file to be implemented
    BOOST_INT128_HOST_DEVICE constexpr int128(const uint128& v) noexcept;

    // Construct from integral types
    #if BOOST_INT128_ENDIAN_LITTLE_BYTE

    BOOST_INT128_HOST_DEVICE constexpr int128(const std::int64_t hi, const std::uint64_t lo) noexcept : low{lo}, high{static_cast<std::uint64_t>(hi)} {}

    template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr int128(const SignedInteger v) noexcept : low {static_cast<std::uint64_t>(v)}, high {v < 0 ? ~UINT64_C(0) : UINT64_C(0)} {}

    template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr int128(const UnsignedInteger v) noexcept : low {static_cast<std::uint64_t>(v)}, high {} {}

    #if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

    BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128(const detail::builtin_i128 v) noexcept : low {static_cast<std::uint64_t>(v & static_cast<detail::builtin_i128>(detail::low_word_mask))}, high {static_cast<std::uint64_t>(v >> static_cast<detail::builtin_i128>(64U))} {}
    BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128(const detail::builtin_u128 v) noexcept : low {static_cast<std::uint64_t>(v & static_cast<detail::builtin_u128>(detail::low_word_mask))}, high {static_cast<std::uint64_t>(v >> static_cast<detail::builtin_u128>(64U))} {}

    #endif // BOOST_INT128_HAS_INT128

    #else // Big endian

    BOOST_INT128_HOST_DEVICE constexpr int128(const std::int64_t hi, const std::uint64_t lo) noexcept : high{static_cast<std::uint64_t>(hi)}, low{lo} {}

    template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr int128(const SignedInteger v) noexcept : high{v < 0 ? ~UINT64_C(0) : UINT64_C(0)}, low{static_cast<std::uint64_t>(v)} {}

    template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr int128(const UnsignedInteger v) noexcept : high {}, low {static_cast<std::uint64_t>(v)} {}

    #if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

    BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128(const detail::builtin_i128 v) noexcept : high {static_cast<std::uint64_t>(v >> 64U)}, low {static_cast<std::uint64_t>(v & detail::low_word_mask)} {}
    BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128(const detail::builtin_u128 v) noexcept : high {static_cast<std::uint64_t>(v >> 64U)}, low {static_cast<std::uint64_t>(v & detail::low_word_mask)} {}

    #endif // BOOST_INT128_HAS_INT128

    #endif // BOOST_INT128_ENDIAN_LITTLE_BYTE

    // Construct from floating-point types
    template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr int128(Float f) noexcept;

    // The high word read as a signed value.
    // Every operation whose meaning depends on the sign of the value goes through
    // this rather than reading high directly.
    BOOST_INT128_HOST_DEVICE constexpr std::int64_t signed_high() const noexcept { return static_cast<std::int64_t>(high); }

    // Integer Conversion operators
    BOOST_INT128_HOST_DEVICE explicit constexpr operator bool() const noexcept { return low || high; }

    template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr operator SignedInteger() const noexcept { return static_cast<SignedInteger>(low); }

    #ifdef _MSC_VER
    #  pragma warning(push)
    #  pragma warning(disable:4127)
    #endif

    template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr operator UnsignedInteger() const noexcept
    {
        BOOST_INT128_IF_CONSTEXPR (std::is_same<UnsignedInteger, bool>::value)
        {
            return low || high;
        }
        else
        {
            return static_cast<UnsignedInteger>(low);
        }
    }

    #ifdef _MSC_VER
    #  pragma warning(pop)
    #endif

    #if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

    #ifdef BOOST_INT128_HAS_MSVC_INT128
    BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR operator detail::builtin_i128() const noexcept { return static_cast<detail::builtin_i128>(boost::int128_detail::builtin128_from_words(high, low)); }
    BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR operator detail::builtin_u128() const noexcept { return boost::int128_detail::builtin128_from_words(high, low); }
    #else
    BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR operator detail::builtin_i128() const noexcept { return static_cast<detail::builtin_i128>(static_cast<detail::builtin_u128>(high) << static_cast<detail::builtin_u128>(64)) | static_cast<detail::builtin_i128>(low); }
    BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR operator detail::builtin_u128() const noexcept { return (static_cast<detail::builtin_u128>(high) << static_cast<detail::builtin_u128>(64)) | static_cast<detail::builtin_u128>(low); }
    #endif

    #endif // BOOST_INT128_HAS_INT128

    // Conversion to float
    // Uses the builtin 128-bit conversion where one exists, and otherwise converts
    // the unsigned magnitude as high * 2^64 + low before applying the sign.
    // See detail/float_conversion.hpp for why the sign handling is required
    BOOST_INT128_HOST_DEVICE constexpr operator float() const noexcept;
    BOOST_INT128_HOST_DEVICE constexpr operator double() const noexcept;

    // Long double does not exist on the CUDA or SYCL (spir64) device
    #if !defined(BOOST_INT128_HAS_GPU_SUPPORT)
    constexpr operator long double() const noexcept;
    #endif

    // C++23 <stdfloat> extended types
    #if !defined(BOOST_INT128_HAS_GPU_SUPPORT) && defined(BOOST_INT128_HAS_STDFLOAT)
    template <typename ExtFloat, std::enable_if_t<detail::is_extended_floating_point_v<ExtFloat>, bool> = true>
    BOOST_INT128_HOST_DEVICE constexpr operator ExtFloat() const noexcept
    {
        return detail::signed_words_to_float<ExtFloat>(signed_high(), low);
    }
    #endif

    // Compound Or
    template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr int128& operator|=(Integer rhs) noexcept;

    BOOST_INT128_HOST_DEVICE constexpr int128& operator|=(int128 rhs) noexcept;

    #ifdef BOOST_INT128_HAS_MSVC_INT128

    template <BOOST_INT128_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE inline int128& operator|=(Integer rhs) noexcept;

    #endif // BOOST_INT128_HAS_MSVC_INT128

    // Compound And
    template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr int128& operator&=(Integer rhs) noexcept;

    BOOST_INT128_HOST_DEVICE constexpr int128& operator&=(int128 rhs) noexcept;

    #ifdef BOOST_INT128_HAS_MSVC_INT128

    template <BOOST_INT128_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE inline int128& operator&=(Integer rhs) noexcept;

    #endif // BOOST_INT128_HAS_MSVC_INT128

    // Compound XOR
    template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr int128& operator^=(Integer rhs) noexcept;

    BOOST_INT128_HOST_DEVICE constexpr int128& operator^=(int128 rhs) noexcept;

    #ifdef BOOST_INT128_HAS_MSVC_INT128

    template <BOOST_INT128_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE inline int128& operator^=(Integer rhs) noexcept;

    #endif // BOOST_INT128_HAS_MSVC_INT128

    // Compound Left Shift
    template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr int128& operator<<=(Integer rhs) noexcept;

    BOOST_INT128_HOST_DEVICE constexpr int128& operator<<=(int128 rhs) noexcept;

    #ifdef BOOST_INT128_HAS_MSVC_INT128

    template <BOOST_INT128_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE inline int128& operator<<=(Integer rhs) noexcept;

    #endif // BOOST_INT128_HAS_MSVC_INT128

    // Compound Right Shift
    template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr int128& operator>>=(Integer rhs) noexcept;

    BOOST_INT128_HOST_DEVICE constexpr int128& operator>>=(int128 rhs) noexcept;

    #ifdef BOOST_INT128_HAS_MSVC_INT128

    template <BOOST_INT128_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE inline int128& operator>>=(Integer rhs) noexcept;

    #endif // BOOST_INT128_HAS_MSVC_INT128

    // Prefix and postfix increment
    BOOST_INT128_HOST_DEVICE constexpr int128& operator++() noexcept;
    BOOST_INT128_HOST_DEVICE constexpr int128 operator++(int) noexcept;

    // Prefix and postfix decrment
    BOOST_INT128_HOST_DEVICE constexpr int128& operator--() noexcept;
    BOOST_INT128_HOST_DEVICE constexpr int128 operator--(int) noexcept;

    // Compound Addition
    template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr int128& operator+=(Integer rhs) noexcept;

    BOOST_INT128_HOST_DEVICE constexpr int128& operator+=(int128 rhs) noexcept;

    #ifdef BOOST_INT128_HAS_MSVC_INT128

    template <BOOST_INT128_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE inline int128& operator+=(Integer rhs) noexcept;

    #endif // BOOST_INT128_HAS_MSVC_INT128

    // Compound Subtraction
    template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr int128& operator-=(Integer rhs) noexcept;

    BOOST_INT128_HOST_DEVICE constexpr int128& operator-=(int128 rhs) noexcept;

    #ifdef BOOST_INT128_HAS_MSVC_INT128

    template <BOOST_INT128_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE inline int128& operator-=(Integer rhs) noexcept;

    #endif // BOOST_INT128_HAS_MSVC_INT128

    // Compound Multiplication
    template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr int128& operator*=(Integer rhs) noexcept;

    BOOST_INT128_HOST_DEVICE constexpr int128& operator*=(int128 rhs) noexcept;

    #ifdef BOOST_INT128_HAS_MSVC_INT128

    template <BOOST_INT128_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE inline int128& operator*=(Integer rhs) noexcept;

    #endif // BOOST_INT128_HAS_MSVC_INT128

    // Compound Division
    template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr int128& operator/=(Integer rhs) noexcept;

    BOOST_INT128_HOST_DEVICE constexpr int128& operator/=(int128 rhs) noexcept;

    #ifdef BOOST_INT128_HAS_MSVC_INT128

    template <BOOST_INT128_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE inline int128& operator/=(Integer rhs) noexcept;

    #endif // BOOST_INT128_HAS_MSVC_INT128

    // Compound Modulo
    template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr int128& operator%=(Integer rhs) noexcept;

    BOOST_INT128_HOST_DEVICE constexpr int128& operator%=(int128 rhs) noexcept;

    #ifdef BOOST_INT128_HAS_MSVC_INT128

    template <BOOST_INT128_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE inline int128& operator%=(Integer rhs) noexcept;

    #endif // BOOST_INT128_HAS_MSVC_INT128

    // Compound assignment with floating point types.
    // Matches the builtin: this value is converted to Float, the operation is applied in
    // floating point, and the result is converted back, truncating toward zero.
    template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr int128& operator+=(Float rhs) noexcept;

    template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr int128& operator-=(Float rhs) noexcept;

    template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr int128& operator*=(Float rhs) noexcept;

    template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr int128& operator/=(Float rhs) noexcept;

    // The builtin does not allow a floating point operand for these, so neither do we.
    // Without these the implicit floating point constructor would silently truncate rhs
    template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT128_HOST_DEVICE int128& operator%=(Float rhs) = delete;

    template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT128_HOST_DEVICE int128& operator&=(Float rhs) = delete;

    template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT128_HOST_DEVICE int128& operator|=(Float rhs) = delete;

    template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT128_HOST_DEVICE int128& operator^=(Float rhs) = delete;

    template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT128_HOST_DEVICE int128& operator<<=(Float rhs) = delete;

    template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT128_HOST_DEVICE int128& operator>>=(Float rhs) = delete;
};

namespace detail {

// Builds an int128 from the raw two's complement words
// Enables vectorization
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr int128 from_bits(const std::uint64_t hi, const std::uint64_t lo) noexcept
{
    int128 result {};
    result.high = hi;
    result.low = lo;
    return result;
}

} // namespace detail

//=====================================
// Float Conversion Operators
//=====================================

// When the builtin 128-bit type exists we convert through it since the compiler
// runtime (__floattisf and friends) is correctly rounded. The portable fallback
// converts the unsigned magnitude and applies the sign; see detail/float_conversion.hpp
// for why the raw words can not be composed directly for negative values

BOOST_INT128_HOST_DEVICE constexpr int128::operator float() const noexcept
{
    #if defined(BOOST_INT128_HAS_INT128) && !defined(BOOST_INT128_HAS_GPU_SUPPORT)

    return static_cast<float>(static_cast<detail::builtin_i128>(*this));

    #else

    return detail::signed_words_to_float<float>(signed_high(), low);

    #endif
}

BOOST_INT128_HOST_DEVICE constexpr int128::operator double() const noexcept
{
    #if defined(BOOST_INT128_HAS_INT128) && !defined(BOOST_INT128_HAS_GPU_SUPPORT)

    return static_cast<double>(static_cast<detail::builtin_i128>(*this));

    #else

    return detail::signed_words_to_float<double>(signed_high(), low);

    #endif
}

#if !defined(BOOST_INT128_HAS_GPU_SUPPORT)

constexpr int128::operator long double() const noexcept
{
    #if defined(BOOST_INT128_HAS_INT128)

    return static_cast<long double>(static_cast<detail::builtin_i128>(*this));

    #else

    return detail::signed_words_to_float<long double>(signed_high(), low);

    #endif
}

#endif

//=====================================
// Float Construction
//=====================================

// Inverse of operator(Float).
// NaN -> 0;
// f >= 2^127 -> INT128_MAX;
// f < -2^127 -> INT128_MIN.
#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4127) // Conditional expression is constant pre-C++17
#endif

template <BOOST_INT128_FLOATING_POINT_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128::int128(Float f) noexcept
{
    // A type this narrow cannot hold the ladder's scale constants below
    BOOST_INT128_IF_CONSTEXPR (std::numeric_limits<Float>::max_exponent < 128)
    {
        *this = int128(static_cast<float>(f));
        return;
    }

    constexpr Float two_32 {static_cast<Float>(UINT64_C(1) << 32)};
    constexpr Float two_64 {two_32 * two_32};
    constexpr Float two_127 {two_64 * static_cast<Float>(UINT64_C(1) << 63)};

    // NaN: leave default-initialized (zero). NaN compares false to everything,
    // so neither >= 0 nor <= 0 holds.
    if (!(f >= Float{0}) && !(f <= Float{0}))
    {
        return;
    }

    if (f >= two_127)
    {
        high = UINT64_C(0x7FFFFFFFFFFFFFFF);
        low = UINT64_MAX;
        return;
    }

    if (f <= -two_127)
    {
        high = UINT64_C(0x8000000000000000);
        low = UINT64_C(0);
        return;
    }

    const bool negative {f < Float{0}};
    const Float abs_f {negative ? -f : f};

    std::uint64_t h {detail::float_to_uint64(abs_f / two_64)};
    const Float remainder {abs_f - static_cast<Float>(h) * two_64};
    std::uint64_t l {detail::float_to_uint64(remainder)};

    if (negative)
    {
        // Two's complement negation of (h, l): new_l = -l (with wraparound),
        // new_h = ~h if a borrow occurred (l != 0), else ~h + 1.
        const bool low_was_zero {l == UINT64_C(0)};
        l = UINT64_C(0) - l;
        h = ~h + (low_was_zero ? UINT64_C(1) : UINT64_C(0));
    }

    high = h;
    low = l;
}

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

//=====================================
// Unary Operators
//=====================================

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 operator+(const int128 value) noexcept
{
    return value;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 operator-(const int128 value) noexcept
{
    BOOST_INT128_SIZE_RETURN(value, detail::size_negate(value))

    #if defined(__aarch64__) && defined(__GNUC__) && !defined(__clang__) && defined(BOOST_INT128_HAS_INT128)

    // GCC lowers this to negs/ngc; unsigned domain so that min() wraps to itself
    return int128{UINT64_C(0) - static_cast<detail::builtin_u128>(value)};

    #else

    return detail::from_bits(detail::negate_high_word(value.high, value.low), UINT64_C(0) - value.low);

    #endif
}

//=====================================
// Equality Operators
//=====================================

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr bool operator==(const int128 lhs, const bool rhs) noexcept
{
    return lhs.high == 0 && lhs.low == static_cast<std::uint64_t>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr bool operator==(const bool lhs, const int128 rhs) noexcept
{
    return rhs.high == 0 && rhs.low == static_cast<std::uint64_t>(lhs);
}

#if defined(__clang__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wsign-conversion"
#  pragma clang diagnostic ignored "-Wsign-compare"
#elif defined(__GNUC__)
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wsign-conversion"
#  pragma GCC diagnostic ignored "-Wsign-compare"
#endif

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr bool operator==(BOOST_INT128_SIZE_ARG(int128) lhs, BOOST_INT128_SIZE_ARG(int128) rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare<true>(lhs, rhs) == 0)

    // x64 and ARM64 like the values in opposite directions

    #if defined(__aarch64__) || defined(_M_ARM64) || defined(__x86_64__) || defined(_M_X64) || defined(_M_IX86)

    return lhs.low == rhs.low && lhs.high == rhs.high;

    #else

    return lhs.high == rhs.high && lhs.low == rhs.low;

    #endif
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator==(const int128 lhs, const SignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_equal_scalar(lhs, rhs))

    return lhs.high == (rhs < 0 ? ~UINT64_C(0) : UINT64_C(0)) && lhs.low == static_cast<std::uint64_t>(rhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator==(const SignedInteger lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_equal_scalar(rhs, lhs))

    return rhs.high == (lhs < 0 ? ~UINT64_C(0) : UINT64_C(0)) && rhs.low == static_cast<std::uint64_t>(lhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator==(const int128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_equal_scalar(lhs, rhs))

    return lhs.high == 0 && lhs.low == static_cast<std::uint64_t>(rhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator==(const UnsignedInteger lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_equal_scalar(rhs, lhs))

    return rhs.high == 0 && rhs.low == static_cast<std::uint64_t>(lhs);
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator==(const int128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs == static_cast<int128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator==(const detail::builtin_i128 lhs, const int128 rhs) noexcept
{
    return static_cast<int128>(lhs) == rhs;
}

#endif // BOOST_INT128_HAS_INT128

//=====================================
// Inequality Operators
//=====================================

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr bool operator!=(BOOST_INT128_SIZE_ARG(int128) lhs, BOOST_INT128_SIZE_ARG(int128) rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare<true>(lhs, rhs) != 0)

    // x64 and ARM64 like the values in opposite directions

    #if defined(__aarch64__) || defined(_M_ARM64) || defined(_M_X64) || defined(_M_IX86)

    return lhs.low != rhs.low || lhs.high != rhs.high;

    #elif defined(__x86_64__) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION) && defined(__GNUC__) && !defined(__clang__) && defined(BOOST_INT128_HAS_INT128)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        return lhs.high != rhs.high || lhs.low != rhs.low;
    }
    else
    {
        detail::builtin_i128 builtin_lhs {};
        detail::builtin_i128 builtin_rhs {};

        std::memcpy(&builtin_lhs, &lhs, sizeof(builtin_lhs));
        std::memcpy(&builtin_rhs, &rhs, sizeof(builtin_rhs));

        return builtin_lhs != builtin_rhs;
    }

    #else

    return lhs.high != rhs.high || lhs.low != rhs.low;

    #endif
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr bool operator!=(const int128 lhs, const bool rhs) noexcept
{
    return lhs.high != 0 || lhs.low != static_cast<std::uint64_t>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr bool operator!=(const bool lhs, const int128 rhs) noexcept
{
    return rhs.high != 0 || rhs.low != static_cast<std::uint64_t>(lhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator!=(const int128 lhs, const SignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, !detail::size_equal_scalar(lhs, rhs))

    return lhs.high != (rhs < 0 ? ~UINT64_C(0) : UINT64_C(0)) || lhs.low != static_cast<std::uint64_t>(rhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator!=(const SignedInteger lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, !detail::size_equal_scalar(rhs, lhs))

    return rhs.high != (lhs < 0 ? ~UINT64_C(0) : UINT64_C(0)) || rhs.low != static_cast<std::uint64_t>(lhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator!=(const int128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, !detail::size_equal_scalar(lhs, rhs))

    return lhs.high != 0 || lhs.low != static_cast<std::uint64_t>(rhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator!=(const UnsignedInteger lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, !detail::size_equal_scalar(rhs, lhs))

    return rhs.high != 0 || rhs.low != static_cast<std::uint64_t>(lhs);
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator!=(const int128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs != static_cast<int128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator!=(const detail::builtin_i128 lhs, const int128 rhs) noexcept
{
    return static_cast<int128>(lhs) != rhs;
}

#endif // BOOST_INT128_HAS_INT128

//=====================================
// Less than Operators
//=====================================

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr bool operator<(BOOST_INT128_SIZE_ARG(int128) lhs, BOOST_INT128_SIZE_ARG(int128) rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare<true>(lhs, rhs) < 0)

    // On ARM macs only with the clang compiler is casting to __int128 uniformly better (and seemingly cost free)
    #if defined(__aarch64__) && defined(__APPLE__) && defined(__clang__) && defined(BOOST_INT128_HAS_INT128)

    return static_cast<detail::builtin_i128>(lhs) < static_cast<detail::builtin_i128>(rhs);

    #elif defined(__x86_64__) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION) && defined(__GNUC__) && !defined(__clang__) && defined(BOOST_INT128_HAS_INT128)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        return lhs.high == rhs.high ? lhs.low < rhs.low : lhs.signed_high() < rhs.signed_high();
    }
    else
    {
        detail::builtin_i128 builtin_lhs {};
        detail::builtin_i128 builtin_rhs {};

        std::memcpy(&builtin_lhs, &lhs, sizeof(builtin_lhs));
        std::memcpy(&builtin_rhs, &rhs, sizeof(builtin_rhs));

        return builtin_lhs < builtin_rhs;
    }

    #elif defined(BOOST_INT128_HAS_BRANCHLESS_ORDERING)

    return (lhs.signed_high() < rhs.signed_high()) | ((lhs.high == rhs.high) & (lhs.low < rhs.low));

    #else

    return lhs.high == rhs.high ? lhs.low < rhs.low : lhs.signed_high() < rhs.signed_high();

    #endif
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator<(const int128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare_scalar<true>(lhs, rhs) < 0)

    return lhs.signed_high() < 0 || (lhs.high == 0 && lhs.low < static_cast<std::uint64_t>(rhs));
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator<(const UnsignedInteger lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_compare_scalar<true>(rhs, lhs) > 0)

    return rhs.signed_high() > 0 || (rhs.high == 0 && static_cast<std::uint64_t>(lhs) < rhs.low);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator<(const int128 lhs, const SignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare_scalar<true>(lhs, rhs) < 0)

    if (lhs.signed_high() < 0)
    {
        return rhs >= 0 ? true : lhs < static_cast<int128>(rhs);
    }

    if (lhs.signed_high() > 0 || rhs < 0)
    {
        return false;
    }

    return lhs.low < static_cast<std::uint64_t>(rhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator<(const SignedInteger lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_compare_scalar<true>(rhs, lhs) > 0)

    if (rhs.signed_high() < 0)
    {
        return lhs >= 0 ? false : static_cast<int128>(lhs) < rhs;
    }

    // rhs is positive
    if (rhs.signed_high() > 0 || lhs < 0)
    {
        return true;
    }

    return static_cast<std::uint64_t>(lhs) < rhs.low;
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator<(const int128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs < static_cast<int128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator<(const detail::builtin_i128 lhs, const int128 rhs) noexcept
{
    return static_cast<int128>(lhs) < rhs;
}

#endif // BOOST_INT128_HAS_INT128

//=====================================
// Greater than Operators
//=====================================

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr bool operator>(BOOST_INT128_SIZE_ARG(int128) lhs, BOOST_INT128_SIZE_ARG(int128) rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare<true>(lhs, rhs) > 0)

    // On ARM macs only with the clang compiler is casting to __int128 uniformly better (and seemingly cost free)
    #if defined(__aarch64__) && defined(__APPLE__) && defined(__clang__) && defined(BOOST_INT128_HAS_INT128)

    return static_cast<detail::builtin_i128>(lhs) > static_cast<detail::builtin_i128>(rhs);

    #elif defined(__x86_64__) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION) && defined(__GNUC__) && !defined(__clang__) && defined(BOOST_INT128_HAS_INT128)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        return lhs.high == rhs.high ? lhs.low > rhs.low : lhs.signed_high() > rhs.signed_high();
    }
    else
    {
        detail::builtin_i128 builtin_lhs {};
        detail::builtin_i128 builtin_rhs {};

        std::memcpy(&builtin_lhs, &lhs, sizeof(builtin_lhs));
        std::memcpy(&builtin_rhs, &rhs, sizeof(builtin_rhs));

        return builtin_lhs > builtin_rhs;
    }

    #elif defined(BOOST_INT128_HAS_BRANCHLESS_ORDERING)

    return (lhs.signed_high() > rhs.signed_high()) | ((lhs.high == rhs.high) & (lhs.low > rhs.low));

    #else

    return lhs.high == rhs.high ? lhs.low > rhs.low : lhs.signed_high() > rhs.signed_high();

    #endif
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator>(const int128 lhs, const SignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare_scalar<true>(lhs, rhs) > 0)

    return !(lhs < rhs) && !(lhs == rhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator>(const SignedInteger lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_compare_scalar<true>(rhs, lhs) < 0)

    return !(lhs < rhs) && !(lhs == rhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator>(const int128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare_scalar<true>(lhs, rhs) > 0)

    return lhs.signed_high() > 0 || (lhs.high == 0 && lhs.low > static_cast<std::uint64_t>(rhs));
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator>(const UnsignedInteger lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_compare_scalar<true>(rhs, lhs) < 0)

    return rhs.signed_high() < 0 || (rhs.high == 0 && static_cast<std::uint64_t>(lhs) > rhs.low);
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator>(const int128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs > static_cast<int128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator>(const detail::builtin_i128 lhs, const int128 rhs) noexcept
{
    return static_cast<int128>(lhs) > rhs;
}

#endif // BOOST_INT128_HAS_INT128

//=====================================
// Less Equal Operators
//=====================================

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr bool operator<=(BOOST_INT128_SIZE_ARG(int128) lhs, BOOST_INT128_SIZE_ARG(int128) rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare<true>(lhs, rhs) <= 0)

    // On ARM macs only with the clang compiler is casting to __int128 uniformly better (and seemingly cost free)
    #if defined(__aarch64__) && defined(__APPLE__) && defined(__clang__) && defined(BOOST_INT128_HAS_INT128)

    return static_cast<detail::builtin_i128>(lhs) <= static_cast<detail::builtin_i128>(rhs);

    #elif defined(__x86_64__) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION) && defined(__GNUC__) && !defined(__clang__) && defined(BOOST_INT128_HAS_INT128)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        return lhs.high == rhs.high ? lhs.low <= rhs.low : lhs.signed_high() <= rhs.signed_high();
    }
    else
    {
        detail::builtin_i128 builtin_lhs {};
        detail::builtin_i128 builtin_rhs {};

        std::memcpy(&builtin_lhs, &lhs, sizeof(builtin_lhs));
        std::memcpy(&builtin_rhs, &rhs, sizeof(builtin_rhs));

        return builtin_lhs <= builtin_rhs;
    }

    #elif defined(BOOST_INT128_HAS_BRANCHLESS_ORDERING)

    return (lhs.signed_high() < rhs.signed_high()) | ((lhs.high == rhs.high) & (lhs.low <= rhs.low));

    #else

    return lhs.high == rhs.high ? lhs.low <= rhs.low : lhs.signed_high() <= rhs.signed_high();

    #endif
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator<=(const int128 lhs, const SignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare_scalar<true>(lhs, rhs) <= 0)

    return !(lhs > rhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator<=(const SignedInteger lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_compare_scalar<true>(rhs, lhs) >= 0)

    return !(lhs > rhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator<=(const int128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare_scalar<true>(lhs, rhs) <= 0)

    return lhs.signed_high() < 0 || (lhs.high == 0 && lhs.low <= static_cast<std::uint64_t>(rhs));
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator<=(const UnsignedInteger lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_compare_scalar<true>(rhs, lhs) >= 0)

    return rhs.signed_high() > 0 || (rhs.high == 0 && static_cast<std::uint64_t>(lhs) <= rhs.low);
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator<=(const int128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs <= static_cast<int128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator<=(const detail::builtin_i128 lhs, const int128 rhs) noexcept
{
    return static_cast<int128>(lhs) <= rhs;
}

#endif // BOOST_INT128_HAS_INT128

//=====================================
// Greater Equal Operators
//=====================================

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr bool operator>=(BOOST_INT128_SIZE_ARG(int128) lhs, BOOST_INT128_SIZE_ARG(int128) rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare<true>(lhs, rhs) >= 0)

    // On ARM macs only with the clang compiler is casting to __int128 uniformly better (and seemingly cost free)
    #if defined(__aarch64__) && defined(__APPLE__) && defined(__clang__) && defined(BOOST_INT128_HAS_INT128)

    return static_cast<detail::builtin_i128>(lhs) >= static_cast<detail::builtin_i128>(rhs);

    #elif defined(__x86_64__) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION) && defined(__GNUC__) && !defined(__clang__) && defined(BOOST_INT128_HAS_INT128)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        return lhs.high == rhs.high ? lhs.low >= rhs.low : lhs.signed_high() >= rhs.signed_high();
    }
    else
    {
        detail::builtin_i128 builtin_lhs {};
        detail::builtin_i128 builtin_rhs {};

        std::memcpy(&builtin_lhs, &lhs, sizeof(builtin_lhs));
        std::memcpy(&builtin_rhs, &rhs, sizeof(builtin_rhs));

        return builtin_lhs >= builtin_rhs;
    }

    #elif defined(BOOST_INT128_HAS_BRANCHLESS_ORDERING)

    return (lhs.signed_high() > rhs.signed_high()) | ((lhs.high == rhs.high) & (lhs.low >= rhs.low));

    #else

    return lhs.high == rhs.high ? lhs.low >= rhs.low : lhs.signed_high() >= rhs.signed_high();

    #endif
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator>=(const int128 lhs, const SignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare_scalar<true>(lhs, rhs) >= 0)

    return !(lhs < rhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator>=(const SignedInteger lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_compare_scalar<true>(rhs, lhs) <= 0)

    return !(lhs < rhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator>=(const int128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare_scalar<true>(lhs, rhs) >= 0)

    return lhs.signed_high() > 0 || (lhs.high == 0 && lhs.low >= static_cast<std::uint64_t>(rhs));
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator>=(const UnsignedInteger lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_compare_scalar<true>(rhs, lhs) <= 0)

    return rhs.signed_high() < 0 || (rhs.high == 0 && static_cast<std::uint64_t>(lhs) >= rhs.low);
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator>=(const int128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs >= static_cast<int128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator>=(const detail::builtin_i128 lhs, const int128 rhs) noexcept
{
    return static_cast<int128>(lhs) >= rhs;
}

#endif // BOOST_INT128_HAS_INT128

//=====================================
// Spaceship Operator
//=====================================

#ifdef BOOST_INT128_HAS_SPACESHIP_OPERATOR

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr std::strong_ordering operator<=>(BOOST_INT128_SIZE_ARG(int128) lhs, BOOST_INT128_SIZE_ARG(int128) rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare<true>(lhs, rhs) <=> 0)

    if (lhs < rhs)
    {
        return std::strong_ordering::less;
    }
    else if (lhs == rhs)
    {
        return std::strong_ordering::equivalent;
    }
    else
    {
        return std::strong_ordering::greater;
    }
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR std::strong_ordering operator<=>(const int128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs <=> static_cast<int128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR std::strong_ordering operator<=>(const detail::builtin_i128 lhs, const int128 rhs) noexcept
{
    return static_cast<int128>(lhs) <=> rhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR std::strong_ordering operator<=>(const int128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return lhs <=> static_cast<int128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR std::strong_ordering operator<=>(const detail::builtin_u128 lhs, const int128 rhs) noexcept
{
    return static_cast<int128>(lhs) <=> rhs;
}

#endif // BOOST_INT128_HAS_INT128

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr std::strong_ordering operator<=>(const int128 lhs, const SignedInteger rhs) noexcept
{
    if (lhs < rhs)
    {
        return std::strong_ordering::less;
    }
    else if (lhs == rhs)
    {
        return std::strong_ordering::equivalent;
    }
    else
    {
        return std::strong_ordering::greater;
    }
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr std::strong_ordering operator<=>(const SignedInteger lhs, const int128 rhs) noexcept
{
    if (lhs < rhs)
    {
        return std::strong_ordering::less;
    }
    else if (lhs == rhs)
    {
        return std::strong_ordering::equivalent;
    }
    else
    {
        return std::strong_ordering::greater;
    }
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr std::strong_ordering operator<=>(const int128 lhs, const UnsignedInteger rhs) noexcept
{
    if (lhs < rhs)
    {
        return std::strong_ordering::less;
    }
    else if (lhs == rhs)
    {
        return std::strong_ordering::equivalent;
    }
    else
    {
        return std::strong_ordering::greater;
    }
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr std::strong_ordering operator<=>(const UnsignedInteger lhs, const int128 rhs) noexcept
{
    if (lhs < rhs)
    {
        return std::strong_ordering::less;
    }
    else if (lhs == rhs)
    {
        return std::strong_ordering::equivalent;
    }
    else
    {
        return std::strong_ordering::greater;
    }
}

#endif

//=====================================
// Not Operator
//=====================================

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 operator~(const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_not(rhs))

    return detail::from_bits(~rhs.high, ~rhs.low);
}

//=====================================
// Or Operator
//=====================================

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 operator|(const int128 lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_bitwise<'|'>(lhs, rhs))

    return detail::from_bits(lhs.high | rhs.high, lhs.low | rhs.low);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator|(const int128 lhs, const SignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_bitwise_scalar<'|'>(lhs, rhs))

    return detail::from_bits(lhs.high | (rhs < 0 ? ~UINT64_C(0) : UINT64_C(0)), lhs.low | static_cast<std::uint64_t>(rhs));
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator|(const SignedInteger lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_bitwise_scalar<'|'>(rhs, lhs))

    return detail::from_bits(rhs.high | (lhs < 0 ? ~UINT64_C(0) : UINT64_C(0)), static_cast<std::uint64_t>(lhs) | rhs.low);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator|(const int128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_bitwise_scalar<'|'>(lhs, rhs))

    return detail::from_bits(lhs.high, lhs.low | static_cast<std::uint64_t>(rhs));
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator|(const UnsignedInteger lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_bitwise_scalar<'|'>(rhs, lhs))

    return detail::from_bits(rhs.high, static_cast<std::uint64_t>(lhs) | rhs.low);
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128 operator|(const int128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs | static_cast<int128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128 operator|(const detail::builtin_i128 lhs, const int128 rhs) noexcept
{
    return static_cast<int128>(lhs) | rhs;
}


#endif // BOOST_INT128_HAS_INT128

//=====================================
// Compound OR Operator
//=====================================

template <BOOST_INT128_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128& int128::operator|=(const Integer rhs) noexcept
{
    *this = static_cast<int128>(*this | rhs);
    return *this;
}

BOOST_INT128_HOST_DEVICE constexpr int128& int128::operator|=(const int128 rhs) noexcept
{
    *this = *this | rhs;
    return *this;
}

#ifdef BOOST_INT128_HAS_MSVC_INT128

template <BOOST_INT128_128BIT_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE inline int128& int128::operator|=(const Integer rhs) noexcept
{
    *this = static_cast<int128>(*this | rhs);
    return *this;
}

#endif // BOOST_INT128_HAS_MSVC_INT128

//=====================================
// And Operator
//=====================================

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 operator&(const int128 lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_bitwise<'&'>(lhs, rhs))

    return detail::from_bits(lhs.high & rhs.high, lhs.low & rhs.low);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator&(const int128 lhs, const SignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_bitwise_scalar<'&'>(lhs, rhs))

    return detail::from_bits(lhs.high & (rhs < 0 ? ~UINT64_C(0) : UINT64_C(0)), lhs.low & static_cast<std::uint64_t>(rhs));
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator&(const SignedInteger lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_bitwise_scalar<'&'>(rhs, lhs))

    return detail::from_bits(rhs.high & (lhs < 0 ? ~UINT64_C(0) : UINT64_C(0)), static_cast<std::uint64_t>(lhs) & rhs.low);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator&(const int128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_bitwise_scalar<'&'>(lhs, rhs))

    return {0, lhs.low & static_cast<std::uint64_t>(rhs)};
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator&(const UnsignedInteger lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_bitwise_scalar<'&'>(rhs, lhs))

    return {0, static_cast<std::uint64_t>(lhs) & rhs.low};
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128 operator&(const int128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs & static_cast<int128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128 operator&(const detail::builtin_i128 lhs, const int128 rhs) noexcept
{
    return static_cast<int128>(lhs) & rhs;
}


#endif // BOOST_INT128_HAS_INT128

#ifdef BOOST_INT128_HAS_MSVC_INT128

template <BOOST_INT128_128BIT_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE inline int128& int128::operator&=(const Integer rhs) noexcept
{
    *this = static_cast<int128>(*this & rhs);
    return *this;
}

#endif // BOOST_INT128_HAS_MSVC_INT128

//=====================================
// Compound And Operator
//=====================================

template <BOOST_INT128_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128& int128::operator&=(const Integer rhs) noexcept
{
    *this = static_cast<int128>(*this & rhs);
    return *this;
}

BOOST_INT128_HOST_DEVICE constexpr int128& int128::operator&=(const int128 rhs) noexcept
{
    *this = *this & rhs;
    return *this;
}

//=====================================
// XOR Operator
//=====================================

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 operator^(const int128 lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_bitwise<'^'>(lhs, rhs))

    return detail::from_bits(lhs.high ^ rhs.high, lhs.low ^ rhs.low);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator^(const int128 lhs, const SignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_bitwise_scalar<'^'>(lhs, rhs))

    return detail::from_bits(lhs.high ^ (rhs < 0 ? ~UINT64_C(0) : UINT64_C(0)), lhs.low ^ static_cast<std::uint64_t>(rhs));
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator^(const SignedInteger lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_bitwise_scalar<'^'>(rhs, lhs))

    return detail::from_bits(rhs.high ^ (lhs < 0 ? ~UINT64_C(0) : UINT64_C(0)), static_cast<std::uint64_t>(lhs) ^ rhs.low);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator^(const int128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_bitwise_scalar<'^'>(lhs, rhs))

    return detail::from_bits(lhs.high, lhs.low ^ static_cast<std::uint64_t>(rhs));
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator^(const UnsignedInteger lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_bitwise_scalar<'^'>(rhs, lhs))

    return detail::from_bits(rhs.high, static_cast<std::uint64_t>(lhs) ^ rhs.low);
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128 operator^(const int128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs ^ static_cast<int128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128 operator^(const detail::builtin_i128 lhs, const int128 rhs) noexcept
{
    return static_cast<int128>(lhs) ^ rhs;
}


#endif // BOOST_INT128_HAS_INT128

//=====================================
// Compound XOR Operator
//=====================================

template <BOOST_INT128_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128& int128::operator^=(Integer rhs) noexcept
{
    *this = static_cast<int128>(*this ^ rhs);
    return *this;
}

BOOST_INT128_HOST_DEVICE constexpr int128& int128::operator^=(int128 rhs) noexcept
{
    *this = *this ^ rhs;
    return *this;
}

#ifdef BOOST_INT128_HAS_MSVC_INT128

template <BOOST_INT128_128BIT_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE inline int128& int128::operator^=(const Integer rhs) noexcept
{
    *this = static_cast<int128>(*this ^ rhs);
    return *this;
}

#endif // BOOST_INT128_HAS_MSVC_INT128

//=====================================
// Left Shift Operator
//=====================================

namespace detail {

template <typename Integer>
BOOST_INT128_HOST_DEVICE constexpr int128 default_ls_impl(const int128 lhs, const Integer rhs) noexcept
{
    static_assert(detail::is_any_integer_v<Integer>, "Only builtin types allowed");

    // A shift by a negative amount or by an amount >= 128 (the operand width) is
    // undefined behavior, exactly as for the built-in shift operators. In a
    // constant expression the compiler diagnoses it; at runtime it is unspecified.
    // Emulate SHLD so every 64-bit shift count stays in 0..63 and loops can vectorize.
    const auto words {detail::u128_shl_words(lhs.high, lhs.low, static_cast<std::uint64_t>(rhs))};
    return detail::from_bits(words.high, words.low);
}

template <typename Integer>
BOOST_INT128_HOST_DEVICE int128 intrinsic_ls_impl(const int128 lhs, const Integer rhs) noexcept
{
    // A shift by a negative amount or by an amount >= 128 (the operand width) is
    // undefined behavior, exactly as for the built-in shift operators.
    #if defined(BOOST_INT128_HAS_VECTORIZABLE_SHIFT)

    const auto words {detail::u128_shl_words(lhs.high, lhs.low, static_cast<std::uint64_t>(rhs))};
    return detail::from_bits(words.high, words.low);

    #elif defined(BOOST_INT128_HAS_INT128)

    // Left-shifting a negative builtin_i128 is UB pre-C++20
    #  if defined(__aarch64__)

    #if defined(__GNUC__) && __GNUC__ >= 8
    #  pragma GCC diagnostic push
    #  pragma GCC diagnostic ignored "-Wclass-memaccess"
    #endif

    builtin_u128 value;
    std::memcpy(&value, &lhs, sizeof(builtin_u128));
    const auto res {value << rhs};

    int128 return_value;
    std::memcpy(&return_value, &res, sizeof(int128));
    return return_value;

    #if defined(__GNUC__) && __GNUC__ >= 8
    #  pragma GCC diagnostic pop
    #endif

    #  else

    return int128{static_cast<builtin_u128>(lhs) << rhs};

    #  endif

    #elif defined(_M_AMD64) && !defined(__GNUC__)

    if (rhs >= 64)
    {
        return detail::from_bits(lhs.low << (rhs - 64), 0);
    }
    else
    {
        int128 res;
        res.high = __shiftleft128(lhs.low, lhs.high, static_cast<unsigned char>(rhs));
        res.low = lhs.low << rhs;

        return res;
    }

    #else

    return default_ls_impl(lhs, rhs);

    #endif
}

} // namespace detail

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator<<(const int128 lhs, const Integer rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_shift<true, false>(lhs, rhs))

    #ifndef BOOST_INT128_NO_CONSTEVAL_DETECTION

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        return detail::default_ls_impl(lhs, rhs); // LCOV_EXCL_LINE
    }
    else
    {
        return detail::intrinsic_ls_impl(lhs, rhs);
    }

    #else

    return detail::default_ls_impl(lhs, rhs);

    #endif
}

BOOST_INT128_HOST_DEVICE constexpr int128 operator<<(const int128 lhs, const int128 rhs) noexcept
{
    // Out-of-range counts (negative, >= 128, or with the high word set) are
    // undefined, matching the built-in operators; forward to the scalar overload.
    return lhs << rhs.low;
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR detail::builtin_u128 operator<<(const detail::builtin_u128 lhs, const int128 rhs) noexcept
{
    // Out-of-range counts are undefined, matching the built-in operators.
    return lhs << static_cast<detail::builtin_u128>(rhs.low);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR detail::builtin_i128 operator<<(const detail::builtin_i128 lhs, const int128 rhs) noexcept
{
    // Out-of-range counts are undefined, matching the built-in operators.
    return lhs << static_cast<detail::builtin_u128>(rhs.low);
}

#endif

#ifdef BOOST_INT128_HAS_MSVC_INT128

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128 operator<<(const int128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return lhs << static_cast<std::uint64_t>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128 operator<<(const int128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs << static_cast<std::uint64_t>(rhs);
}

#endif // BOOST_INT128_HAS_MSVC_INT128

// A shift takes its value and its result type from the left operand after integral promotion,
// and only the count from the right, exactly as the builtin does

BOOST_INT128_EXPORT template <typename Integer, std::enable_if_t<detail::is_any_integer_v<Integer> && (sizeof(Integer) * 8 <= 64), bool> = true>
BOOST_INT128_HOST_DEVICE constexpr detail::promoted_t<Integer> operator<<(const Integer lhs, const int128 rhs) noexcept
{
    // Out-of-range counts are undefined, matching the built-in operators.
    // Shifted in the unsigned domain: a negative left operand then gets the C++20
    // result in every language mode instead of undefined behavior before C++20
    using promoted = detail::promoted_t<Integer>;
    return static_cast<promoted>(static_cast<std::make_unsigned_t<promoted>>(static_cast<promoted>(lhs)) << rhs.low);
}

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4804) // Unsafe use of type bool in operation
#endif // _MSC_VER

template <BOOST_INT128_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128& int128::operator<<=(const Integer rhs) noexcept
{
    *this = static_cast<int128>(*this << rhs);
    return *this;
}

BOOST_INT128_HOST_DEVICE constexpr int128& int128::operator<<=(const int128 rhs) noexcept
{
    *this = *this << rhs;
    return *this;
}

#ifdef BOOST_INT128_HAS_MSVC_INT128

template <BOOST_INT128_128BIT_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE inline int128& int128::operator<<=(const Integer rhs) noexcept
{
    *this = static_cast<int128>(*this << rhs);
    return *this;
}

#endif // BOOST_INT128_HAS_MSVC_INT128

#ifdef _MSC_VER
#pragma warning(pop)
#endif // _MSC_VER

//=====================================
// Right Shift Operator
//=====================================

namespace detail {

template <typename Integer>
BOOST_INT128_HOST_DEVICE constexpr int128 default_rs_impl(const int128 lhs, const Integer rhs) noexcept
{
    // A shift by a negative amount or by an amount >= 128 (the operand width) is
    // undefined behavior, exactly as for the built-in shift operators. In a
    // constant expression the compiler diagnoses it; at runtime it is unspecified.
    // Emulate SHRD with sign fill so every 64-bit shift count stays in 0..63.
    const auto words {detail::i128_shr_words(lhs.high, lhs.low, static_cast<std::uint64_t>(rhs))};
    return detail::from_bits(words.high, words.low);
}

template <typename Integer>
BOOST_INT128_HOST_DEVICE int128 intrinsic_rs_impl(const int128 lhs, const Integer rhs) noexcept
{
    // A shift by a negative amount or by an amount >= 128 (the operand width) is
    // undefined behavior, exactly as for the built-in shift operators.
    #if defined(BOOST_INT128_HAS_VECTORIZABLE_SHIFT)

    const auto words {detail::i128_shr_words(lhs.high, lhs.low, static_cast<std::uint64_t>(rhs))};
    return detail::from_bits(words.high, words.low);

    #elif defined(BOOST_INT128_HAS_INT128)

    #  if defined(__aarch64__)

    #if defined(__GNUC__) && __GNUC__ >= 8
    #  pragma GCC diagnostic push
    #  pragma GCC diagnostic ignored "-Wclass-memaccess"
    #endif

    builtin_i128 value;
    std::memcpy(&value, &lhs, sizeof(builtin_i128));
    const auto res {value >> rhs};

    int128 return_value;
    std::memcpy(&return_value, &res, sizeof(int128));
    return return_value;

    #if defined(__GNUC__) && __GNUC__ >= 8
    #  pragma GCC diagnostic pop
    #endif

    #  else

    return static_cast<builtin_i128>(lhs) >> rhs;

    #  endif

    #elif defined(_M_AMD64) && !defined(__GNUC__)

    if (rhs >= 64)
    {
        return detail::from_bits(lhs.signed_high() < 0 ? ~UINT64_C(0) : UINT64_C(0),
                                 static_cast<std::uint64_t>(lhs.signed_high() >> (rhs - 64)));
    }
    else
    {
        int128 res;
        res.low = __shiftright128(lhs.low, lhs.high, static_cast<unsigned char>(rhs));
        res.high = static_cast<std::uint64_t>(lhs.signed_high() >> rhs);

        return res;
    }

    #else

    return default_rs_impl(lhs, rhs);

    #endif
}

} // namespace detail

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator>>(const int128 lhs, const Integer rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_shift<false, true>(lhs, rhs))

    #ifndef BOOST_INT128_NO_CONSTEVAL_DETECTION

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        return detail::default_rs_impl(lhs, rhs); // LCOV_EXCL_LINE
    }
    else
    {
        return detail::intrinsic_rs_impl(lhs, rhs);
    }

    #else

    return detail::default_rs_impl(lhs, rhs);

    #endif
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 operator>>(const int128 lhs, const int128 rhs) noexcept
{
    // Out-of-range counts (negative, >= 128, or with the high word set) are
    // undefined, matching the built-in operators; forward to the scalar overload.
    return lhs >> rhs.low;
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR detail::builtin_u128 operator>>(const detail::builtin_u128 lhs, const int128 rhs) noexcept
{
    // Out-of-range counts are undefined, matching the built-in operators.
    return lhs >> static_cast<detail::builtin_u128>(rhs.low);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR detail::builtin_i128 operator>>(const detail::builtin_i128 lhs, const int128 rhs) noexcept
{
    // Out-of-range counts are undefined, matching the built-in operators.
    return lhs >> static_cast<detail::builtin_u128>(rhs.low);
}

#endif

#ifdef BOOST_INT128_HAS_MSVC_INT128

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128 operator>>(const int128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return lhs >> static_cast<std::uint64_t>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128 operator>>(const int128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs >> static_cast<std::uint64_t>(rhs);
}

#endif // BOOST_INT128_HAS_MSVC_INT128

// A shift takes its value and its result type from the left operand after integral promotion,
// and only the count from the right, exactly as the builtin does

BOOST_INT128_EXPORT template <typename Integer, std::enable_if_t<detail::is_any_integer_v<Integer> && (sizeof(Integer) * 8 <= 64), bool> = true>
BOOST_INT128_HOST_DEVICE constexpr detail::promoted_t<Integer> operator>>(const Integer lhs, const int128 rhs) noexcept
{
    // Out-of-range counts are undefined, matching the built-in operators.
    return static_cast<detail::promoted_t<Integer>>(lhs) >> rhs.low;
}

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4804) // Unsafe use of type bool in operation
#endif // _MSC_VER

template <BOOST_INT128_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128& int128::operator>>=(const Integer rhs) noexcept
{
    *this = static_cast<int128>(*this >> rhs);
    return *this;
}

BOOST_INT128_HOST_DEVICE constexpr int128& int128::operator>>=(const int128 rhs) noexcept
{
    *this = *this >> rhs;
    return *this;
}

#ifdef BOOST_INT128_HAS_MSVC_INT128

template <BOOST_INT128_128BIT_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE inline int128& int128::operator>>=(const Integer rhs) noexcept
{
    *this = static_cast<int128>(*this >> rhs);
    return *this;
}

#endif // BOOST_INT128_HAS_MSVC_INT128

#ifdef _MSC_VER
#pragma warning(pop)
#endif // _MSC_VER

//=====================================
// Increment Operators
//=====================================

BOOST_INT128_HOST_DEVICE constexpr int128& int128::operator++() noexcept
{
    BOOST_INT128_SIZE_RETURN(*this, detail::size_step(*this, false))

    // Branch-free carry: Clang keeps a conditional ++high scalar in loops, while
    // this form vectorizes and still emits add/adc for a single value
    const auto new_low {low + UINT64_C(1)};
    high += static_cast<std::uint64_t>(new_low == UINT64_C(0));
    low = new_low;

    return *this;
}

BOOST_INT128_HOST_DEVICE constexpr int128 int128::operator++(int) noexcept
{
    const auto temp {*this};
    ++(*this);
    return temp;
}

//=====================================
// Decrement Operators
//=====================================

BOOST_INT128_HOST_DEVICE constexpr int128& int128::operator--() noexcept
{
    BOOST_INT128_SIZE_RETURN(*this, detail::size_step(*this, true))

    // Branch-free borrow, matching operator++
    const auto new_low {low - UINT64_C(1)};
    high -= static_cast<std::uint64_t>(low == UINT64_C(0));
    low = new_low;

    return *this;
}

BOOST_INT128_HOST_DEVICE constexpr int128 int128::operator--(int) noexcept
{
    const auto temp {*this};
    --(*this);
    return temp;
}

//=====================================
// Addition Operators
//=====================================

namespace detail {

BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr int128 library_add(const int128 lhs, const int128 rhs) noexcept
{
    const auto new_low {lhs.low + rhs.low};
    const auto new_high {lhs.high +
                                        rhs.high +
                                        static_cast<std::uint64_t>(new_low < lhs.low)};

    return detail::from_bits(new_high, new_low);
}

BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr int128 default_add(const int128 lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_add(lhs, rhs))

    #if defined(BOOST_INT128_HAS_VECTORIZABLE_ADD)

    const auto new_low {lhs.low + rhs.low};
    return detail::from_bits(lhs.high + rhs.high + detail::add_carry_word(lhs.low, rhs.low, new_low), new_low);

    #elif (defined(__x86_64__) || (defined(__aarch64__) && !defined(__APPLE__))) && !defined(_WIN32) && defined(BOOST_INT128_HAS_INT128)

    // Compute in the unsigned domain so that overflow wraps modulo 2^128
    return int128{static_cast<detail::builtin_u128>(lhs) + static_cast<detail::builtin_u128>(rhs)};

    #elif defined(BOOST_INT128_HAS_BUILTIN_ADD_OVERFLOW)

    std::uint64_t result_low {};
    std::uint64_t result_high {};

    result_high = lhs.high + rhs.high + __builtin_add_overflow(lhs.low, rhs.low, &result_low);

    return detail::from_bits(result_high, result_low);

    #elif defined(_M_AMD64) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        return library_add(lhs, rhs); // LCOV_EXCL_LINE
    }
    else
    {
        int128 result {};
        const auto carry {BOOST_INT128_ADD_CARRY(0, lhs.low, rhs.low, &result.low)};
        BOOST_INT128_ADD_CARRY(carry, lhs.high, rhs.high, &result.high);

        return result;
    }

    #else

    return library_add(lhs, rhs);

    #endif
}

template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr int128 default_add(const int128 lhs, const Integer rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_add(lhs, int128{INT64_C(0), static_cast<std::uint64_t>(rhs)}))

    const auto new_low {lhs.low + rhs};
    const auto new_high {lhs.high + static_cast<std::uint64_t>(new_low < lhs.low)};

    return detail::from_bits(new_high, new_low);
}

BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr int128 library_sub(const int128 lhs, const int128 rhs) noexcept
{
    const auto new_low {lhs.low - rhs.low};
    const auto new_high {lhs.high - rhs.high - static_cast<std::uint64_t>(lhs.low < rhs.low)};

    return detail::from_bits(new_high, new_low);
}

BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr int128 default_sub(const int128 lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_sub(lhs, rhs))

    #if defined(BOOST_INT128_HAS_VECTORIZABLE_ADD)

    const auto new_low {lhs.low - rhs.low};
    return detail::from_bits(lhs.high - rhs.high - static_cast<std::uint64_t>(new_low > lhs.low), new_low);

    #elif defined(BOOST_INT128_HAS_BUILTIN_SUB_OVERFLOW) && (!defined(__aarch64__) || defined(__APPLE__) || !defined(BOOST_INT128_HAS_INT128)) && !(defined(__CUDACC__) && defined(BOOST_INT128_ENABLE_CUDA))

    // __builtin_sub_overflow is marked constexpr so we don't need if consteval handling
    std::uint64_t result_low {};
    const auto result_high {lhs.high - rhs.high - static_cast<std::uint64_t>(__builtin_sub_overflow(lhs.low, rhs.low, &result_low))};

    return detail::from_bits(result_high, result_low);

    #elif defined(__aarch64__) && !defined(__APPLE__) && defined(BOOST_INT128_HAS_INT128)

    // Unsigned wrap for consistent two's-complement semantics
    return int128{static_cast<detail::builtin_u128>(lhs) - static_cast<detail::builtin_u128>(rhs)};

    #elif defined(_M_AMD64) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        return library_sub(lhs, rhs); // LCOV_EXCL_LINE
    }
    else
    {
        int128 result {};
        const auto borrow {BOOST_INT128_SUB_BORROW(0, lhs.low, rhs.low, &result.low)};
        BOOST_INT128_SUB_BORROW(borrow, lhs.high, rhs.high, &result.high);

        return result;
    }

    #else

    return library_sub(lhs, rhs);

    #endif
}

template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr int128 default_sub(const int128 lhs, const Integer rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_sub(lhs, int128{INT64_C(0), static_cast<std::uint64_t>(rhs)}))

    const auto new_low {lhs.low - rhs};
    const auto new_high {lhs.high - static_cast<std::uint64_t>(new_low > lhs.low)};
    return detail::from_bits(new_high, new_low);
}

}

// On s390x with multiple different versions of GCC and language standards
// doing addition via subtraction is >10% faster in the benchmarks
#if defined(__s390__) || defined(__s390x__)

BOOST_INT128_HOST_DEVICE constexpr int128 operator+(BOOST_INT128_SIZE_ARG(int128) lhs, BOOST_INT128_SIZE_ARG(int128) rhs) noexcept
{
    return detail::default_sub(lhs, -rhs);
}

#else

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 operator+(BOOST_INT128_SIZE_ARG(int128) lhs, BOOST_INT128_SIZE_ARG(int128) rhs) noexcept
{
    return detail::default_add(lhs, rhs);
}

#endif

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator+(const int128 lhs, const UnsignedInteger rhs) noexcept
{
    return detail::default_add(lhs, rhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator+(const UnsignedInteger lhs, const int128 rhs) noexcept
{
    return detail::default_add(rhs, lhs);
}

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4146) // Unary minus applied to unsigned type
#endif

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator+(const int128 lhs, const SignedInteger rhs) noexcept
{
    // Negate in the unsigned domain so INT64_MIN does not overflow (UBSAN)
    return rhs < 0 ? detail::default_sub(lhs, -static_cast<std::uint64_t>(rhs)) :
                     detail::default_add(lhs, static_cast<std::uint64_t>(rhs));
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator+(const SignedInteger lhs, const int128 rhs) noexcept
{
    return lhs < 0 ? detail::default_sub(rhs, -static_cast<std::uint64_t>(lhs)) :
                     detail::default_add(rhs, static_cast<std::uint64_t>(lhs));
}

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128 operator+(const int128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return detail::default_add(lhs, static_cast<int128>(rhs));
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128 operator+(const detail::builtin_i128 lhs, const int128 rhs) noexcept
{
    return detail::default_add(rhs, static_cast<int128>(lhs));
}

#endif // BOOST_INT128_HAS_INT128

template <BOOST_INT128_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128& int128::operator+=(const Integer rhs) noexcept
{
    *this = static_cast<int128>(*this + rhs);
    return *this;
}

BOOST_INT128_HOST_DEVICE constexpr int128& int128::operator+=(const int128 rhs) noexcept
{
    *this = *this + rhs;
    return *this;
}

#ifdef BOOST_INT128_HAS_MSVC_INT128

template <BOOST_INT128_128BIT_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE inline int128& int128::operator+=(const Integer rhs) noexcept
{
    *this = static_cast<int128>(*this + rhs);
    return *this;
}

#endif // BOOST_INT128_HAS_MSVC_INT128

//=====================================
// Subtraction Operators
//=====================================

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 operator-(BOOST_INT128_SIZE_ARG(int128) lhs, BOOST_INT128_SIZE_ARG(int128) rhs) noexcept
{
    return detail::default_sub(lhs, rhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator-(const int128 lhs, const UnsignedInteger rhs) noexcept
{
    return detail::default_sub(lhs, rhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator-(const UnsignedInteger lhs, const int128 rhs) noexcept
{
    return detail::default_add(-rhs, lhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator-(const int128 lhs, const SignedInteger rhs) noexcept
{
    return detail::default_sub(lhs, static_cast<int128>(rhs));
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator-(const SignedInteger lhs, const int128 rhs) noexcept
{
    return detail::default_sub(static_cast<int128>(lhs), rhs);
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128 operator-(const int128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs - static_cast<int128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128 operator-(const detail::builtin_i128 lhs, const int128 rhs) noexcept
{
    return static_cast<int128>(lhs) - rhs;
}

#endif

template <BOOST_INT128_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128& int128::operator-=(const Integer rhs) noexcept
{
    *this = static_cast<int128>(*this - rhs);
    return *this;
}

BOOST_INT128_HOST_DEVICE constexpr int128& int128::operator-=(const int128 rhs) noexcept
{
    *this = *this - rhs;
    return *this;
}

#ifdef BOOST_INT128_HAS_MSVC_INT128

template <BOOST_INT128_128BIT_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE inline int128& int128::operator-=(const Integer rhs) noexcept
{
    *this = static_cast<int128>(*this - rhs);
    return *this;
}

#endif // BOOST_INT128_HAS_MSVC_INT128

//=====================================
// Absolute Value function
//=====================================

// Branch-free two's complement absolute value: (x ^ mask) - mask, where mask is all
// ones for a negative value and zero otherwise. abs(min()) is min(), which matches the
// behavior of the builtin signed integer types.
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 abs(const int128 value) noexcept
{
    BOOST_INT128_SIZE_RETURN(value, detail::size_abs(value))

    const auto sign_word {static_cast<std::uint64_t>(value.signed_high() >> 63)};
    const auto mask {detail::from_bits(sign_word, sign_word)};

    return (value ^ mask) - mask;
}

//=====================================
// Multiplication Operators
//=====================================

namespace detail {

BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr int128 default_mul(const int128 lhs, const std::uint64_t rhs) noexcept
{
    #if defined(BOOST_INT128_HAS_INT128) && !defined(__s390__) && !defined(__s390x__)
    
    return int128{static_cast<detail::builtin_u128>(lhs) * static_cast<detail::builtin_u128>(rhs)};

    #else

    return low_word_mul<int128>(lhs, rhs);

    #endif
}

BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr int128 default_mul(const int128 lhs, const std::uint32_t rhs) noexcept
{
    return default_mul(lhs, static_cast<std::uint64_t>(rhs));
}

#if defined(_M_AMD64) && !defined(__GNUC__)

BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE int128 msvc_amd64_mul(const int128 lhs, const int128 rhs) noexcept
{
    int128 result {};
    result.low = _umul128(lhs.low, rhs.low, &result.high);
    result.high += lhs.low * rhs.high;
    result.high += lhs.high * rhs.low;

    return result;
}

#endif

BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr int128 default_mul(const int128 lhs, const int128 rhs) noexcept
{
    #if ((defined(__aarch64__) && defined(__APPLE__)) || defined(__x86_64__) || defined(__PPC__) || defined(__powerpc__)) && defined(__GNUC__) && !defined(__clang__) && defined(BOOST_INT128_HAS_INT128)

    #  if !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        return low_word_mul<int128>(lhs, rhs);
    }
    else
    {
        #pragma GCC diagnostic push
        #pragma GCC diagnostic ignored "-Wclass-memaccess"

        detail::builtin_u128 new_lhs {};
        detail::builtin_u128 new_rhs {};

        std::memcpy(&new_lhs, &lhs, sizeof(detail::builtin_u128));
        std::memcpy(&new_rhs, &rhs, sizeof(detail::builtin_u128));

        const auto res {new_lhs * new_rhs};
        int128 library_res {};

        std::memcpy(&library_res, &res, sizeof(detail::builtin_u128));

        return library_res;

        #pragma GCC diagnostic pop
    }

    #  elif defined(BOOST_INT128_HAS_INT128)

    // Unsigned wrap for consistent two's-complement semantics
    return int128{static_cast<detail::builtin_u128>(lhs) * static_cast<detail::builtin_u128>(rhs)};

    #  else

    return low_word_mul<int128>(lhs, rhs);

    #  endif

    #elif defined(__aarch64__) && defined(BOOST_INT128_HAS_INT128)

    return int128{static_cast<detail::builtin_u128>(lhs) * static_cast<detail::builtin_u128>(rhs)};

    #elif defined(_M_AMD64) && !defined(__GNUC__) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(rhs))
    {
        return low_word_mul<int128>(lhs, rhs); // LCOV_EXCL_LINE
    }
    else
    {
        return msvc_amd64_mul(lhs, rhs);
    }

    #elif defined(BOOST_INT128_HAS_INT128) && !defined(__s390__) && !defined(__s390x__)

    // Multiply in the unsigned domain to avoid signed-overflow UB, then reinterpret the bits.
    return int128{static_cast<detail::builtin_u128>(lhs) * static_cast<detail::builtin_u128>(rhs)};

    #else

    return low_word_mul<int128>(lhs, rhs);

    #endif
}

} // namespace detail

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 operator*(BOOST_INT128_SIZE_ARG(int128) lhs, BOOST_INT128_SIZE_ARG(int128) rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_mul(lhs, rhs))

    return detail::default_mul(lhs, rhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator*(const int128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_mul_scalar(lhs, rhs))

    using local_eval_type = detail::evaluation_type_t<UnsignedInteger>;
    return detail::default_mul(lhs, static_cast<local_eval_type>(rhs));
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator*(const UnsignedInteger lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_mul_scalar(rhs, lhs))

    using local_eval_type = detail::evaluation_type_t<UnsignedInteger>;
    return detail::default_mul(rhs, static_cast<local_eval_type>(lhs));
}

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4146) // Unary minus applied to unsigned
#endif

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator*(const int128 lhs, const SignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_mul_scalar(lhs, rhs))

    return rhs < 0 ? -detail::default_mul(lhs, -static_cast<std::uint64_t>(rhs)) :
                      detail::default_mul(lhs, static_cast<std::uint64_t>(rhs));
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator*(const SignedInteger lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_mul_scalar(rhs, lhs))

    return lhs < 0 ? -detail::default_mul(rhs, -static_cast<std::uint64_t>(lhs)) :
                      detail::default_mul(rhs, static_cast<std::uint64_t>(lhs));
}

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128 operator*(const int128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return detail::default_mul(lhs, static_cast<int128>(rhs));
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128 operator*(const detail::builtin_i128 lhs, const int128 rhs) noexcept
{
    return detail::default_mul(rhs, static_cast<int128>(lhs));
}

#endif // BOOST_INT128_HAS_INT128

template <BOOST_INT128_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128& int128::operator*=(const Integer rhs) noexcept
{
    *this = static_cast<int128>(*this * rhs);
    return *this;
}

BOOST_INT128_HOST_DEVICE constexpr int128& int128::operator*=(const int128 rhs) noexcept
{
    *this = *this * rhs;
    return *this;
}

#ifdef BOOST_INT128_HAS_MSVC_INT128

template <BOOST_INT128_128BIT_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE inline int128& int128::operator*=(const Integer rhs) noexcept
{
    *this = static_cast<int128>(*this * rhs);
    return *this;
}

#endif // BOOST_INT128_HAS_MSVC_INT128

//=====================================
// Division Operator
//=====================================

#if defined(__clang__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wassume"
#endif

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 operator/(BOOST_INT128_SIZE_ARG(int128) lhs, BOOST_INT128_SIZE_ARG(int128) rhs) noexcept
{
    if (BOOST_INT128_UNLIKELY(rhs == 0))
    {
        // Division or remainder by zero is undefined behavior for the builtin __int128 types (a hardware trap). We match that: marking it unreachable keeps codegen branch-free and vectorizable.
        BOOST_INT128_UNREACHABLE;
    }

    BOOST_INT128_SIZE_RETURN(lhs, detail::size_div<true>(lhs, rhs))

    constexpr int128 min_val {INT64_MIN, 0};
    const auto abs_lhs {abs(lhs)};
    const auto abs_rhs {abs(rhs)};

    if (lhs != min_val && abs_lhs < abs_rhs)
    {
        return {0,0};
    }

    const auto negative_res {(lhs.signed_high() < 0) != (rhs.signed_high() < 0)};

    // Narrow fast path: when the divisor magnitude fits in 64 bits, divide the magnitudes with
    // the hardware-accelerated one_word_div and reapply the sign. This reuses the abs values
    // computed above and beats native signed division (the out-of-line __divti3) for this case.
    if (abs_rhs.high == 0)
    {
        int128 quotient {};

        if (abs_lhs.high == 0)
        {
            quotient = {0, abs_lhs.low / abs_rhs.low};
        }
        else
        {
            detail::one_word_div(abs_lhs, abs_rhs.low, quotient);
        }

        return negative_res ? -quotient : quotient;
    }

    #if defined(BOOST_INT128_HAS_INT128)

    return static_cast<int128>(static_cast<detail::builtin_i128>(lhs) / static_cast<detail::builtin_i128>(rhs));

    #else

    const auto quotient {detail::knuth_div(abs_lhs, abs_rhs)};
    return negative_res ? -quotient : quotient;

    #endif
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator/(const int128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, lhs / static_cast<int128>(rhs))

    using eval_type = detail::evaluation_type_t<UnsignedInteger>;

    if (BOOST_INT128_UNLIKELY(rhs == 0))
    {
        // Division or remainder by zero is undefined behavior for the builtin __int128 types (a hardware trap). We match that: marking it unreachable keeps codegen branch-free and vectorizable.
        BOOST_INT128_UNREACHABLE;
    }

    const auto abs_lhs {abs(lhs)};

    int128 quotient {};
    detail::one_word_div(abs_lhs, static_cast<eval_type>(rhs), quotient);
    return lhs < 0 ? -quotient : quotient;
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator/(const UnsignedInteger lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, static_cast<int128>(lhs) / rhs)

    if (BOOST_INT128_UNLIKELY(rhs == 0))
    {
        // Division or remainder by zero is undefined behavior for the builtin __int128 types (a hardware trap). We match that: marking it unreachable keeps codegen branch-free and vectorizable.
        BOOST_INT128_UNREACHABLE;
    }

    if (rhs.high != 0 && rhs.high != ~UINT64_C(0))
    {
        return {0,0};
    }
    else
    {
        auto abs_rhs {abs(rhs)};
        // rhs == -2^64 has |rhs| greater than any 64-bit lhs, so the quotient is 0 (also avoids /0)
        if (abs_rhs.high != 0)
        {
            return {0, 0};
        }
        const auto res {static_cast<std::uint64_t>(lhs) / abs_rhs.low};
        const int128 result {0, res};
        return rhs < 0 ? -result : result;
    }
}

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4146) // Unary minus applied to unsigned type
#endif

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator/(const int128 lhs, const SignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, lhs / static_cast<int128>(rhs))

    using eval_type = detail::evaluation_type_t<SignedInteger>;

    if (BOOST_INT128_UNLIKELY(rhs == 0))
    {
        // Division or remainder by zero is undefined behavior for the builtin __int128 types (a hardware trap). We match that: marking it unreachable keeps codegen branch-free and vectorizable.
        BOOST_INT128_UNREACHABLE;
    }

    int128 quotient {};

    constexpr int128 min_val {INT64_MIN, 0};
    const auto negative_res {static_cast<bool>((lhs.signed_high() < 0) ^ (rhs < 0))};
    // Negate in the unsigned domain so INT64_MIN does not overflow (UBSAN)
    const auto abs_rhs {rhs < 0 ? -static_cast<eval_type>(rhs) : static_cast<eval_type>(rhs)};
    const auto abs_lhs {abs(lhs)};

    if (lhs != min_val && abs_lhs < abs_rhs)
    {
        return {0, 0};
    }

    detail::one_word_div(abs_lhs, abs_rhs, quotient);

    return negative_res ? -quotient : quotient;
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator/(const SignedInteger lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, static_cast<int128>(lhs) / rhs)

    if (BOOST_INT128_UNLIKELY(rhs == 0))
    {
        // Division or remainder by zero is undefined behavior for the builtin __int128 types (a hardware trap). We match that: marking it unreachable keeps codegen branch-free and vectorizable.
        BOOST_INT128_UNREACHABLE;
    }

    if (rhs.high != 0 && rhs.high != ~UINT64_C(0))
    {
        return {0,0};
    }
    else
    {
        const auto negative_res {static_cast<bool>((rhs.signed_high() < 0) ^ (lhs < 0))};
        const auto abs_rhs {abs(rhs)};
        // rhs == -2^64 has |rhs| greater than any 64-bit lhs, so the quotient is 0 (also avoids /0)
        if (abs_rhs.high != 0)
        {
            return {0, 0};
        }
        // Negate in the unsigned domain so INT64_MIN does not overflow (UBSAN)
        const auto abs_lhs {lhs < 0 ? -static_cast<std::uint64_t>(lhs) : static_cast<std::uint64_t>(lhs)};
        const int128 res {0, abs_lhs / abs_rhs.low};

        return negative_res ? -res : res;
    }
}

#if defined(__clang__)
#  pragma clang diagnostic pop
#endif

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128 operator/(const int128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return static_cast<int128>(static_cast<detail::builtin_i128>(lhs) / rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128 operator/(const detail::builtin_i128 lhs, const int128 rhs) noexcept
{
    return static_cast<int128>(lhs / static_cast<detail::builtin_i128>(rhs));
}

#elif defined(BOOST_INT128_HAS_MSVC_INT128)


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE inline int128 operator/(const int128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs / static_cast<int128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE inline int128 operator/(const detail::builtin_i128 lhs, const int128 rhs) noexcept
{
    return static_cast<int128>(lhs) / rhs;
}

#endif // BOOST_INT128_HAS_INT128

template <BOOST_INT128_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128& int128::operator/=(const Integer rhs) noexcept
{
    *this = static_cast<int128>(*this / rhs);
    return *this;
}

BOOST_INT128_HOST_DEVICE constexpr int128& int128::operator/=(const int128 rhs) noexcept
{
    *this = *this / rhs;
    return *this;
}

#ifdef BOOST_INT128_HAS_MSVC_INT128

template <BOOST_INT128_128BIT_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE inline int128& int128::operator/=(const Integer rhs) noexcept
{
    *this = static_cast<int128>(*this / rhs);
    return *this;
}

#endif // BOOST_INT128_HAS_MSVC_INT128

#if defined(__clang__)
#  pragma clang diagnostic pop
#elif defined(__GNUC__)
#  pragma GCC diagnostic pop
#endif

//=====================================
// Modulo Operator
//=====================================

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator%(int128 lhs, UnsignedInteger rhs) noexcept;

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator%(UnsignedInteger lhs, int128 rhs) noexcept;

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator%(int128 lhs, SignedInteger rhs) noexcept;

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator%(SignedInteger lhs, int128 rhs) noexcept;

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 operator%(BOOST_INT128_SIZE_ARG(int128) lhs, BOOST_INT128_SIZE_ARG(int128) rhs) noexcept;

template <BOOST_INT128_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator%(const int128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, lhs % static_cast<int128>(rhs))

    using eval_type = detail::evaluation_type_t<UnsignedInteger>;

    if (BOOST_INT128_UNLIKELY(rhs == 0))
    {
        // Division or remainder by zero is undefined behavior for the builtin __int128 types (a hardware trap). We match that: marking it unreachable keeps codegen branch-free and vectorizable.
        BOOST_INT128_UNREACHABLE;
    }

    int128 quotient {};
    int128 remainder {};

    const auto abs_lhs {abs(lhs)};

    detail::one_word_div(abs_lhs, static_cast<eval_type>(rhs), quotient, remainder);

    return lhs < 0 ? -remainder : remainder;
}

template <BOOST_INT128_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator%(const UnsignedInteger lhs, const int128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, static_cast<int128>(lhs) % rhs)

    using eval_type = detail::evaluation_type_t<UnsignedInteger>;

    if (BOOST_INT128_UNLIKELY(rhs == 0))
    {
        // Division or remainder by zero is undefined behavior for the builtin __int128 types (a hardware trap). We match that: marking it unreachable keeps codegen branch-free and vectorizable.
        BOOST_INT128_UNREACHABLE;
    }

    const auto abs_rhs {abs(rhs)};

    // abs(INT128_MIN) wraps back to INT128_MIN itself
    if (abs_rhs.high != 0 || abs_rhs > lhs)
    {
        return lhs;
    }

    const int128 remainder {0, static_cast<eval_type>(lhs) % abs_rhs.low};

    return remainder;
}

template <BOOST_INT128_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator%(const int128 lhs, const SignedInteger rhs) noexcept
{
    return lhs % static_cast<int128>(rhs);
}

template <BOOST_INT128_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128 operator%(const SignedInteger lhs, const int128 rhs) noexcept
{
    return static_cast<int128>(lhs) % rhs;
}

BOOST_INT128_HOST_DEVICE constexpr int128 operator%(BOOST_INT128_SIZE_ARG(int128) lhs, BOOST_INT128_SIZE_ARG(int128) rhs) noexcept
{
    if (rhs == 0)
    {
        // Division or remainder by zero is undefined behavior for the builtin __int128 types (a hardware trap). We match that: marking it unreachable keeps codegen branch-free and vectorizable.
        BOOST_INT128_UNREACHABLE;
    }

    BOOST_INT128_SIZE_RETURN(lhs, detail::size_mod<true>(lhs, rhs))

    constexpr int128 min_val {INT64_MIN, 0};
    const auto abs_lhs {abs(lhs)};
    const auto abs_rhs {abs(rhs)};

    if (lhs != min_val && rhs != min_val && abs_rhs > abs_lhs)
    {
        return lhs;
    }

    const auto is_neg {lhs < 0};

    // Narrow fast path: when the divisor magnitude fits in 64 bits, take the remainder of the
    // magnitudes with the hardware-accelerated one_word_div and reapply the dividend's sign.
    if (abs_rhs.high == 0)
    {
        int128 remainder {};

        if (abs_lhs.high == 0)
        {
            remainder = int128{0, abs_lhs.low % abs_rhs.low};
        }
        else
        {
            int128 quotient {};
            detail::one_word_div(abs_lhs, abs_rhs.low, quotient, remainder);
        }

        return is_neg ? -remainder : remainder;
    }

    #if defined(BOOST_INT128_HAS_INT128)

    return static_cast<int128>(static_cast<detail::builtin_i128>(lhs) % static_cast<detail::builtin_i128>(rhs));

    #else

    int128 remainder {};
    detail::knuth_div(abs_lhs, abs_rhs, remainder);
    return is_neg ? -remainder : remainder;

    #endif
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128 operator%(const int128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return static_cast<detail::builtin_i128>(lhs) % rhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR int128 operator%(const detail::builtin_i128 lhs, const int128 rhs) noexcept
{
    return lhs % static_cast<detail::builtin_i128>(rhs);
}


#elif defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE inline int128 operator%(const int128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs % static_cast<int128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE inline int128 operator%(const detail::builtin_i128 lhs, const int128 rhs) noexcept
{
    return static_cast<int128>(lhs) % rhs;
}


#endif // BOOST_INT128_HAS_INT128

template <BOOST_INT128_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr int128& int128::operator%=(const Integer rhs) noexcept
{
    *this = static_cast<int128>(*this % rhs);
    return *this;
}

BOOST_INT128_HOST_DEVICE constexpr int128& int128::operator%=(const int128 rhs) noexcept
{
    *this = *this % rhs;
    return *this;
}

#ifdef BOOST_INT128_HAS_MSVC_INT128

template <BOOST_INT128_128BIT_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE inline int128& int128::operator%=(const Integer rhs) noexcept
{
    *this = static_cast<int128>(*this % rhs);
    return *this;
}

#endif // BOOST_INT128_HAS_MSVC_INT128

//=====================================
// Built-in Integer Compound Assignment
//=====================================

// Compound assignment with a built-in integer on the left.
// The builtin applies the operation to the common type of the two operands and converts
// the result back to the type of the left operand, so each of these is the binary operator
// above followed by that conversion, which matches what the builtin 128-bit integer does.
// detail/traits.hpp defines which types Integer may be

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4804) // Unsafe use of type bool in operation
#endif

#define BOOST_INT128_DETAIL_I128_INTEGER_COMPOUND_OP(op, compound_op)                                         \
    BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>                                     \
    BOOST_INT128_HOST_DEVICE constexpr Integer& operator compound_op(Integer& lhs, const int128 rhs) noexcept \
    {                                                                                                         \
        lhs = static_cast<Integer>(lhs op rhs);                                                               \
        return lhs;                                                                                           \
    }

BOOST_INT128_DETAIL_I128_INTEGER_COMPOUND_OP(|, |=)
BOOST_INT128_DETAIL_I128_INTEGER_COMPOUND_OP(&, &=)
BOOST_INT128_DETAIL_I128_INTEGER_COMPOUND_OP(^, ^=)
BOOST_INT128_DETAIL_I128_INTEGER_COMPOUND_OP(+, +=)
BOOST_INT128_DETAIL_I128_INTEGER_COMPOUND_OP(-, -=)
BOOST_INT128_DETAIL_I128_INTEGER_COMPOUND_OP(*, *=)
BOOST_INT128_DETAIL_I128_INTEGER_COMPOUND_OP(/, /=)
BOOST_INT128_DETAIL_I128_INTEGER_COMPOUND_OP(%, %=)

// The shifts take the value from the left operand alone, so only the count comes from rhs
BOOST_INT128_DETAIL_I128_INTEGER_COMPOUND_OP(<<, <<=)
BOOST_INT128_DETAIL_I128_INTEGER_COMPOUND_OP(>>, >>=)

#undef BOOST_INT128_DETAIL_I128_INTEGER_COMPOUND_OP

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

//=====================================
// Floating Point Operators
//=====================================

// The usual arithmetic conversions convert the integer operand to the floating point type
// before the operation is applied, so each of these computes exactly what the builtin
// 128-bit integer computes for the same expression.
// detail/traits.hpp defines which types Float may be

#ifdef __GNUC__
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wfloat-equal"
#endif

#define BOOST_INT128_DETAIL_I128_FLOAT_BINARY_OP(op, return_type)                                       \
    BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>                         \
    BOOST_INT128_HOST_DEVICE constexpr return_type operator op(const int128 lhs, const Float rhs) noexcept \
    {                                                                                                    \
        return static_cast<Float>(lhs) op rhs;                                                           \
    }                                                                                                    \
                                                                                                         \
    BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>                         \
    BOOST_INT128_HOST_DEVICE constexpr return_type operator op(const Float lhs, const int128 rhs) noexcept \
    {                                                                                                    \
        return lhs op static_cast<Float>(rhs);                                                           \
    }

BOOST_INT128_DETAIL_I128_FLOAT_BINARY_OP(+, Float)
BOOST_INT128_DETAIL_I128_FLOAT_BINARY_OP(-, Float)
BOOST_INT128_DETAIL_I128_FLOAT_BINARY_OP(*, Float)
BOOST_INT128_DETAIL_I128_FLOAT_BINARY_OP(/, Float)

BOOST_INT128_DETAIL_I128_FLOAT_BINARY_OP(==, bool)
BOOST_INT128_DETAIL_I128_FLOAT_BINARY_OP(!=, bool)
BOOST_INT128_DETAIL_I128_FLOAT_BINARY_OP(<, bool)
BOOST_INT128_DETAIL_I128_FLOAT_BINARY_OP(<=, bool)
BOOST_INT128_DETAIL_I128_FLOAT_BINARY_OP(>, bool)
BOOST_INT128_DETAIL_I128_FLOAT_BINARY_OP(>=, bool)

// Mixing an integer and a floating point type yields a partial ordering because of NaN
#ifdef BOOST_INT128_HAS_SPACESHIP_OPERATOR

BOOST_INT128_DETAIL_I128_FLOAT_BINARY_OP(<=>, std::partial_ordering)

#endif // BOOST_INT128_HAS_SPACESHIP_OPERATOR

#undef BOOST_INT128_DETAIL_I128_FLOAT_BINARY_OP

// Compound assignment converts the result back to int128, truncating toward zero.
// A result that is NaN or outside the range of the type saturates as the floating point
// constructor does, rather than being undefined as it is for the builtin

#define BOOST_INT128_DETAIL_I128_FLOAT_COMPOUND_OP(op, compound_op)                                     \
    template <BOOST_INT128_FLOATING_POINT_CONCEPT>                                                       \
    BOOST_INT128_HOST_DEVICE constexpr int128& int128::operator compound_op(const Float rhs) noexcept     \
    {                                                                                                    \
        *this = static_cast<int128>(static_cast<Float>(*this) op rhs);                                    \
        return *this;                                                                                     \
    }                                                                                                    \
                                                                                                         \
    BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>                         \
    BOOST_INT128_HOST_DEVICE constexpr Float& operator compound_op(Float& lhs, const int128 rhs) noexcept  \
    {                                                                                                    \
        lhs compound_op static_cast<Float>(rhs);                                                          \
        return lhs;                                                                                       \
    }

BOOST_INT128_DETAIL_I128_FLOAT_COMPOUND_OP(+, +=)
BOOST_INT128_DETAIL_I128_FLOAT_COMPOUND_OP(-, -=)
BOOST_INT128_DETAIL_I128_FLOAT_COMPOUND_OP(*, *=)
BOOST_INT128_DETAIL_I128_FLOAT_COMPOUND_OP(/, /=)

#undef BOOST_INT128_DETAIL_I128_FLOAT_COMPOUND_OP

#ifdef __GNUC__
#  pragma GCC diagnostic pop
#endif

// The builtin allows no floating point operand for the modulo, bitwise and shift operators.
// Deleting them keeps that a compile error here, rather than letting the implicit floating
// point constructor silently truncate the operand

#define BOOST_INT128_DETAIL_I128_FLOAT_DELETED_OP(op)                                                   \
    BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>                         \
    BOOST_INT128_HOST_DEVICE int128 operator op(int128 lhs, Float rhs) = delete;                          \
                                                                                                         \
    BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>                         \
    BOOST_INT128_HOST_DEVICE int128 operator op(Float lhs, int128 rhs) = delete;

BOOST_INT128_DETAIL_I128_FLOAT_DELETED_OP(%)
BOOST_INT128_DETAIL_I128_FLOAT_DELETED_OP(&)
BOOST_INT128_DETAIL_I128_FLOAT_DELETED_OP(|)
BOOST_INT128_DETAIL_I128_FLOAT_DELETED_OP(^)
BOOST_INT128_DETAIL_I128_FLOAT_DELETED_OP(<<)
BOOST_INT128_DETAIL_I128_FLOAT_DELETED_OP(>>)

#undef BOOST_INT128_DETAIL_I128_FLOAT_DELETED_OP

namespace detail {

template <bool>
class numeric_limits_impl_i128
{
public:

        // Member constants
    static constexpr bool is_specialized = true;
    static constexpr bool is_signed = true;
    static constexpr bool is_integer = true;
    static constexpr bool is_exact = true;
    static constexpr bool has_infinity = false;
    static constexpr bool has_quiet_NaN = false;
    static constexpr bool has_signaling_NaN = false;

    // C++23 deprecated the following two members
    #if defined(__GNUC__) && __cplusplus > 202002L
    #  pragma GCC diagnostic push
    #  pragma GCC diagnostic ignored "-Wdeprecated-declarations"
    #elif defined(_MSC_VER)
    #  pragma warning(push)
    #  pragma warning(disable:4996)
    #endif

    static constexpr std::float_denorm_style has_denorm = std::denorm_absent;
    static constexpr bool has_denorm_loss = false;

    #if defined(__GNUC__) && __cplusplus > 202002L
    #  pragma GCC diagnostic pop
    #elif defined(_MSC_VER)
    #  pragma warning(pop)
    #endif

    static constexpr std::float_round_style round_style = std::round_toward_zero;
    static constexpr bool is_iec559 = false;
    static constexpr bool is_bounded = true;
    static constexpr bool is_modulo = true;
    static constexpr int digits = 127;
    static constexpr int digits10 = 38;
    static constexpr int max_digits10 = 0;
    static constexpr int radix = 2;
    static constexpr int min_exponent = 0;
    static constexpr int min_exponent10 = 0;
    static constexpr int max_exponent = 0;
    static constexpr int max_exponent10 = 0;
    static constexpr bool traps = std::numeric_limits<std::uint64_t>::traps;
    static constexpr bool tinyness_before = false;

    // Member functions
    BOOST_INT128_HOST_DEVICE static constexpr auto (min)        () -> boost::int128::int128 { return {INT64_MIN, 0}; }
    BOOST_INT128_HOST_DEVICE static constexpr auto lowest       () -> boost::int128::int128 { return {INT64_MIN, 0}; }
    BOOST_INT128_HOST_DEVICE static constexpr auto (max)        () -> boost::int128::int128 { return {INT64_MAX, UINT64_MAX}; }
    BOOST_INT128_HOST_DEVICE static constexpr auto epsilon      () -> boost::int128::int128 { return {0, 0}; }
    BOOST_INT128_HOST_DEVICE static constexpr auto round_error  () -> boost::int128::int128 { return {0, 0}; }
    BOOST_INT128_HOST_DEVICE static constexpr auto infinity     () -> boost::int128::int128 { return {0, 0}; }
    BOOST_INT128_HOST_DEVICE static constexpr auto quiet_NaN    () -> boost::int128::int128 { return {0, 0}; }
    BOOST_INT128_HOST_DEVICE static constexpr auto signaling_NaN() -> boost::int128::int128 { return {0, 0}; }
    BOOST_INT128_HOST_DEVICE static constexpr auto denorm_min   () -> boost::int128::int128 { return {0, 0}; }
};

#if !defined(__cpp_inline_variables) || __cpp_inline_variables < 201606L

template <bool b> constexpr bool numeric_limits_impl_i128<b>::is_specialized;
template <bool b> constexpr bool numeric_limits_impl_i128<b>::is_signed;
template <bool b> constexpr bool numeric_limits_impl_i128<b>::is_integer;
template <bool b> constexpr bool numeric_limits_impl_i128<b>::is_exact;
template <bool b> constexpr bool numeric_limits_impl_i128<b>::has_infinity;
template <bool b> constexpr bool numeric_limits_impl_i128<b>::has_quiet_NaN;
template <bool b> constexpr bool numeric_limits_impl_i128<b>::has_signaling_NaN;

// These members were deprecated in C++23; suppress the deprecation warning rather
// than dropping the definitions.
#if defined(__GNUC__) && __cplusplus > 202002L
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#elif defined(_MSC_VER)
#  pragma warning(push)
#  pragma warning(disable:4996)
#endif

template <bool b> constexpr std::float_denorm_style numeric_limits_impl_i128<b>::has_denorm;
template <bool b> constexpr bool numeric_limits_impl_i128<b>::has_denorm_loss;

#if defined(__GNUC__) && __cplusplus > 202002L
#  pragma GCC diagnostic pop
#elif defined(_MSC_VER)
#  pragma warning(pop)
#endif

template <bool b> constexpr std::float_round_style numeric_limits_impl_i128<b>::round_style;
template <bool b> constexpr bool numeric_limits_impl_i128<b>::is_iec559;
template <bool b> constexpr bool numeric_limits_impl_i128<b>::is_bounded;
template <bool b> constexpr bool numeric_limits_impl_i128<b>::is_modulo;
template <bool b> constexpr int numeric_limits_impl_i128<b>::digits;
template <bool b> constexpr int numeric_limits_impl_i128<b>::digits10;
template <bool b> constexpr int numeric_limits_impl_i128<b>::max_digits10;
template <bool b> constexpr int numeric_limits_impl_i128<b>::radix;
template <bool b> constexpr int numeric_limits_impl_i128<b>::min_exponent;
template <bool b> constexpr int numeric_limits_impl_i128<b>::min_exponent10;
template <bool b> constexpr int numeric_limits_impl_i128<b>::max_exponent;
template <bool b> constexpr int numeric_limits_impl_i128<b>::max_exponent10;
template <bool b> constexpr bool numeric_limits_impl_i128<b>::traps;
template <bool b> constexpr bool numeric_limits_impl_i128<b>::tinyness_before;

#endif // !defined(__cpp_inline_variables) || __cpp_inline_variables < 201606L

} // namespace detail

} // namespace int128
} // namespace boost

namespace std {

#ifdef __clang__
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wmismatched-tags"
#endif

template <>
class numeric_limits<boost::int128::int128> :
    public boost::int128::detail::numeric_limits_impl_i128<true> {};

#ifdef __clang__
#  pragma clang diagnostic pop
#endif

} // namespace std

#endif // BOOST_INT128_DETAIL_INT128_HPP
// ===== END boost/int128/detail/int128_imp.hpp =====
// ===== BEGIN boost/int128/detail/uint128_imp.hpp =====
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_DETAIL_UINT128_IMP_HPP
#define BOOST_INT128_DETAIL_UINT128_IMP_HPP

// [amalgamate] skipped duplicate include of boost/int128/detail/fwd.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/config.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/traits.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/constants.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/clz.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/common_add.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/common_shift.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/common_mul.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/common_div.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/size_cores.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/float_conversion.hpp

#ifndef BOOST_INT128_BUILD_MODULE

#include <cstdint>
#include <cstring>
#include <climits>

#endif

namespace boost {
namespace int128 {

BOOST_INT128_EXPORT struct
    #if (defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)) && !defined(_M_IX86)
    alignas(alignof(detail::builtin_u128))
    #endif
uint128
{
    #if BOOST_INT128_ENDIAN_LITTLE_BYTE
    std::uint64_t low {};
    std::uint64_t high {};
    #else

    #ifdef __GNUC__
    #  pragma GCC diagnostic push
    #  pragma GCC diagnostic ignored "-Wreorder"
    #endif

    std::uint64_t high {};
    std::uint64_t low {};

    #ifdef __GNUC__
    #  pragma GCC diagnostic pop
    #endif

    #endif // BOOST_INT128_ENDIAN_LITTLE_BYTE

    // Defaulted basic construction
    constexpr uint128() noexcept = default;
    constexpr uint128(const uint128&) noexcept = default;
    constexpr uint128(uint128&&) noexcept = default;
    constexpr uint128& operator=(const uint128&) noexcept = default;
    constexpr uint128& operator=(uint128&&) noexcept = default;

    // Requires a conversion file to be implemented
    BOOST_INT128_HOST_DEVICE constexpr uint128(const int128& v) noexcept;

    // Construct from integral types
    #if BOOST_INT128_ENDIAN_LITTLE_BYTE

    BOOST_INT128_HOST_DEVICE constexpr uint128(const std::uint64_t hi, const std::uint64_t lo) noexcept : low {lo}, high {hi} {}

    template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr uint128(const SignedInteger v) noexcept : low {static_cast<std::uint64_t>(v)}, high {v < 0 ? UINT64_MAX : UINT64_C(0)} {}

    template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr uint128(const UnsignedInteger v) noexcept : low {static_cast<std::uint64_t>(v)}, high {} {}

    #if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

    // On MSVC, the shift below is routed through the isolated-namespace helper
    // (see config.hpp) rather than a plain infix >>, to avoid an ambiguity between
    // this library's own operator>> and std::_Unsigned128/_Signed128's hidden friend
    #ifdef BOOST_INT128_HAS_MSVC_INT128

    BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128(const detail::builtin_i128 v) noexcept :
        low {static_cast<std::uint64_t>(v)},
        high {static_cast<std::uint64_t>(boost::int128_detail::builtin128_shr_u(static_cast<detail::builtin_u128>(v), 64U))} {}

    BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128(const detail::builtin_u128 v) noexcept :
        low {static_cast<std::uint64_t>(v)},
        high {static_cast<std::uint64_t>(boost::int128_detail::builtin128_shr_u(v, 64U))} {}

    #else

    BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128(const detail::builtin_i128 v) noexcept :
        low {static_cast<std::uint64_t>(v)},
        high {static_cast<std::uint64_t>(static_cast<detail::builtin_u128>(v) >> static_cast<detail::builtin_u128>(64U))} {}

    BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128(const detail::builtin_u128 v) noexcept :
        low {static_cast<std::uint64_t>(v)},
        high {static_cast<std::uint64_t>(v >> static_cast<detail::builtin_i128>(64U))} {}

    #endif // BOOST_INT128_HAS_MSVC_INT128

    #endif // BOOST_INT128_HAS_INT128

    #else // Big endian

    BOOST_INT128_HOST_DEVICE constexpr uint128(const std::uint64_t hi, const std::uint64_t lo) noexcept : high {hi}, low {lo} {}

    template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr uint128(const SignedInteger v) noexcept : high {v < 0 ? UINT64_MAX : UINT64_C(0)}, low {static_cast<std::uint64_t>(v)} {}

    template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr uint128(const UnsignedInteger v) noexcept : high {}, low {static_cast<std::uint64_t>(v)} {}

    #if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

    #ifdef BOOST_INT128_HAS_MSVC_INT128

    BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128(const detail::builtin_i128 v) noexcept :
        high {static_cast<std::uint64_t>(boost::int128_detail::builtin128_shr_u(static_cast<detail::builtin_u128>(v), 64U))},
        low {static_cast<std::uint64_t>(v)} {}

    BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128(const detail::builtin_u128 v) noexcept :
        high {static_cast<std::uint64_t>(boost::int128_detail::builtin128_shr_u(v, 64U))},
        low {static_cast<std::uint64_t>(v)} {}

    #else

    BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128(const detail::builtin_i128 v) noexcept :
        high {static_cast<std::uint64_t>(static_cast<detail::builtin_u128>(v) >> 64U)},
        low {static_cast<std::uint64_t>(v)} {}

    BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128(const detail::builtin_u128 v) noexcept :
        high {static_cast<std::uint64_t>(v >> 64U)},
        low {static_cast<std::uint64_t>(v)} {}

    #endif // BOOST_INT128_HAS_MSVC_INT128

    #endif // BOOST_INT128_HAS_INT128

    #endif // BOOST_INT128_ENDIAN_LITTLE_BYTE

    // Construct from floating-point types
    template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr uint128(Float f) noexcept;

    // Integer conversion operators
    BOOST_INT128_HOST_DEVICE explicit constexpr operator bool() const noexcept {return low || high; }

    template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr operator SignedInteger() const noexcept { return static_cast<SignedInteger>(low); }

    #ifdef _MSC_VER
    #  pragma warning(push)
    #  pragma warning(disable:4127)
    #endif

    template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr operator UnsignedInteger() const noexcept
    {
        BOOST_INT128_IF_CONSTEXPR (std::is_same<UnsignedInteger, bool>::value)
        {
            return low || high;
        }
        else
        {
            return static_cast<UnsignedInteger>(low);
        }
    }

    #ifdef _MSC_VER
    #  pragma warning(pop)
    #endif

    #if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

    // boost::int128_detail::builtin128_from_words (a sibling of boost::int128, see
    // config.hpp) is used here instead of the plain infix `<<`/`|`, on the MSVC path
    // only. Unqualified lookup for those operators from inside namespace boost::int128
    // also finds uint128/int128's own operator<</operator| overloads, and MSVC treats
    // that as ambiguous with std::_Unsigned128/_Signed128's own hidden-friend
    // operators. Not needed outside MSVC, where builtin_u128 is a fundamental type
    // with no user-defined operators to compete with
    #ifdef BOOST_INT128_HAS_MSVC_INT128
    BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR operator detail::builtin_i128() const noexcept { return static_cast<detail::builtin_i128>(boost::int128_detail::builtin128_from_words(high, low)); }
    BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR operator detail::builtin_u128() const noexcept { return boost::int128_detail::builtin128_from_words(high, low); }
    #else
    BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR operator detail::builtin_i128() const noexcept { return static_cast<detail::builtin_i128>(static_cast<detail::builtin_u128>(high) << static_cast<detail::builtin_u128>(64)) | static_cast<detail::builtin_i128>(low); }
    BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR operator detail::builtin_u128() const noexcept { return (static_cast<detail::builtin_u128>(high) << static_cast<detail::builtin_u128>(64)) | static_cast<detail::builtin_u128>(low); }
    #endif

    #endif // BOOST_INT128_HAS_INT128

    // Conversion to float
    // Uses the builtin 128-bit conversion where one exists, and otherwise composes
    // the words as high * 2^64 + low with an exact 2^64 constant, which is the value
    // ldexp(static_cast<T>(high), 64) + static_cast<T>(low) computes
    BOOST_INT128_HOST_DEVICE constexpr operator float() const noexcept;
    BOOST_INT128_HOST_DEVICE constexpr operator double() const noexcept;

    // long doubles do not exist on the CUDA or SYCL (spir64) device
    #if !defined(BOOST_INT128_HAS_GPU_SUPPORT)
    constexpr operator long double() const noexcept;
    #endif

    // C++23 <stdfloat> extended types
    #if !defined(BOOST_INT128_HAS_GPU_SUPPORT) && defined(BOOST_INT128_HAS_STDFLOAT)
    template <typename ExtFloat, std::enable_if_t<detail::is_extended_floating_point_v<ExtFloat>, bool> = true>
    BOOST_INT128_HOST_DEVICE constexpr operator ExtFloat() const noexcept
    {
        return detail::unsigned_words_to_float<ExtFloat>(high, low);
    }
    #endif

    // Compound OR
    template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr uint128& operator|=(Integer rhs) noexcept;

    BOOST_INT128_HOST_DEVICE constexpr uint128& operator|=(uint128 rhs) noexcept;

    #ifdef BOOST_INT128_HAS_MSVC_INT128

    template <BOOST_INT128_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE inline uint128& operator|=(Integer rhs) noexcept;

    #endif // BOOST_INT128_HAS_MSVC_INT128

    // Compound AND
    template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr uint128& operator&=(Integer rhs) noexcept;

    BOOST_INT128_HOST_DEVICE constexpr uint128& operator&=(uint128 rhs) noexcept;

    #ifdef BOOST_INT128_HAS_MSVC_INT128

    template <BOOST_INT128_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE inline uint128& operator&=(Integer rhs) noexcept;

    #endif // BOOST_INT128_HAS_MSVC_INT128

    // Compound XOR
    template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr uint128& operator^=(Integer rhs) noexcept;

    BOOST_INT128_HOST_DEVICE constexpr uint128& operator^=(uint128 rhs) noexcept;

    #ifdef BOOST_INT128_HAS_MSVC_INT128

    template <BOOST_INT128_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE inline uint128& operator^=(Integer rhs) noexcept;

    #endif // BOOST_INT128_HAS_MSVC_INT128

    // Compound Left Shift
    template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr uint128& operator<<=(Integer rhs) noexcept;

    BOOST_INT128_HOST_DEVICE constexpr uint128& operator<<=(uint128 rhs) noexcept;

    #ifdef BOOST_INT128_HAS_MSVC_INT128

    template <BOOST_INT128_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE inline uint128& operator<<=(Integer rhs) noexcept;

    #endif // BOOST_INT128_HAS_MSVC_INT128

    // Compound Right Shift
    template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr uint128& operator>>=(Integer rhs) noexcept;

    BOOST_INT128_HOST_DEVICE constexpr uint128& operator>>=(uint128 rhs) noexcept;

    #ifdef BOOST_INT128_HAS_MSVC_INT128

    template <BOOST_INT128_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE inline uint128& operator>>=(Integer rhs) noexcept;

    #endif // BOOST_INT128_HAS_MSVC_INT128

    BOOST_INT128_HOST_DEVICE constexpr uint128& operator++() noexcept;
    BOOST_INT128_HOST_DEVICE constexpr uint128 operator++(int) noexcept;
    BOOST_INT128_HOST_DEVICE constexpr uint128& operator--() noexcept;
    BOOST_INT128_HOST_DEVICE constexpr uint128 operator--(int) noexcept;

    // Compound Addition
    template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr uint128& operator+=(Integer rhs) noexcept;

    BOOST_INT128_HOST_DEVICE constexpr uint128& operator+=(uint128 rhs) noexcept;

    #ifdef BOOST_INT128_HAS_MSVC_INT128

    template <BOOST_INT128_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE inline uint128& operator+=(Integer rhs) noexcept;

    #endif // BOOST_INT128_HAS_MSVC_INT128

    // Compound Subtraction
    template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr uint128& operator-=(Integer rhs) noexcept;

    BOOST_INT128_HOST_DEVICE constexpr uint128& operator-=(uint128 rhs) noexcept;

    #ifdef BOOST_INT128_HAS_MSVC_INT128

    template <BOOST_INT128_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE inline uint128& operator-=(Integer rhs) noexcept;

    #endif // BOOST_INT128_HAS_MSVC_INT128

    // Compound Multiplication
    template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr uint128& operator*=(Integer rhs) noexcept;

    BOOST_INT128_HOST_DEVICE constexpr uint128& operator*=(uint128 rhs) noexcept;

    #ifdef BOOST_INT128_HAS_MSVC_INT128

    template <BOOST_INT128_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE inline uint128& operator*=(Integer rhs) noexcept;

    #endif // BOOST_INT128_HAS_MSVC_INT128

    // Compound Division
    template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr uint128& operator/=(Integer rhs) noexcept;

    BOOST_INT128_HOST_DEVICE constexpr uint128& operator/=(uint128 rhs) noexcept;

    #ifdef BOOST_INT128_HAS_MSVC_INT128

    template <BOOST_INT128_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE inline uint128& operator/=(Integer rhs) noexcept;

    #endif // BOOST_INT128_HAS_MSVC_INT128

    // Compound modulo
    template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr uint128& operator%=(Integer rhs) noexcept;

    BOOST_INT128_HOST_DEVICE constexpr uint128& operator%=(uint128 rhs) noexcept;

    #ifdef BOOST_INT128_HAS_MSVC_INT128

    template <BOOST_INT128_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT128_HOST_DEVICE inline uint128& operator%=(Integer rhs) noexcept;

    #endif // BOOST_INT128_HAS_MSVC_INT128

    // Compound assignment with floating point types.
    // Matches the builtin: this value is converted to Float, the operation is applied in
    // floating point, and the result is converted back, truncating toward zero.
    template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr uint128& operator+=(Float rhs) noexcept;

    template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr uint128& operator-=(Float rhs) noexcept;

    template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr uint128& operator*=(Float rhs) noexcept;

    template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT128_HOST_DEVICE constexpr uint128& operator/=(Float rhs) noexcept;

    // The builtin does not allow a floating point operand for these, so neither do we.
    // Without these the implicit floating point constructor would silently truncate rhs
    template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT128_HOST_DEVICE uint128& operator%=(Float rhs) = delete;

    template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT128_HOST_DEVICE uint128& operator&=(Float rhs) = delete;

    template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT128_HOST_DEVICE uint128& operator|=(Float rhs) = delete;

    template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT128_HOST_DEVICE uint128& operator^=(Float rhs) = delete;

    template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT128_HOST_DEVICE uint128& operator<<=(Float rhs) = delete;

    template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT128_HOST_DEVICE uint128& operator>>=(Float rhs) = delete;
};

//=====================================
// Absolute Value function
//=====================================

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 abs(const uint128 value) noexcept
{
    return value;
}

//=====================================
// Float Conversion Operators
//=====================================

// When the builtin 128-bit type exists we convert through it since the compiler
// runtime (__floatuntisf and friends) is correctly rounded. The portable fallback
// composes the words as high * 2^64 + low; see detail/float_conversion.hpp

BOOST_INT128_HOST_DEVICE constexpr uint128::operator float() const noexcept
{
    #if defined(BOOST_INT128_HAS_INT128) && !defined(BOOST_INT128_HAS_GPU_SUPPORT)

    return static_cast<float>(static_cast<detail::builtin_u128>(*this));

    #else

    return detail::unsigned_words_to_float<float>(high, low);

    #endif
}

BOOST_INT128_HOST_DEVICE constexpr uint128::operator double() const noexcept
{
    #if defined(BOOST_INT128_HAS_INT128) && !defined(BOOST_INT128_HAS_GPU_SUPPORT)

    return static_cast<double>(static_cast<detail::builtin_u128>(*this));

    #else

    return detail::unsigned_words_to_float<double>(high, low);

    #endif
}

#if !defined(BOOST_INT128_HAS_GPU_SUPPORT)

constexpr uint128::operator long double() const noexcept
{
    #if defined(BOOST_INT128_HAS_INT128)

    return static_cast<long double>(static_cast<detail::builtin_u128>(*this));

    #else

    return detail::unsigned_words_to_float<long double>(high, low);

    #endif
}

#endif // BOOST_INT128_HAS_GPU_SUPPORT

//=====================================
// Float Construction
//=====================================

// Inverse of operator(Float): decompose f into (high, low) by dividing by 2^64.
// NaN/negative -> 0
// overflow -> UINT128_MAX.
#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4127) // Conditional expression is constant pre-C++17
#endif

template <BOOST_INT128_FLOATING_POINT_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128::uint128(Float f) noexcept
{
    // A type this narrow cannot hold the ladder's 2^32/2^64 scale constants below,
    // so we must widen via cast first
    BOOST_INT128_IF_CONSTEXPR (std::numeric_limits<Float>::max_exponent < 128)
    {
        *this = uint128(static_cast<float>(f));
    }
    else
    {
        constexpr Float two_32 {static_cast<Float>(UINT64_C(1) << 32)};
        constexpr Float two_64 {two_32 * two_32};

        // !(f >= 0) catches both NaN and negative values without using <cmath>
        if (!(f >= Float{0}))
        {
            return;
        }

        // Overflow test: f >= 2^128 iff f / 2^64 >= 2^64. Comparing scaled values
        // avoids materializing 2^128 as a Float, which overflows to +infinity for
        // `float` and is therefore not constant-evaluable on older compilers.
        const Float scaled {f / two_64};
        if (scaled >= two_64)
        {
            high = UINT64_MAX;
            low = UINT64_MAX;
            return;
        }

        high = detail::float_to_uint64(scaled);
        const Float remainder {f - static_cast<Float>(high) * two_64};
        low = detail::float_to_uint64(remainder);
    }
}

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

//=====================================
// Unary Operators
//=====================================

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 operator+(const uint128 value) noexcept
{
    return value;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 operator-(const uint128 value) noexcept
{
    BOOST_INT128_SIZE_RETURN(value, detail::size_negate(value))

    #if defined(__aarch64__) && defined(__GNUC__) && !defined(__clang__) && defined(BOOST_INT128_HAS_INT128)

    // GCC lowers this to negs/ngc
    return static_cast<uint128>(UINT64_C(0) - static_cast<detail::builtin_u128>(value));

    #else

    return {detail::negate_high_word(value.high, value.low), UINT64_C(0) - value.low};

    #endif
}

//=====================================
// Equality Operators
//=====================================

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr bool operator==(const uint128 lhs, const bool rhs) noexcept
{
    return lhs.high == UINT64_C(0) && lhs.low == static_cast<std::uint64_t>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr bool operator==(const bool lhs, const uint128 rhs) noexcept
{
    return rhs.high == UINT64_C(0) && rhs.low == static_cast<std::uint64_t>(lhs);
}

#if defined(__clang__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wsign-conversion"
#elif defined(__GNUC__)
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wsign-conversion"
#endif

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator==(const uint128 lhs, const SignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_equal_scalar(lhs, rhs))

    const uint128 rhs_u {rhs};
    return lhs.high == rhs_u.high && lhs.low == rhs_u.low;
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator==(const SignedInteger lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_equal_scalar(rhs, lhs))

    const uint128 lhs_u {lhs};
    return lhs_u.high == rhs.high && lhs_u.low == rhs.low;
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator==(const uint128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_equal_scalar(lhs, rhs))

    return lhs.high == UINT64_C(0) && lhs.low == static_cast<std::uint64_t>(rhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator==(const UnsignedInteger lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_equal_scalar(rhs, lhs))

    return rhs.high == UINT64_C(0) && rhs.low == static_cast<std::uint64_t>(lhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr bool operator==(BOOST_INT128_SIZE_ARG(uint128) lhs, BOOST_INT128_SIZE_ARG(uint128) rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare<false>(lhs, rhs) == 0)

    // GCC on x86-64 compares the words faster than the builtin, and vectorizes loops of them.
    // Clang on x86-64 keeps the builtin, which is faster for it in AVX2 loops
    #if defined(__aarch64__) || defined(_M_ARM64) || defined(_M_AMD64) || (defined(__x86_64__) && !defined(__clang__))

    return lhs.low == rhs.low && lhs.high == rhs.high;

    #elif defined(__x86_64__) && defined(BOOST_INT128_HAS_INT128)

    return static_cast<detail::builtin_u128>(lhs) == static_cast<detail::builtin_u128>(rhs);

    #elif (defined(__i386__) || defined(_M_IX86) || defined(_M_AMD64)) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION) && defined(__SSE2__)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        return lhs.low == rhs.low && lhs.high == rhs.high;
    }
    else
    {
        __m128i a = _mm_loadu_si128(reinterpret_cast<const __m128i*>(&lhs));
        __m128i b = _mm_loadu_si128(reinterpret_cast<const __m128i*>(&rhs));
        __m128i cmp = _mm_cmpeq_epi32(a, b);

        return _mm_movemask_ps(_mm_castsi128_ps(cmp)) == 0xF;
    }

    #else

    return lhs.high == rhs.high && lhs.low == rhs.low;

    #endif
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator==(const uint128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs == static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator==(const detail::builtin_i128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) == rhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator==(const uint128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return lhs == static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator==(const detail::builtin_u128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) == rhs;
}

#endif // BOOST_INT128_HAS_INT128

//=====================================
// Inequality Operators
//=====================================

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr bool operator!=(const uint128 lhs, const bool rhs) noexcept
{
    return lhs.high != UINT64_C(0) || lhs.low != static_cast<std::uint64_t>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr bool operator!=(const bool lhs, const uint128 rhs) noexcept
{
    return rhs.high != UINT64_C(0) || rhs.low != static_cast<std::uint64_t>(lhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator!=(const uint128 lhs, const SignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, !detail::size_equal_scalar(lhs, rhs))

    const uint128 rhs_u {rhs};
    return lhs.high != rhs_u.high || lhs.low != rhs_u.low;
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator!=(const SignedInteger lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, !detail::size_equal_scalar(rhs, lhs))

    const uint128 lhs_u {lhs};
    return lhs_u.high != rhs.high || lhs_u.low != rhs.low;
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator!=(const uint128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, !detail::size_equal_scalar(lhs, rhs))

    return lhs.high != UINT64_C(0) || lhs.low != static_cast<std::uint64_t>(rhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator!=(const UnsignedInteger lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, !detail::size_equal_scalar(rhs, lhs))

    return rhs.high != UINT64_C(0) || rhs.low != static_cast<std::uint64_t>(lhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr bool operator!=(BOOST_INT128_SIZE_ARG(uint128) lhs, BOOST_INT128_SIZE_ARG(uint128) rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare<false>(lhs, rhs) != 0)

    // Same choice of path as operator==
    #if defined(__aarch64__) || defined(_M_ARM64) || defined(_M_AMD64) || (defined(__x86_64__) && !defined(__clang__))

    return lhs.low != rhs.low || lhs.high != rhs.high;

    #elif defined(__x86_64__) && defined(BOOST_INT128_HAS_INT128)

    return static_cast<detail::builtin_u128>(lhs) != static_cast<detail::builtin_u128>(rhs);

    #elif (defined(__i386__) || defined(_M_IX86)) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION) && defined(__SSE2__)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        return lhs.low != rhs.low || lhs.high != rhs.high;
    }
    else
    {
        __m128i a = _mm_loadu_si128(reinterpret_cast<const __m128i*>(&lhs));
        __m128i b = _mm_loadu_si128(reinterpret_cast<const __m128i*>(&rhs));
        __m128i cmp = _mm_cmpeq_epi32(a, b);

        return _mm_movemask_ps(_mm_castsi128_ps(cmp)) != 0xF;
    }

    #else

    return lhs.high != rhs.high || lhs.low != rhs.low;

    #endif
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_BUILTIN_CONSTEXPR)


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator!=(const uint128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs != static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator!=(const detail::builtin_i128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) != rhs;
}


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator!=(const uint128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return lhs != static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator!=(const detail::builtin_u128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) != rhs;
}

#endif // BOOST_INT128_HAS_INT128

//=====================================
// Less than Operators
//=====================================

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator<(const uint128 lhs, const SignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare_scalar<false>(lhs, rhs) < 0)

    const uint128 rhs_u {rhs};
    return lhs.high == rhs_u.high ? lhs.low < rhs_u.low : lhs.high < rhs_u.high;
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator<(const SignedInteger lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_compare_scalar<false>(rhs, lhs) > 0)

    const uint128 lhs_u {lhs};
    return lhs_u.high == rhs.high ? lhs_u.low < rhs.low : lhs_u.high < rhs.high;
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator<(const uint128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare_scalar<false>(lhs, rhs) < 0)

    return lhs.high == UINT64_C(0) && lhs.low < static_cast<std::uint64_t>(rhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator<(const UnsignedInteger lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_compare_scalar<false>(rhs, lhs) > 0)

    return rhs.high > UINT64_C(0) || static_cast<std::uint64_t>(lhs) < rhs.low;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr bool operator<(BOOST_INT128_SIZE_ARG(uint128) lhs, BOOST_INT128_SIZE_ARG(uint128) rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare<false>(lhs, rhs) < 0)

    // On ARM macs only with the clang compiler is casting to unsigned __int128 uniformly better (and seemingly cost free)
    #if defined(__clang__) && defined(BOOST_INT128_HAS_INT128)

    return static_cast<detail::builtin_u128>(lhs) < static_cast<detail::builtin_u128>(rhs);

    #elif defined(__x86_64__) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION) && defined(__GNUC__) && !defined(__clang__) && defined(BOOST_INT128_HAS_INT128)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        return lhs.high == rhs.high ? lhs.low < rhs.low : lhs.high < rhs.high; // LCOV_EXCL_LINE
    }
    else
    {
        detail::builtin_u128 builtin_lhs {};
        detail::builtin_u128 builtin_rhs {};

        std::memcpy(&builtin_lhs, &lhs, sizeof(builtin_lhs));
        std::memcpy(&builtin_rhs, &rhs, sizeof(builtin_rhs));

        return builtin_lhs < builtin_rhs;
    }

    #elif (defined(__i386__) || defined(_M_IX86) || defined(__arm__)) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        return lhs.high == rhs.high ? lhs.low < rhs.low : lhs.high < rhs.high; // LCOV_EXCL_LINE
    }
    else
    {
        std::uint32_t l[4] {};
        std::uint32_t r[4] {};
        std::memcpy(l, &lhs, sizeof(lhs));
        std::memcpy(r, &rhs, sizeof(rhs));

        if (l[3] != r[3])
        {
            return l[3] < r[3];
        }
        else if (l[2] != r[2])
        {
            return l[2] < r[2];
        }
        else if (l[1] != r[1])
        {
            return l[1] < r[1];
        }
        else
        {
            return l[0] < r[0];
        }
    }

    #elif defined(BOOST_INT128_HAS_BRANCHLESS_ORDERING)

    return (lhs.high < rhs.high) | ((lhs.high == rhs.high) & (lhs.low < rhs.low));

    #else

    return lhs.high == rhs.high ? lhs.low < rhs.low : lhs.high < rhs.high;

    #endif
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator<(const uint128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs < static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator<(const detail::builtin_i128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) < rhs;
}


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator<(const uint128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return lhs < static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator<(const detail::builtin_u128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) < rhs;
}

#endif // BOOST_INT128_HAS_INT128

//=====================================
// Less Equal Operators
//=====================================

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator<=(const uint128 lhs, const SignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare_scalar<false>(lhs, rhs) <= 0)

    const uint128 rhs_u {rhs};
    return lhs.high == rhs_u.high ? lhs.low <= rhs_u.low : lhs.high < rhs_u.high;
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator<=(const SignedInteger lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_compare_scalar<false>(rhs, lhs) >= 0)

    const uint128 lhs_u {lhs};
    return lhs_u.high == rhs.high ? lhs_u.low <= rhs.low : lhs_u.high < rhs.high;
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator<=(const uint128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare_scalar<false>(lhs, rhs) <= 0)

    return lhs.high == UINT64_C(0) && lhs.low <= static_cast<std::uint64_t>(rhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator<=(const UnsignedInteger lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_compare_scalar<false>(rhs, lhs) >= 0)

    return rhs.high > UINT64_C(0) || static_cast<std::uint64_t>(lhs) <= rhs.low;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr bool operator<=(BOOST_INT128_SIZE_ARG(uint128) lhs, BOOST_INT128_SIZE_ARG(uint128) rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare<false>(lhs, rhs) <= 0)

    #if defined(__clang__) && defined(BOOST_INT128_HAS_INT128)

    return static_cast<detail::builtin_u128>(lhs) <= static_cast<detail::builtin_u128>(rhs);

    #elif defined(__x86_64__) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION) && defined(__GNUC__) && !defined(__clang__) && defined(BOOST_INT128_HAS_INT128)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        return lhs.high == rhs.high ? lhs.low <= rhs.low : lhs.high <= rhs.high; // LCOV_EXCL_LINE
    }
    else
    {
        detail::builtin_u128 builtin_lhs {};
        detail::builtin_u128 builtin_rhs {};

        std::memcpy(&builtin_lhs, &lhs, sizeof(builtin_lhs));
        std::memcpy(&builtin_rhs, &rhs, sizeof(builtin_rhs));

        return builtin_lhs <= builtin_rhs;
    }

    #elif (defined(__i386__) || defined(_M_IX86) || defined(__arm__)) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        return lhs.high == rhs.high ? lhs.low <= rhs.low : lhs.high <= rhs.high; // LCOV_EXCL_LINE
    }
    else
    {
        std::uint32_t l[4] {};
        std::uint32_t r[4] {};
        std::memcpy(l, &lhs, sizeof(lhs));
        std::memcpy(r, &rhs, sizeof(rhs));

        if (l[3] != r[3])
        {
            return l[3] < r[3];
        }
        else if (l[2] != r[2])
        {
            return l[2] < r[2];
        }
        else if (l[1] != r[1])
        {
            return l[1] < r[1];
        }
        else
        {
            return l[0] <= r[0];
        }
    }

    #elif defined(BOOST_INT128_HAS_BRANCHLESS_ORDERING)

    return (lhs.high < rhs.high) | ((lhs.high == rhs.high) & (lhs.low <= rhs.low));

    #else

    return lhs.high == rhs.high ? lhs.low <= rhs.low : lhs.high <= rhs.high;

    #endif
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator<=(const uint128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs <= static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator<=(const detail::builtin_i128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) <= rhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator<=(const uint128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return lhs <= static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator<=(const detail::builtin_u128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) <= rhs;
}


#endif // BOOST_INT128_HAS_INT128

//=====================================
// Greater Than Operators
//=====================================

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator>(const uint128 lhs, const SignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare_scalar<false>(lhs, rhs) > 0)

    const uint128 rhs_u {rhs};
    return lhs.high == rhs_u.high ? lhs.low > rhs_u.low : lhs.high > rhs_u.high;
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator>(const SignedInteger lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_compare_scalar<false>(rhs, lhs) < 0)

    const uint128 lhs_u {lhs};
    return lhs_u.high == rhs.high ? lhs_u.low > rhs.low : lhs_u.high > rhs.high;
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator>(const uint128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare_scalar<false>(lhs, rhs) > 0)

    return lhs.high > UINT64_C(0) || lhs.low > static_cast<std::uint64_t>(rhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator>(const UnsignedInteger lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_compare_scalar<false>(rhs, lhs) < 0)

    return rhs.high == UINT64_C(0) && static_cast<std::uint64_t>(lhs) > rhs.low;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr bool operator>(BOOST_INT128_SIZE_ARG(uint128) lhs, BOOST_INT128_SIZE_ARG(uint128) rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare<false>(lhs, rhs) > 0)

    #if defined(__clang__) && defined(BOOST_INT128_HAS_INT128)

    return static_cast<detail::builtin_u128>(lhs) > static_cast<detail::builtin_u128>(rhs);

    #elif defined(__x86_64__) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION) && defined(__GNUC__) && !defined(__clang__) && defined(BOOST_INT128_HAS_INT128)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        return lhs.high == rhs.high ? rhs.low < lhs.low : rhs.high < lhs.high; // LCOV_EXCL_LINE
    }
    else
    {
        detail::builtin_u128 builtin_lhs {};
        detail::builtin_u128 builtin_rhs {};

        std::memcpy(&builtin_lhs, &lhs, sizeof(builtin_lhs));
        std::memcpy(&builtin_rhs, &rhs, sizeof(builtin_rhs));

        return builtin_lhs > builtin_rhs;
    }

    #elif (defined(__i386__) || defined(_M_IX86) || defined(__arm__)) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        return lhs.high == rhs.high ? rhs.low < lhs.low : rhs.high < lhs.high; // LCOV_EXCL_LINE
    }
    else
    {
        std::uint32_t l[4] {};
        std::uint32_t r[4] {};
        std::memcpy(l, &lhs, sizeof(lhs));
        std::memcpy(r, &rhs, sizeof(rhs));

        if (l[3] != r[3])
        {
            return l[3] > r[3];
        }
        else if (l[2] != r[2])
        {
            return l[2] > r[2];
        }
        else if (l[1] != r[1])
        {
            return l[1] > r[1];
        }
        else
        {
            return l[0] > r[0];
        }
    }

    #elif defined(BOOST_INT128_HAS_BRANCHLESS_ORDERING)

    return (lhs.high > rhs.high) | ((lhs.high == rhs.high) & (lhs.low > rhs.low));

    #else

    return lhs.high == rhs.high ? rhs.low < lhs.low : rhs.high < lhs.high;

    #endif
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator>(const uint128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs > static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator>(const detail::builtin_i128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) > rhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator>(const uint128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return lhs > static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator>(const detail::builtin_u128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) > rhs;
}


#endif // BOOST_INT128_HAS_INT128

//=====================================
// Greater-equal Operators
//=====================================

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator>=(const uint128 lhs, const SignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare_scalar<false>(lhs, rhs) >= 0)

    const uint128 rhs_u {rhs};
    return lhs.high == rhs_u.high ? lhs.low >= rhs_u.low : lhs.high > rhs_u.high;
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator>=(const SignedInteger lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_compare_scalar<false>(rhs, lhs) <= 0)

    const uint128 lhs_u {lhs};
    return lhs_u.high == rhs.high ? lhs_u.low >= rhs.low : lhs_u.high > rhs.high;
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator>=(const uint128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare_scalar<false>(lhs, rhs) >= 0)

    return lhs.high > UINT64_C(0) || lhs.low >= static_cast<std::uint64_t>(rhs);
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr bool operator>=(const UnsignedInteger lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_compare_scalar<false>(rhs, lhs) <= 0)

    return rhs.high == UINT64_C(0) && static_cast<std::uint64_t>(lhs) >= rhs.low;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr bool operator>=(BOOST_INT128_SIZE_ARG(uint128) lhs, BOOST_INT128_SIZE_ARG(uint128) rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare<false>(lhs, rhs) >= 0)

    #if defined(__clang__) && defined(BOOST_INT128_HAS_INT128)

    return static_cast<detail::builtin_u128>(lhs) >= static_cast<detail::builtin_u128>(rhs);

    #elif defined(__x86_64__) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION) && defined(__GNUC__) && !defined(__clang__) && defined(BOOST_INT128_HAS_INT128)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        return lhs.high == rhs.high ? rhs.low <= lhs.low : rhs.high <= lhs.high; // LCOV_EXCL_LINE
    }
    else
    {
        detail::builtin_u128 builtin_lhs {};
        detail::builtin_u128 builtin_rhs {};

        std::memcpy(&builtin_lhs, &lhs, sizeof(builtin_lhs));
        std::memcpy(&builtin_rhs, &rhs, sizeof(builtin_rhs));

        return builtin_lhs >= builtin_rhs;
    }

    #elif (defined(__i386__) || defined(_M_IX86) || defined(__arm__)) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        return lhs.high == rhs.high ? rhs.low <= lhs.low : rhs.high <= lhs.high; // LCOV_EXCL_LINE
    }
    else
    {
        std::uint32_t l[4] {};
        std::uint32_t r[4] {};
        std::memcpy(l, &lhs, sizeof(lhs));
        std::memcpy(r, &rhs, sizeof(rhs));

        if (l[3] != r[3])
        {
            return l[3] > r[3];
        }
        else if (l[2] != r[2])
        {
            return l[2] > r[2];
        }
        else if (l[1] != r[1])
        {
            return l[1] > r[1];
        }
        else
        {
            return l[0] >= r[0];
        }
    }

    #elif defined(BOOST_INT128_HAS_BRANCHLESS_ORDERING)

    return (lhs.high > rhs.high) | ((lhs.high == rhs.high) & (lhs.low >= rhs.low));

    #else

    return lhs.high == rhs.high ? rhs.low <= lhs.low : rhs.high <= lhs.high;

    #endif
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator>=(const uint128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs >= static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator>=(const detail::builtin_i128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) >= rhs;
}


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator>=(const uint128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return lhs >= static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator>=(const detail::builtin_u128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) >= rhs;
}


#endif // BOOST_INT128_HAS_INT128

//=====================================
// Spaceship Operator
//=====================================

#ifdef BOOST_INT128_HAS_SPACESHIP_OPERATOR

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr std::strong_ordering operator<=>(BOOST_INT128_SIZE_ARG(uint128) lhs, BOOST_INT128_SIZE_ARG(uint128) rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_compare<false>(lhs, rhs) <=> 0)

    if (lhs < rhs)
    {
        return std::strong_ordering::less;
    }
    else if (lhs == rhs)
    {
        return std::strong_ordering::equivalent;
    }
    else
    {
        return std::strong_ordering::greater;
    }
}

// == and < above already have an exact match overload for (uint128, builtin128) in
// both operand orders (BOOST_INT128_HAS_MSVC_INT128 case), but <=> did not, which is
// exactly the same gap the operator<</operator>> fix above closes: without an exact
// match, std::_Unsigned128/_Signed128's own hidden friend operator<=> and this
// library's operator<=>(uint128, uint128) both need one user-defined conversion, on
// different arguments, so MSVC ties them (same finding as F12, discovered by the
// exhaustive builtin128_operators_compile.cpp coverage rather than by a live probe)
#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR std::strong_ordering operator<=>(const uint128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs <=> static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR std::strong_ordering operator<=>(const detail::builtin_i128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) <=> rhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR std::strong_ordering operator<=>(const uint128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return lhs <=> static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR std::strong_ordering operator<=>(const detail::builtin_u128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) <=> rhs;
}

#endif // BOOST_INT128_HAS_INT128

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr std::strong_ordering operator<=>(const uint128 lhs, const UnsignedInteger rhs) noexcept
{
    if (lhs < rhs)
    {
        return std::strong_ordering::less;
    }
    else if (lhs == rhs)
    {
        return std::strong_ordering::equivalent;
    }
    else
    {
        return std::strong_ordering::greater;
    }
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr std::strong_ordering operator<=>(const UnsignedInteger lhs, const uint128 rhs) noexcept
{
    if (lhs < rhs)
    {
        return std::strong_ordering::less;
    }
    else if (lhs == rhs)
    {
        return std::strong_ordering::equivalent;
    }
    else
    {
        return std::strong_ordering::greater;
    }
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr std::strong_ordering operator<=>(const SignedInteger lhs, const uint128 rhs) noexcept
{
    if (lhs < rhs)
    {
        return std::strong_ordering::less;
    }
    else if (lhs == rhs)
    {
        return std::strong_ordering::equivalent;
    }
    else
    {
        return std::strong_ordering::greater;
    }
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr std::strong_ordering operator<=>(const uint128 lhs, const SignedInteger rhs) noexcept
{
    if (lhs < rhs)
    {
        return std::strong_ordering::less;
    }
    else if (lhs == rhs)
    {
        return std::strong_ordering::equivalent;
    }
    else
    {
        return std::strong_ordering::greater;
    }
}

#endif

//=====================================
// Not Operator
//=====================================

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 operator~(const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_not(rhs))

    return {~rhs.high, ~rhs.low};
}

//=====================================
// OR Operator
//=====================================

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator|(const uint128 lhs, const SignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_bitwise_scalar<'|'>(lhs, rhs))

    return {lhs.high | (rhs < 0 ? ~UINT64_C(0) : UINT64_C(0)), lhs.low | static_cast<std::uint64_t>(rhs)};
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator|(const SignedInteger lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_bitwise_scalar<'|'>(rhs, lhs))

    return {rhs.high | (lhs < 0 ? ~UINT64_C(0) : UINT64_C(0)), rhs.low | static_cast<std::uint64_t>(lhs)};
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator|(const uint128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_bitwise_scalar<'|'>(lhs, rhs))

    return {lhs.high, lhs.low | static_cast<std::uint64_t>(rhs)};
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator|(const UnsignedInteger lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_bitwise_scalar<'|'>(rhs, lhs))

    return {rhs.high, rhs.low | static_cast<std::uint64_t>(lhs)};
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 operator|(const uint128 lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_bitwise<'|'>(lhs, rhs))

    return {lhs.high | rhs.high, lhs.low | rhs.low};
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator|(const uint128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs | static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator|(const detail::builtin_i128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) | rhs;
}


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator|(const uint128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return lhs | static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator|(const detail::builtin_u128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) | rhs;
}

#endif // BOOST_INT128_HAS_INT128

template <BOOST_INT128_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128& uint128::operator|=(const Integer rhs) noexcept
{
    *this = *this | rhs;
    return *this;
}
BOOST_INT128_HOST_DEVICE constexpr uint128& uint128::operator|=(const uint128 rhs) noexcept
{
    *this = *this | rhs;
    return *this;
}

#ifdef BOOST_INT128_HAS_MSVC_INT128

template <BOOST_INT128_128BIT_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE inline uint128& uint128::operator|=(const Integer rhs) noexcept
{
    *this = *this | rhs;
    return *this;
}

#endif

//=====================================
// AND Operator
//=====================================

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator&(const uint128 lhs, const SignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_bitwise_scalar<'&'>(lhs, rhs))

    return {lhs.high & (rhs < 0 ? ~UINT64_C(0) : UINT64_C(0)), lhs.low & static_cast<std::uint64_t>(rhs)};
}

template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator&(const SignedInteger lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_bitwise_scalar<'&'>(rhs, lhs))

    return {rhs.high & (lhs < 0 ? ~UINT64_C(0) : UINT64_C(0)), rhs.low & static_cast<std::uint64_t>(lhs)};
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator&(const uint128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_bitwise_scalar<'&'>(lhs, rhs))

    return {UINT64_C(0), lhs.low & static_cast<std::uint64_t>(rhs)};
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator&(const UnsignedInteger lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_bitwise_scalar<'&'>(rhs, lhs))

    return {UINT64_C(0), rhs.low & static_cast<std::uint64_t>(lhs)};
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 operator&(const uint128 lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_bitwise<'&'>(lhs, rhs))

    return {lhs.high & rhs.high, lhs.low & rhs.low};
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator&(const uint128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs & static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator&(const detail::builtin_i128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) & rhs;
}


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator&(const uint128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return lhs & static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator&(const detail::builtin_u128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) & rhs;
}

#endif // BOOST_INT128_HAS_INT128

template <BOOST_INT128_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128& uint128::operator&=(const Integer rhs) noexcept
{
    *this = *this & rhs;
    return *this;
}

BOOST_INT128_HOST_DEVICE constexpr uint128& uint128::operator&=(const uint128 rhs) noexcept
{
    *this = *this & rhs;
    return *this;
}

#ifdef BOOST_INT128_HAS_MSVC_INT128

template <BOOST_INT128_128BIT_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE inline uint128& uint128::operator&=(Integer rhs) noexcept
{
    *this = *this & rhs;
    return *this;
}

#endif // BOOST_INT128_HAS_MSVC_INT128


//=====================================
// XOR Operator
//=====================================

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator^(const uint128 lhs, const SignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_bitwise_scalar<'^'>(lhs, rhs))

    return {lhs.high ^ (rhs < 0 ? ~UINT64_C(0) : UINT64_C(0)), lhs.low ^ static_cast<std::uint64_t>(rhs)};
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator^(const SignedInteger lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_bitwise_scalar<'^'>(rhs, lhs))

    return {rhs.high ^ (lhs < 0 ? ~UINT64_C(0) : UINT64_C(0)), rhs.low ^ static_cast<std::uint64_t>(lhs)};
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator^(const uint128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_bitwise_scalar<'^'>(lhs, rhs))

    return {lhs.high, lhs.low ^ static_cast<std::uint64_t>(rhs)};
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator^(const UnsignedInteger lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, detail::size_bitwise_scalar<'^'>(rhs, lhs))

    return {rhs.high, rhs.low ^ static_cast<std::uint64_t>(lhs)};
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 operator^(const uint128 lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_bitwise<'^'>(lhs, rhs))

    return {lhs.high ^ rhs.high, lhs.low ^ rhs.low};
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator^(const uint128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs ^ static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator^(const detail::builtin_i128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) ^ rhs;
}


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator^(const uint128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return lhs ^ static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator^(const detail::builtin_u128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) ^ rhs;
}

#endif // BOOST_INT128_HAS_INT128

template <BOOST_INT128_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128& uint128::operator^=(const Integer rhs) noexcept
{
    *this = *this ^ rhs;
    return *this;
}

BOOST_INT128_HOST_DEVICE constexpr uint128& uint128::operator^=(const uint128 rhs) noexcept
{
    *this = *this ^ rhs;
    return *this;
}

#ifdef BOOST_INT128_HAS_MSVC_INT128

template <BOOST_INT128_128BIT_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE inline uint128& uint128::operator^=(Integer rhs) noexcept
{
    *this = *this ^ rhs;
    return *this;
}

#endif // BOOST_INT128_HAS_MSVC_INT128

//=====================================
// Left Shift Operator
//=====================================

namespace detail {

template <typename Integer>
BOOST_INT128_HOST_DEVICE constexpr uint128 default_ls_impl(const uint128 lhs, const Integer rhs) noexcept
{
    static_assert(detail::is_any_integer_v<Integer>, "Needs to be a builtin type");

    // A shift by a negative amount or by an amount >= 128 (the operand width) is
    // undefined behavior, exactly as for the built-in shift operators. In a
    // constant expression the compiler diagnoses it; at runtime it is unspecified.
    // Emulate SHLD so every 64-bit shift count stays in 0..63 and loops can vectorize.
    const auto words {detail::u128_shl_words(lhs.high, lhs.low, static_cast<std::uint64_t>(rhs))};
    return {words.high, words.low};
}

template <typename T>
BOOST_INT128_HOST_DEVICE uint128 intrinsic_ls_impl(const uint128 lhs, const T rhs) noexcept
{
    // A shift by a negative amount or by an amount >= 128 (the operand width) is
    // undefined behavior, exactly as for the built-in shift operators.
    #if defined(BOOST_INT128_HAS_VECTORIZABLE_SHIFT)

    const auto words {detail::u128_shl_words(lhs.high, lhs.low, static_cast<std::uint64_t>(rhs))};
    return {words.high, words.low};

    #elif defined(BOOST_INT128_HAS_INT128)

    #  if defined(__aarch64__)

        #if defined(__GNUC__) && __GNUC__ >= 8
        #  pragma GCC diagnostic push
        #  pragma GCC diagnostic ignored "-Wclass-memaccess"
        #endif

        builtin_u128 value;
        std::memcpy(&value, &lhs, sizeof(builtin_u128));
        const auto res {value << rhs};

        uint128 return_value;
        std::memcpy(&return_value, &res, sizeof(uint128));
        return return_value;

        #if defined(__GNUC__) && __GNUC__ >= 8
        #  pragma GCC diagnostic pop
        #endif

    #  else

        return static_cast<builtin_u128>(lhs) << rhs;

    #  endif

    #else

    return default_ls_impl(lhs, rhs);

    #endif
}

} // namespace detail

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator<<(const uint128 lhs, const Integer rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_shift<true, false>(lhs, rhs))

    #ifndef BOOST_INT128_NO_CONSTEVAL_DETECTION

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        return detail::default_ls_impl(lhs, rhs); // LCOV_EXCL_LINE
    }
    else
    {
        return detail::intrinsic_ls_impl(lhs, rhs);
    }

    #else

    return detail::default_ls_impl(lhs, rhs);

    #endif
}

// A number of different overloads to ensure that we return the same type as the builtins would

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 operator<<(const uint128 lhs, const uint128 rhs) noexcept
{
    // Out-of-range counts (>= 128 or with the high word set) are undefined,
    // matching the built-in operators; forward the count to the scalar overload.
    return lhs << rhs.low;
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR detail::builtin_u128 operator<<(const detail::builtin_u128 lhs, const uint128 rhs) noexcept
{
    // Out-of-range counts are undefined, matching the built-in operators. On MSVC
    // this is routed through the isolated-namespace helper (see config.hpp) rather
    // than a plain infix <<, to avoid an ambiguity with this library's own operator<<
    #ifdef BOOST_INT128_HAS_MSVC_INT128
    return boost::int128_detail::builtin128_shl_u(lhs, rhs.low);
    #else
    return lhs << static_cast<detail::builtin_u128>(rhs.low);
    #endif
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR detail::builtin_i128 operator<<(const detail::builtin_i128 lhs, const uint128 rhs) noexcept
{
    // Out-of-range counts are undefined, matching the built-in operators.
    #ifdef BOOST_INT128_HAS_MSVC_INT128
    return static_cast<detail::builtin_i128>(boost::int128_detail::builtin128_shl_u(static_cast<detail::builtin_u128>(lhs), rhs.low));
    #else
    return lhs << static_cast<detail::builtin_u128>(rhs.low);
    #endif
}

#endif

// The count flavor (library type on the left, MSVC's builtin 128-bit type on the right)
// has no exact match otherwise: std::_Unsigned128/_Signed128's own hidden friend
// operator<< and uint128's operator<<(uint128, uint128) both need one user-defined
// conversion, on different arguments, so neither is a better match than the other and
// MSVC ties them (Boost.Int256 finding F12). is_any_integer_v does not cover MSVC's
// distinct _Unsigned128/_Signed128 class types, unlike native __int128, so the generic
// template below never applies to them and this dedicated exact match is required
#ifdef BOOST_INT128_HAS_MSVC_INT128

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator<<(const uint128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return lhs << static_cast<std::uint64_t>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator<<(const uint128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs << static_cast<std::uint64_t>(rhs);
}

#endif // BOOST_INT128_HAS_MSVC_INT128

// A shift takes its value and its result type from the left operand after integral promotion,
// and only the count from the right, exactly as the builtin does

BOOST_INT128_EXPORT template <typename Integer, std::enable_if_t<detail::is_any_integer_v<Integer> && (sizeof(Integer) * 8 <= 64), bool> = true>
BOOST_INT128_HOST_DEVICE constexpr detail::promoted_t<Integer> operator<<(const Integer lhs, const uint128 rhs) noexcept
{
    // Out-of-range counts are undefined, matching the built-in operators.
    // Shifted in the unsigned domain: a negative left operand then gets the C++20
    // result in every language mode instead of undefined behavior before C++20
    using promoted = detail::promoted_t<Integer>;
    return static_cast<promoted>(static_cast<std::make_unsigned_t<promoted>>(static_cast<promoted>(lhs)) << rhs.low);
}

template <BOOST_INT128_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128& uint128::operator<<=(const Integer rhs) noexcept
{
    *this = *this << rhs;
    return *this;
}

BOOST_INT128_HOST_DEVICE constexpr uint128& uint128::operator<<=(const uint128 rhs) noexcept
{
    *this = *this << rhs;
    return *this;
}

#ifdef BOOST_INT128_HAS_MSVC_INT128

template <BOOST_INT128_128BIT_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE inline uint128& uint128::operator<<=(Integer rhs) noexcept
{
    *this = *this << rhs;
    return *this;
}

#endif

//=====================================
// Right Shift Operator
//=====================================

namespace detail {

template <typename Integer>
BOOST_INT128_HOST_DEVICE constexpr uint128 default_rs_impl(const uint128 lhs, const Integer rhs) noexcept
{
    // A shift by a negative amount or by an amount >= 128 (the operand width) is
    // undefined behavior, exactly as for the built-in shift operators. In a
    // constant expression the compiler diagnoses it; at runtime it is unspecified.
    // Emulate SHRD so every 64-bit shift count stays in 0..63 and loops can vectorize.
    const auto words {detail::u128_shr_words(lhs.high, lhs.low, static_cast<std::uint64_t>(rhs))};
    return {words.high, words.low};
}

template <typename Integer>
BOOST_INT128_HOST_DEVICE uint128 intrinsic_rs_impl(const uint128 lhs, const Integer rhs) noexcept
{
    // A shift by a negative amount or by an amount >= 128 (the operand width) is
    // undefined behavior, exactly as for the built-in shift operators.
    #if defined(BOOST_INT128_HAS_VECTORIZABLE_SHIFT)

    const auto words {detail::u128_shr_words(lhs.high, lhs.low, static_cast<std::uint64_t>(rhs))};
    return {words.high, words.low};

    #elif defined(BOOST_INT128_HAS_INT128)

    #  ifdef __aarch64__

        #if defined(__GNUC__) && __GNUC__ >= 8
        #  pragma GCC diagnostic push
        #  pragma GCC diagnostic ignored "-Wclass-memaccess"
        #endif

        builtin_u128 value;
        std::memcpy(&value, &lhs, sizeof(builtin_u128));
        const auto res {value >> rhs};

        uint128 return_value;
        std::memcpy(&return_value, &res, sizeof(uint128));
        return return_value;

        #if defined(__GNUC__) && __GNUC__ >= 8
        #  pragma GCC diagnostic pop
        #endif

    #  else
        return static_cast<builtin_u128>(lhs) >> rhs;
    #  endif

    #else

    return default_rs_impl(lhs, rhs);

    #endif
}

} // namespace detail

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator>>(const uint128 lhs, const Integer rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_shift<false, false>(lhs, rhs))

    #ifndef BOOST_INT128_NO_CONSTEVAL_DETECTION

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        return detail::default_rs_impl(lhs, rhs); // LCOV_EXCL_LINE
    }
    else
    {
        return detail::intrinsic_rs_impl(lhs, rhs);
    }

    #else

    return detail::default_rs_impl(lhs, rhs);

    #endif
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 operator>>(const uint128 lhs, const uint128 rhs) noexcept
{
    // Out-of-range counts (>= 128 or with the high word set) are undefined,
    // matching the built-in operators; forward the count to the scalar overload.
    return lhs >> rhs.low;
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR detail::builtin_u128 operator>>(const detail::builtin_u128 lhs, const uint128 rhs) noexcept
{
    // Out-of-range counts are undefined, matching the built-in operators. On MSVC
    // this is routed through the isolated-namespace helper (see config.hpp) rather
    // than a plain infix >>, to avoid an ambiguity with this library's own operator>>
    #ifdef BOOST_INT128_HAS_MSVC_INT128
    return boost::int128_detail::builtin128_shr_u(lhs, rhs.low);
    #else
    return lhs >> static_cast<detail::builtin_u128>(rhs.low);
    #endif
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR detail::builtin_i128 operator>>(const detail::builtin_i128 lhs, const uint128 rhs) noexcept
{
    // Out-of-range counts are undefined, matching the built-in operators. lhs stays
    // signed (an arithmetic shift), only the count is unsigned; see builtin128_shr_i
    #ifdef BOOST_INT128_HAS_MSVC_INT128
    return boost::int128_detail::builtin128_shr_i(lhs, rhs.low);
    #else
    return lhs >> static_cast<detail::builtin_u128>(rhs.low);
    #endif
}

#endif

// See the note above the analogous operator<< overloads: MSVC's distinct
// _Unsigned128/_Signed128 need this dedicated exact match too (Boost.Int256 finding F12)
#ifdef BOOST_INT128_HAS_MSVC_INT128

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator>>(const uint128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return lhs >> static_cast<std::uint64_t>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator>>(const uint128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs >> static_cast<std::uint64_t>(rhs);
}

#endif // BOOST_INT128_HAS_MSVC_INT128

// A shift takes its value and its result type from the left operand after integral promotion,
// and only the count from the right, exactly as the builtin does

BOOST_INT128_EXPORT template <typename Integer, std::enable_if_t<detail::is_any_integer_v<Integer> && (sizeof(Integer) * 8 <= 64), bool> = true>
BOOST_INT128_HOST_DEVICE constexpr detail::promoted_t<Integer> operator>>(const Integer lhs, const uint128 rhs) noexcept
{
    // Out-of-range counts are undefined, matching the built-in operators.
    return static_cast<detail::promoted_t<Integer>>(lhs) >> rhs.low;
}

template <BOOST_INT128_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128& uint128::operator>>=(const Integer rhs) noexcept
{
    *this = *this >> rhs;
    return *this;
}

BOOST_INT128_HOST_DEVICE constexpr uint128& uint128::operator>>=(const uint128 rhs) noexcept
{
    *this = *this >> rhs;
    return *this;
}

#ifdef BOOST_INT128_HAS_MSVC_INT128

template <BOOST_INT128_128BIT_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE inline uint128& uint128::operator>>=(Integer rhs) noexcept
{
    *this = *this >> rhs;
    return *this;
}

#endif

//=====================================
// Increment Operator
//=====================================

BOOST_INT128_HOST_DEVICE constexpr uint128& uint128::operator++() noexcept
{
    BOOST_INT128_SIZE_RETURN(*this, detail::size_step(*this, false))

    // Branch-free carry: Clang keeps a conditional ++high scalar in loops, while
    // this form vectorizes and still emits add/adc for a single value
    const auto new_low {low + UINT64_C(1)};
    high += static_cast<std::uint64_t>(new_low == UINT64_C(0));
    low = new_low;

    return *this;
}

BOOST_INT128_HOST_DEVICE constexpr uint128 uint128::operator++(int) noexcept
{
    const auto temp {*this};
    ++(*this);
    return temp;
}

//=====================================
// Decrement Operator
//=====================================

BOOST_INT128_HOST_DEVICE constexpr uint128& uint128::operator--() noexcept
{
    BOOST_INT128_SIZE_RETURN(*this, detail::size_step(*this, true))

    // Branch-free borrow, matching operator++
    const auto new_low {low - UINT64_C(1)};
    high -= static_cast<std::uint64_t>(low == UINT64_C(0));
    low = new_low;

    return *this;
}

BOOST_INT128_HOST_DEVICE constexpr uint128 uint128::operator--(int) noexcept
{
    const auto temp {*this};
    --(*this);
    return temp;
}

//=====================================
// Addition Operator
//=====================================

namespace impl {

BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr uint128 default_add(const uint128 lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_add(lhs, rhs))

    #if defined(BOOST_INT128_HAS_VECTORIZABLE_ADD)

    const auto new_low {lhs.low + rhs.low};
    return {lhs.high + rhs.high + detail::add_carry_word(lhs.low, rhs.low, new_low), new_low};

    #elif defined(BOOST_INT128_HAS_BUILTIN_ADD_OVERFLOW) && (defined(__i386__) || (defined(__aarch64__) && !defined(__APPLE__)) || defined(__arm__) || (defined(__s390__) || defined(__s390x__)))

    uint128 res {};
    res.high = lhs.high + rhs.high + __builtin_add_overflow(lhs.low, rhs.low, &res.low);

    return res;

    #elif (defined(__x86_64__) || (defined(__aarch64__) && !defined(__APPLE__))) && !defined(_MSC_VER) && defined(BOOST_INT128_HAS_INT128)

    return static_cast<uint128>(static_cast<detail::builtin_u128>(lhs) + static_cast<detail::builtin_u128>(rhs));

    #else

    uint128 temp {lhs.high + rhs.high, lhs.low + rhs.low};

    if (temp.low < lhs.low)
    {
        ++temp.high;
    }

    return temp;

    #endif
}

BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr uint128 default_add(const uint128 lhs, const std::uint64_t rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_add(lhs, uint128{UINT64_C(0), rhs}))

    #if defined(BOOST_INT128_HAS_BUILTIN_ADD_OVERFLOW) && (defined(__i386__) || (defined(__aarch64__) && !defined(__APPLE__)) || defined(__arm__) || (defined(__s390__) || defined(__s390x__)))

    uint128 res {};
    res.high = lhs.high + __builtin_add_overflow(lhs.low, rhs, &res.low);

    return res;

    #else

    uint128 temp {lhs.high, lhs.low + rhs};

    if (temp.low < lhs.low)
    {
        ++temp.high;
    }

    return temp;

    #endif
}

BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr uint128 default_sub(const uint128 lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_sub(lhs, rhs))

    #if defined(BOOST_INT128_HAS_VECTORIZABLE_ADD)

    const auto new_low {lhs.low - rhs.low};
    return {lhs.high - rhs.high - static_cast<std::uint64_t>(new_low > lhs.low), new_low};

    #elif defined(BOOST_INT128_HAS_BUILTIN_SUB_OVERFLOW) && (defined(__i386__) || defined(__arm__) || (defined(__s390__) || defined(__s390x__)))

    uint128 res {};
    res.high = lhs.high - rhs.high - __builtin_sub_overflow(lhs.low, rhs.low, &res.low);

    return res;

    #elif (defined(__x86_64__) || (defined(__aarch64__) && !defined(__APPLE__))) && !defined(_MSC_VER) && defined(BOOST_INT128_HAS_INT128)

    return static_cast<uint128>(static_cast<detail::builtin_u128>(lhs) - static_cast<detail::builtin_u128>(rhs));

    #else

    uint128 temp {lhs.high - rhs.high, lhs.low - rhs.low};

    // Check for carry
    if (lhs.low < rhs.low)
    {
        --temp.high;
    }

    return temp;

    #endif
}

BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr uint128 default_sub(const uint128 lhs, const std::uint64_t rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_sub(lhs, uint128{UINT64_C(0), rhs}))

    #if defined(BOOST_INT128_HAS_BUILTIN_SUB_OVERFLOW) && (defined(__i386__) || (defined(__aarch64__) && !defined(__APPLE__)) || defined(__arm__) || (defined(__s390__) || defined(__s390x__)))

    uint128 res {};
    res.high = lhs.high - __builtin_sub_overflow(lhs.low, rhs, &res.low);

    return res;

    #else

    uint128 temp {lhs.high, lhs.low - rhs};

    // Check for carry
    if (lhs.low < rhs)
    {
        --temp.high;
    }

    return temp;

    #endif
}

} // namespace impl

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4146)
#endif

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator+(const uint128 lhs, const SignedInteger rhs) noexcept
{
    return rhs < 0 ? impl::default_sub(lhs, -static_cast<std::uint64_t>(rhs)) :
                     impl::default_add(lhs, static_cast<std::uint64_t>(rhs));
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator+(const SignedInteger lhs, const uint128 rhs) noexcept
{
    return lhs < 0 ? impl::default_sub(rhs, -static_cast<std::uint64_t>(lhs)) :
                     impl::default_add(rhs, static_cast<std::uint64_t>(lhs));
}

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator+(const uint128 lhs, const UnsignedInteger rhs) noexcept
{
    return impl::default_add(lhs, static_cast<std::uint64_t>(rhs));
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator+(const UnsignedInteger lhs, const uint128 rhs) noexcept
{
    return impl::default_add(rhs, static_cast<std::uint64_t>(lhs));
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 operator+(BOOST_INT128_SIZE_ARG(uint128) lhs, BOOST_INT128_SIZE_ARG(uint128) rhs) noexcept
{
    return impl::default_add(lhs, rhs);
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator+(const uint128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return impl::default_add(lhs, static_cast<uint128>(rhs));
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator+(const detail::builtin_i128 lhs, const uint128 rhs) noexcept
{
    return impl::default_add(static_cast<uint128>(lhs), rhs);
}


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator+(const uint128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return impl::default_add(lhs, static_cast<uint128>(rhs));
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator+(const detail::builtin_u128 lhs, const uint128 rhs) noexcept
{
    return impl::default_add(static_cast<uint128>(lhs), rhs);
}

#endif // BOOST_INT128_HAS_INT128

template <BOOST_INT128_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128& uint128::operator+=(const Integer rhs) noexcept
{
    *this = *this + rhs;
    return *this;
}

BOOST_INT128_HOST_DEVICE constexpr uint128& uint128::operator+=(const uint128 rhs) noexcept
{
    *this = *this + rhs;
    return *this;
}

#ifdef BOOST_INT128_HAS_MSVC_INT128

template <BOOST_INT128_128BIT_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE inline uint128& uint128::operator+=(const Integer rhs) noexcept
{
    *this = *this + rhs;
    return *this;
}

#endif // BOOST_INT128_HAS_MSVC_INT128


//=====================================
// Subtraction Operator
//=====================================

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4146)
#endif

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator-(const uint128 lhs, const SignedInteger rhs) noexcept
{
    return rhs < 0 ? impl::default_add(lhs, -static_cast<std::uint64_t>(rhs)) :
                     impl::default_sub(lhs, static_cast<std::uint64_t>(rhs));
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator-(const SignedInteger lhs, const uint128 rhs) noexcept
{
    return lhs < 0 ? impl::default_sub(-rhs, -static_cast<std::uint64_t>(lhs)) :
                     impl::default_add(-rhs, static_cast<std::uint64_t>(lhs));
}

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator-(const uint128 lhs, const UnsignedInteger rhs) noexcept
{
    return impl::default_sub(lhs, static_cast<std::uint64_t>(rhs));
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator-(const UnsignedInteger lhs, const uint128 rhs) noexcept
{
    return impl::default_add(-rhs, static_cast<std::uint64_t>(lhs));
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 operator-(BOOST_INT128_SIZE_ARG(uint128) lhs, BOOST_INT128_SIZE_ARG(uint128) rhs) noexcept
{
    return impl::default_sub(lhs, rhs);
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator-(const uint128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs - static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator-(const detail::builtin_i128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) - rhs;
}


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator-(const uint128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return lhs - static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator-(const detail::builtin_u128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) - rhs;
}

#endif // BOOST_INT128_HAS_INT128

template <BOOST_INT128_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128& uint128::operator-=(const Integer rhs) noexcept
{
    *this = *this - rhs;
    return *this;
}

BOOST_INT128_HOST_DEVICE constexpr uint128& uint128::operator-=(const uint128 rhs) noexcept
{
    *this = *this - rhs;
    return *this;
}

#ifdef BOOST_INT128_HAS_MSVC_INT128

template <BOOST_INT128_128BIT_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE inline uint128& uint128::operator-=(const Integer rhs) noexcept
{
    *this = *this - rhs;
    return *this;
}

#endif // BOOST_INT128_HAS_MSVC_INT128

//=====================================
// Multiplication Operator
//=====================================

#if defined(__GNUC__) && __GNUC__ >= 8
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wclass-memaccess"
#endif

namespace detail {

#if defined(_M_AMD64) && !defined(__GNUC__)

BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE uint128 msvc_mul(const uint128 lhs, const uint128 rhs) noexcept
{
    uint128 result {};
    result.low = _umul128(lhs.low, rhs.low, &result.high);
    result.high += lhs.low * rhs.high;
    result.high += lhs.high * rhs.low;

    return result;
}

BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE uint128 msvc_mul(const uint128 lhs, const std::uint64_t rhs) noexcept
{
    uint128 result {};
    result.low = _umul128(lhs.low, rhs, &result.high);
    result.high += lhs.high * rhs;

    return result;
}

BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE uint128 msvc_mul(const uint128 lhs, const std::uint32_t rhs) noexcept
{
    uint128 result {};
    result.low = _umul128(lhs.low, static_cast<std::uint64_t>(rhs), &result.high);
    result.high += lhs.high * static_cast<std::uint64_t>(rhs);

    return result;
}

#elif defined(_M_ARM64) && !defined(__GNUC__)

BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE uint128 msvc_mul(const uint128 lhs, const uint128 rhs) noexcept
{
    const auto low_low{lhs.low * rhs.low};
    const auto high_low_low{__umulh(lhs.low, rhs.low)};

    const auto low_high{lhs.low * rhs.high};
    const auto high_low{lhs.high * rhs.low};

    const auto high{high_low + low_high + high_low_low};

    return {high, low_low};
}

BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE uint128 msvc_mul(const uint128 lhs, const std::uint64_t rhs) noexcept
{
    const auto low{lhs.low * rhs};
    const auto high{__umulh(lhs.low, rhs) + (lhs.high * rhs)};

    return {high, low};
}

BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE uint128 msvc_mul(const uint128 lhs, const std::uint32_t rhs) noexcept
{
    const auto low{lhs.low * rhs};
    const auto high{__umulh(lhs.low, static_cast<std::uint64_t>(rhs)) + (lhs.high * rhs)};

    return {high, low};
}

#endif // MSVC implementations

template <typename UnsignedInteger>
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr uint128 default_mul(const uint128 lhs, const UnsignedInteger rhs) noexcept
{
    #if (defined(__aarch64__) || defined(__x86_64__) || defined(__PPC__) || defined(__powerpc__)) && defined(__GNUC__) && defined(BOOST_INT128_HAS_INT128)

    #  if !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION)

    if (!BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        detail::builtin_u128 new_lhs {};
        detail::builtin_u128 new_rhs {};

        std::memcpy(&new_lhs, &lhs, sizeof(uint128));
        std::memcpy(&new_rhs, &rhs, sizeof(UnsignedInteger));

        const auto res {new_lhs * new_rhs};

        uint128 library_res {};

        std::memcpy(&library_res, &res, sizeof(uint128));

        return library_res;
    }

    #  elif defined(BOOST_INT128_HAS_INT128)
    #    define BOOST_INT128_HIDE_MUL

        return static_cast<uint128>(static_cast<detail::builtin_u128>(lhs) * static_cast<detail::builtin_u128>(rhs));

    #  endif

    // s390x intentionally falls through to the synthetic low_word_mul below. Casting to builtin_u128
    // makes GCC reconstruct the value through a vector-unit stack round-trip that is several times
    // slower, and the memcpy path is unsafe for the narrow (scalar rhs) overloads on big-endian.
    #elif (defined(_M_AMD64) || defined(_M_ARM64)) && !defined(__GNUC__) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION)

    if (!BOOST_INT128_IS_CONSTANT_EVALUATED(lhs))
    {
        return msvc_mul(lhs, rhs);
    }

    #elif defined(BOOST_INT128_HAS_INT128) && !defined(__s390__) && !defined(__s390x__)
    #  define BOOST_INT128_HIDE_MUL

    return static_cast<uint128>(static_cast<detail::builtin_u128>(lhs) * static_cast<detail::builtin_u128>(rhs));

    #endif

    // We need to hide this if we use a non-const eval method above to avoid a litany of cross-platform warnings
    #ifndef BOOST_INT128_HIDE_MUL

    return low_word_mul<uint128>(lhs, rhs);

    #else
    #undef BOOST_INT128_HIDE_MUL
    #endif //BOOST_INT128_HIDE_MUL
}

} // namespace detail

#if defined(__GNUC__) && __GNUC__ >= 8
#  pragma GCC diagnostic pop
#endif

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4146)
#endif

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator*(const uint128 lhs, const SignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_mul_scalar(lhs, rhs))

    using eval_type = detail::evaluation_type_t<SignedInteger>;

    const auto abs_rhs {rhs < 0 ? -static_cast<eval_type>(rhs) : static_cast<eval_type>(rhs)};
    const auto res {detail::default_mul(lhs, abs_rhs)};

    return rhs < 0 ? -res : res;
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator*(const SignedInteger lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_mul_scalar(rhs, lhs))

    using eval_type = detail::evaluation_type_t<SignedInteger>;

    const auto abs_lhs {lhs < 0 ? -static_cast<eval_type>(lhs) : static_cast<eval_type>(lhs)};
    const auto res {detail::default_mul(rhs, abs_lhs)};

    return lhs < 0 ? -res : res;
}

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator*(const uint128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_mul_scalar(lhs, rhs))

    return detail::default_mul(lhs, static_cast<std::uint64_t>(rhs));
}

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator*(const UnsignedInteger lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_mul_scalar(rhs, lhs))

    return detail::default_mul(rhs, static_cast<std::uint64_t>(lhs));
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 operator*(BOOST_INT128_SIZE_ARG(uint128) lhs, BOOST_INT128_SIZE_ARG(uint128) rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_mul(lhs, rhs))

    return detail::default_mul(lhs, rhs);
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator*(const uint128 lhs, const detail::builtin_i128 rhs) noexcept
{
    const detail::builtin_u128 rhs_bits {static_cast<detail::builtin_u128>(rhs)};
    #ifdef BOOST_INT128_HAS_MSVC_INT128
    const bool rhs_negative {static_cast<std::int64_t>(static_cast<std::uint64_t>(boost::int128_detail::builtin128_shr_u(rhs_bits, 64U))) < 0};
    #else
    const bool rhs_negative {static_cast<std::int64_t>(static_cast<std::uint64_t>(rhs_bits >> static_cast<detail::builtin_u128>(64U))) < 0};
    #endif
    const uint128 rhs_u {rhs_bits};
    const uint128 abs_rhs {rhs_negative ? -rhs_u : rhs_u};
    const uint128 res {lhs * abs_rhs};

    return rhs_negative ? -res : res;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator*(const detail::builtin_i128 lhs, const uint128 rhs) noexcept
{
    const detail::builtin_u128 lhs_bits {static_cast<detail::builtin_u128>(lhs)};
    #ifdef BOOST_INT128_HAS_MSVC_INT128
    const bool lhs_negative {static_cast<std::int64_t>(static_cast<std::uint64_t>(boost::int128_detail::builtin128_shr_u(lhs_bits, 64U))) < 0};
    #else
    const bool lhs_negative {static_cast<std::int64_t>(static_cast<std::uint64_t>(lhs_bits >> static_cast<detail::builtin_u128>(64U))) < 0};
    #endif
    const uint128 lhs_u {lhs_bits};
    const uint128 abs_lhs {lhs_negative ? -lhs_u : lhs_u};
    const uint128 res {abs_lhs * rhs};

    return lhs_negative ? -res : res;
}


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator*(const uint128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return lhs * static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator*(const detail::builtin_u128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) * rhs;
}

#endif // BOOST_INT128_HAS_INT128

template <BOOST_INT128_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128& uint128::operator*=(const Integer rhs) noexcept
{
    *this = *this * rhs;
    return *this;
}

BOOST_INT128_HOST_DEVICE constexpr uint128& uint128::operator*=(const uint128 rhs) noexcept
{
    *this = *this * rhs;
    return *this;
}

#ifdef BOOST_INT128_HAS_MSVC_INT128

template <BOOST_INT128_128BIT_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE inline uint128& uint128::operator*=(const Integer rhs) noexcept
{
    *this = *this * rhs;
    return *this;
}

#endif // BOOST_INT128_HAS_MSVC_INT128

//=====================================
// Division Operator
//=====================================

// For div we need forward declarations since we mix and match the arguments
BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator/(uint128 lhs, SignedInteger rhs) noexcept;

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator/(SignedInteger lhs, uint128 rhs) noexcept;

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator/(uint128 lhs, UnsignedInteger rhs) noexcept;

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator/(UnsignedInteger lhs, uint128 rhs) noexcept;

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 operator/(BOOST_INT128_SIZE_ARG(uint128) lhs, BOOST_INT128_SIZE_ARG(uint128) rhs) noexcept;

template <BOOST_INT128_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator/(const uint128 lhs, const SignedInteger rhs) noexcept
{
    using eval_type = detail::evaluation_type_t<SignedInteger>;
    return rhs < 0 ? lhs / static_cast<uint128>(rhs) : lhs / static_cast<eval_type>(rhs);
}

template <BOOST_INT128_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator/(const SignedInteger lhs, const uint128 rhs) noexcept
{
    using eval_type = detail::evaluation_type_t<SignedInteger>;
    return lhs < 0 ? static_cast<uint128>(lhs) / rhs : static_cast<eval_type>(lhs) / rhs;
}

template <BOOST_INT128_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator/(const uint128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, lhs / static_cast<uint128>(rhs))

    using eval_type = detail::evaluation_type_t<UnsignedInteger>;

    if (BOOST_INT128_UNLIKELY(rhs == 0U))
    {
        // Division or remainder by zero is undefined behavior for the builtin __int128 types (a hardware trap). We match that: marking it unreachable keeps codegen branch-free and vectorizable.
        BOOST_INT128_UNREACHABLE;
    }

    if (lhs < rhs)
    {
        return {0, 0};
    }

    uint128 quotient {};

    detail::one_word_div(lhs, static_cast<eval_type>(rhs), quotient);

    return quotient;
}

template <BOOST_INT128_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator/(const UnsignedInteger lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, static_cast<uint128>(lhs) / rhs)

    using eval_type = detail::evaluation_type_t<UnsignedInteger>;

    if (BOOST_INT128_UNLIKELY(rhs == 0U))
    {
        // Division or remainder by zero is undefined behavior for the builtin __int128 types (a hardware trap). We match that: marking it unreachable keeps codegen branch-free and vectorizable.
        BOOST_INT128_UNREACHABLE;
    }

    if (lhs < rhs)
    {
        return {0, 0};
    }

    return {0, static_cast<eval_type>(lhs) / rhs.low};
}

BOOST_INT128_HOST_DEVICE constexpr uint128 operator/(BOOST_INT128_SIZE_ARG(uint128) lhs, BOOST_INT128_SIZE_ARG(uint128) rhs) noexcept
{
    if (BOOST_INT128_UNLIKELY(rhs == 0U))
    {
        // Division or remainder by zero is undefined behavior for the builtin __int128 types (a hardware trap). We match that: marking it unreachable keeps codegen branch-free and vectorizable.
        BOOST_INT128_UNREACHABLE;
    }

    BOOST_INT128_SIZE_RETURN(lhs, detail::size_div<false>(lhs, rhs))

    if (lhs < rhs)
    {
        return {0, 0};
    }

    // A divisor that fits in 64 bits is handled by the hardware-accelerated narrow path. This
    // beats the native 128/128 divide for this common case on every platform (it avoids the
    // out-of-line __udivti3 call on GCC/Clang and uses divq / _udiv128 directly where present).
    if (rhs.high == 0U)
    {
        if (lhs.high == 0U)
        {
            return {0, lhs.low / rhs.low};
        }

        uint128 quotient {};
        detail::one_word_div(lhs, rhs.low, quotient);
        return quotient;
    }

    #if defined(BOOST_INT128_HAS_INT128) && !defined(__s390__) && !defined(__s390x__)

    return static_cast<uint128>(static_cast<detail::builtin_u128>(lhs) / static_cast<detail::builtin_u128>(rhs));

    #else

    return detail::knuth_div(lhs, rhs);

    #endif
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator/(const uint128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return lhs / static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator/(const detail::builtin_u128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) / rhs;
}


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator/(const uint128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs / static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator/(const detail::builtin_i128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) / rhs;
}


#endif // BOOST_INT128_HAS_INT128

template <BOOST_INT128_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128& uint128::operator/=(const Integer rhs) noexcept
{
    *this = *this / rhs;
    return *this;
}

BOOST_INT128_HOST_DEVICE constexpr uint128& uint128::operator/=(const uint128 rhs) noexcept
{
    *this = *this / rhs;
    return *this;
}

#ifdef BOOST_INT128_HAS_MSVC_INT128

template <BOOST_INT128_128BIT_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE inline uint128& uint128::operator/=(const Integer rhs) noexcept
{
    *this = *this / rhs;
    return *this;
}

#endif // BOOST_INT128_HAS_MSVC_INT128

#if defined(__clang__)
#  pragma clang diagnostic pop
#elif defined(__GNUC__)
#  pragma GCC diagnostic pop
#endif

//=====================================
// Modulo Operator
//=====================================

// For div we need forward declarations since we mix and match the arguments
BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator%(uint128 lhs, SignedInteger rhs) noexcept;

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator%(SignedInteger lhs, uint128 rhs) noexcept;

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator%(uint128 lhs, UnsignedInteger rhs) noexcept;

BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator%(UnsignedInteger lhs, uint128 rhs) noexcept;

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 operator%(BOOST_INT128_SIZE_ARG(uint128) lhs, BOOST_INT128_SIZE_ARG(uint128) rhs) noexcept;

template <BOOST_INT128_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator%(const uint128 lhs, const SignedInteger rhs) noexcept
{
    using eval_type = detail::evaluation_type_t<SignedInteger>;
    return rhs < 0 ? lhs % static_cast<uint128>(rhs) : lhs % static_cast<eval_type>(rhs);
}

template <BOOST_INT128_SIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator%(const SignedInteger lhs, const uint128 rhs) noexcept
{
    using eval_type = detail::evaluation_type_t<SignedInteger>;
    return lhs < 0 ? static_cast<uint128>(lhs) % rhs : static_cast<eval_type>(lhs) % rhs;
}

template <BOOST_INT128_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator%(const uint128 lhs, const UnsignedInteger rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(lhs, lhs % static_cast<uint128>(rhs))

    using eval_type = detail::evaluation_type_t<UnsignedInteger>;

    if (BOOST_INT128_UNLIKELY(rhs == 0U))
    {
        // Division or remainder by zero is undefined behavior for the builtin __int128 types (a hardware trap). We match that: marking it unreachable keeps codegen branch-free and vectorizable.
        BOOST_INT128_UNREACHABLE;
    }

    if (lhs.high != 0)
    {
        uint128 quotient {};
        uint128 remainder {};

        detail::one_word_div(lhs, static_cast<eval_type>(rhs), quotient, remainder);

        return remainder;
    }
    else
    {
        return {0, lhs.low % rhs};
    }
}

template <BOOST_INT128_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator%(const UnsignedInteger lhs, const uint128 rhs) noexcept
{
    BOOST_INT128_SIZE_RETURN(rhs, static_cast<uint128>(lhs) % rhs)

    using eval_type = detail::evaluation_type_t<UnsignedInteger>;

    if (BOOST_INT128_UNLIKELY(rhs == 0U))
    {
        // Division or remainder by zero is undefined behavior for the builtin __int128 types (a hardware trap). We match that: marking it unreachable keeps codegen branch-free and vectorizable.
        BOOST_INT128_UNREACHABLE;
    }
    else if (rhs > lhs)
    {
        return lhs;
    }

    return {0, static_cast<eval_type>(lhs) % rhs.low};
}

BOOST_INT128_HOST_DEVICE constexpr uint128 operator%(BOOST_INT128_SIZE_ARG(uint128) lhs, BOOST_INT128_SIZE_ARG(uint128) rhs) noexcept
{
    if (BOOST_INT128_UNLIKELY(rhs == 0U))
    {
        // Division or remainder by zero is undefined behavior for the builtin __int128 types (a hardware trap). We match that: marking it unreachable keeps codegen branch-free and vectorizable.
        BOOST_INT128_UNREACHABLE;
    }
    BOOST_INT128_SIZE_RETURN(lhs, detail::size_mod<false>(lhs, rhs))

    if (rhs > lhs)
    {
        return lhs;
    }

    // A divisor that fits in 64 bits is handled by the hardware-accelerated narrow path, which
    // beats the native 128/128 divide for this common case on every platform.
    if (rhs.high == 0U)
    {
        if (lhs.high == 0U)
        {
            return {0, lhs.low % rhs.low};
        }

        uint128 quotient {};
        uint128 remainder {};
        detail::one_word_div(lhs, rhs.low, quotient, remainder);
        return remainder;
    }

    #if defined(BOOST_INT128_HAS_INT128) && !defined(__s390__) && !defined(__s390x__)

    return static_cast<uint128>(static_cast<detail::builtin_u128>(lhs) % static_cast<detail::builtin_u128>(rhs));

    #else

    uint128 remainder {};
    detail::knuth_div(lhs, rhs, remainder);
    return remainder;

    #endif
}

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator%(const uint128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return lhs % static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator%(const detail::builtin_u128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) % rhs;
}


BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator%(const uint128 lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs % static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator%(const detail::builtin_i128 lhs, const uint128 rhs) noexcept
{
    return static_cast<uint128>(lhs) % rhs;
}


#endif // BOOST_INT128_HAS_INT128

template <BOOST_INT128_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE constexpr uint128& uint128::operator%=(const Integer rhs) noexcept
{
    *this = *this % rhs;
    return *this;
}

BOOST_INT128_HOST_DEVICE constexpr uint128& uint128::operator%=(const uint128 rhs) noexcept
{
    *this = *this % rhs;
    return *this;
}

#ifdef BOOST_INT128_HAS_MSVC_INT128

template <BOOST_INT128_128BIT_INTEGER_CONCEPT>
BOOST_INT128_HOST_DEVICE inline uint128& uint128::operator%=(const Integer rhs) noexcept
{
    * this = *this % rhs;
    return *this;
}

#endif // BOOST_INT128_HAS_MSVC_INT128

//=====================================
// Built-in Integer Compound Assignment
//=====================================

// Compound assignment with a built-in integer on the left.
// The builtin applies the operation to the common type of the two operands and converts
// the result back to the type of the left operand, so each of these is the binary operator
// above followed by that conversion, which matches what the builtin 128-bit integer does.
// detail/traits.hpp defines which types Integer may be

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4804) // Unsafe use of type bool in operation
#endif

#define BOOST_INT128_DETAIL_U128_INTEGER_COMPOUND_OP(op, compound_op)                                          \
    BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_INTEGER_CONCEPT>                                      \
    BOOST_INT128_HOST_DEVICE constexpr Integer& operator compound_op(Integer& lhs, const uint128 rhs) noexcept \
    {                                                                                                          \
        lhs = static_cast<Integer>(lhs op rhs);                                                                \
        return lhs;                                                                                            \
    }

BOOST_INT128_DETAIL_U128_INTEGER_COMPOUND_OP(|, |=)
BOOST_INT128_DETAIL_U128_INTEGER_COMPOUND_OP(&, &=)
BOOST_INT128_DETAIL_U128_INTEGER_COMPOUND_OP(^, ^=)
BOOST_INT128_DETAIL_U128_INTEGER_COMPOUND_OP(+, +=)
BOOST_INT128_DETAIL_U128_INTEGER_COMPOUND_OP(-, -=)
BOOST_INT128_DETAIL_U128_INTEGER_COMPOUND_OP(*, *=)
BOOST_INT128_DETAIL_U128_INTEGER_COMPOUND_OP(/, /=)
BOOST_INT128_DETAIL_U128_INTEGER_COMPOUND_OP(%, %=)

// The shifts take the value from the left operand alone, so only the count comes from rhs
BOOST_INT128_DETAIL_U128_INTEGER_COMPOUND_OP(<<, <<=)
BOOST_INT128_DETAIL_U128_INTEGER_COMPOUND_OP(>>, >>=)

#undef BOOST_INT128_DETAIL_U128_INTEGER_COMPOUND_OP

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

//=====================================
// Floating Point Operators
//=====================================

// The usual arithmetic conversions convert the integer operand to the floating point type
// before the operation is applied, so each of these computes exactly what the builtin
// 128-bit integer computes for the same expression.
// detail/traits.hpp defines which types Float may be

#ifdef __GNUC__
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wfloat-equal"
#elif defined(__clang__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wfloat-equal"
#endif

#define BOOST_INT128_DETAIL_U128_FLOAT_BINARY_OP(op, return_type)                                       \
    BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>                         \
    BOOST_INT128_HOST_DEVICE constexpr return_type operator op(const uint128 lhs, const Float rhs) noexcept \
    {                                                                                                    \
        return static_cast<Float>(lhs) op rhs;                                                           \
    }                                                                                                    \
                                                                                                         \
    BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>                         \
    BOOST_INT128_HOST_DEVICE constexpr return_type operator op(const Float lhs, const uint128 rhs) noexcept \
    {                                                                                                    \
        return lhs op static_cast<Float>(rhs);                                                           \
    }

BOOST_INT128_DETAIL_U128_FLOAT_BINARY_OP(+, Float)
BOOST_INT128_DETAIL_U128_FLOAT_BINARY_OP(-, Float)
BOOST_INT128_DETAIL_U128_FLOAT_BINARY_OP(*, Float)
BOOST_INT128_DETAIL_U128_FLOAT_BINARY_OP(/, Float)

BOOST_INT128_DETAIL_U128_FLOAT_BINARY_OP(==, bool)
BOOST_INT128_DETAIL_U128_FLOAT_BINARY_OP(!=, bool)
BOOST_INT128_DETAIL_U128_FLOAT_BINARY_OP(<, bool)
BOOST_INT128_DETAIL_U128_FLOAT_BINARY_OP(<=, bool)
BOOST_INT128_DETAIL_U128_FLOAT_BINARY_OP(>, bool)
BOOST_INT128_DETAIL_U128_FLOAT_BINARY_OP(>=, bool)

// Mixing an integer and a floating point type yields a partial ordering because of NaN
#ifdef BOOST_INT128_HAS_SPACESHIP_OPERATOR

BOOST_INT128_DETAIL_U128_FLOAT_BINARY_OP(<=>, std::partial_ordering)

#endif // BOOST_INT128_HAS_SPACESHIP_OPERATOR

#undef BOOST_INT128_DETAIL_U128_FLOAT_BINARY_OP

// Compound assignment converts the result back to uint128, truncating toward zero.
// A result that is NaN or outside the range of the type saturates as the floating point
// constructor does, rather than being undefined as it is for the builtin

#define BOOST_INT128_DETAIL_U128_FLOAT_COMPOUND_OP(op, compound_op)                                     \
    template <BOOST_INT128_FLOATING_POINT_CONCEPT>                                                       \
    BOOST_INT128_HOST_DEVICE constexpr uint128& uint128::operator compound_op(const Float rhs) noexcept   \
    {                                                                                                    \
        *this = static_cast<uint128>(static_cast<Float>(*this) op rhs);                                   \
        return *this;                                                                                     \
    }                                                                                                    \
                                                                                                         \
    BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>                         \
    BOOST_INT128_HOST_DEVICE constexpr Float& operator compound_op(Float& lhs, const uint128 rhs) noexcept \
    {                                                                                                    \
        lhs compound_op static_cast<Float>(rhs);                                                          \
        return lhs;                                                                                       \
    }

BOOST_INT128_DETAIL_U128_FLOAT_COMPOUND_OP(+, +=)
BOOST_INT128_DETAIL_U128_FLOAT_COMPOUND_OP(-, -=)
BOOST_INT128_DETAIL_U128_FLOAT_COMPOUND_OP(*, *=)
BOOST_INT128_DETAIL_U128_FLOAT_COMPOUND_OP(/, /=)

#undef BOOST_INT128_DETAIL_U128_FLOAT_COMPOUND_OP

#ifdef __GNUC__
#  pragma GCC diagnostic pop
#elif defined(__clang__)
#  pragma clang diagnostic pop
#endif

// The builtin allows no floating point operand for the modulo, bitwise and shift operators.
// Deleting them keeps that a compile error here, rather than letting the implicit floating
// point constructor silently truncate the operand

#define BOOST_INT128_DETAIL_U128_FLOAT_DELETED_OP(op)                                                   \
    BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>                         \
    BOOST_INT128_HOST_DEVICE uint128 operator op(uint128 lhs, Float rhs) = delete;                        \
                                                                                                         \
    BOOST_INT128_EXPORT template <BOOST_INT128_DEFAULTED_FLOATING_POINT_CONCEPT>                         \
    BOOST_INT128_HOST_DEVICE uint128 operator op(Float lhs, uint128 rhs) = delete;

BOOST_INT128_DETAIL_U128_FLOAT_DELETED_OP(%)
BOOST_INT128_DETAIL_U128_FLOAT_DELETED_OP(&)
BOOST_INT128_DETAIL_U128_FLOAT_DELETED_OP(|)
BOOST_INT128_DETAIL_U128_FLOAT_DELETED_OP(^)
BOOST_INT128_DETAIL_U128_FLOAT_DELETED_OP(<<)
BOOST_INT128_DETAIL_U128_FLOAT_DELETED_OP(>>)

#undef BOOST_INT128_DETAIL_U128_FLOAT_DELETED_OP

namespace detail {

template <bool>
class numeric_limits_impl_u128
{
public:

        // Member constants
    static constexpr bool is_specialized = true;
    static constexpr bool is_signed = false;
    static constexpr bool is_integer = true;
    static constexpr bool is_exact = true;
    static constexpr bool has_infinity = false;
    static constexpr bool has_quiet_NaN = false;
    static constexpr bool has_signaling_NaN = false;

    // C++23 deprecated the following two members
    #if defined(__GNUC__) && __cplusplus > 202002L
    #  pragma GCC diagnostic push
    #  pragma GCC diagnostic ignored "-Wdeprecated-declarations"
    #elif defined(_MSC_VER)
    #  pragma warning(push)
    #  pragma warning(disable:4996)
    #endif

    static constexpr std::float_denorm_style has_denorm = std::denorm_absent;
    static constexpr bool has_denorm_loss = false;

    #if defined(__GNUC__) && __cplusplus > 202002L
    #  pragma GCC diagnostic pop
    #elif defined(_MSC_VER)
    #  pragma warning(pop)
    #endif

    static constexpr std::float_round_style round_style = std::round_toward_zero;
    static constexpr bool is_iec559 = false;
    static constexpr bool is_bounded = true;
    static constexpr bool is_modulo = true;
    static constexpr int digits = 128;
    static constexpr int digits10 = 38;
    static constexpr int max_digits10 = 0;
    static constexpr int radix = 2;
    static constexpr int min_exponent = 0;
    static constexpr int min_exponent10 = 0;
    static constexpr int max_exponent = 0;
    static constexpr int max_exponent10 = 0;
    static constexpr bool traps = std::numeric_limits<std::uint64_t>::traps;
    static constexpr bool tinyness_before = false;

    // Member functions
    BOOST_INT128_HOST_DEVICE static constexpr auto (min)        () -> boost::int128::uint128 { return {0, 0}; }
    BOOST_INT128_HOST_DEVICE static constexpr auto lowest       () -> boost::int128::uint128 { return {0, 0}; }
    BOOST_INT128_HOST_DEVICE static constexpr auto (max)        () -> boost::int128::uint128 { return {UINT64_MAX, UINT64_MAX}; }
    BOOST_INT128_HOST_DEVICE static constexpr auto epsilon      () -> boost::int128::uint128 { return {0, 0}; }
    BOOST_INT128_HOST_DEVICE static constexpr auto round_error  () -> boost::int128::uint128 { return {0, 0}; }
    BOOST_INT128_HOST_DEVICE static constexpr auto infinity     () -> boost::int128::uint128 { return {0, 0}; }
    BOOST_INT128_HOST_DEVICE static constexpr auto quiet_NaN    () -> boost::int128::uint128 { return {0, 0}; }
    BOOST_INT128_HOST_DEVICE static constexpr auto signaling_NaN() -> boost::int128::uint128 { return {0, 0}; }
    BOOST_INT128_HOST_DEVICE static constexpr auto denorm_min   () -> boost::int128::uint128 { return {0, 0}; }
};

#if !defined(__cpp_inline_variables) || __cpp_inline_variables < 201606L

template <bool b> constexpr bool numeric_limits_impl_u128<b>::is_specialized;
template <bool b> constexpr bool numeric_limits_impl_u128<b>::is_signed;
template <bool b> constexpr bool numeric_limits_impl_u128<b>::is_integer;
template <bool b> constexpr bool numeric_limits_impl_u128<b>::is_exact;
template <bool b> constexpr bool numeric_limits_impl_u128<b>::has_infinity;
template <bool b> constexpr bool numeric_limits_impl_u128<b>::has_quiet_NaN;
template <bool b> constexpr bool numeric_limits_impl_u128<b>::has_signaling_NaN;

// These members were deprecated in C++23; suppress the deprecation warning rather
// than dropping the definitions.
#if defined(__GNUC__) && __cplusplus > 202002L
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#elif defined(_MSC_VER)
#  pragma warning(push)
#  pragma warning(disable:4996)
#endif

template <bool b> constexpr std::float_denorm_style numeric_limits_impl_u128<b>::has_denorm;
template <bool b> constexpr bool numeric_limits_impl_u128<b>::has_denorm_loss;

#if defined(__GNUC__) && __cplusplus > 202002L
#  pragma GCC diagnostic pop
#elif defined(_MSC_VER)
#  pragma warning(pop)
#endif

template <bool b> constexpr std::float_round_style numeric_limits_impl_u128<b>::round_style;
template <bool b> constexpr bool numeric_limits_impl_u128<b>::is_iec559;
template <bool b> constexpr bool numeric_limits_impl_u128<b>::is_bounded;
template <bool b> constexpr bool numeric_limits_impl_u128<b>::is_modulo;
template <bool b> constexpr int numeric_limits_impl_u128<b>::digits;
template <bool b> constexpr int numeric_limits_impl_u128<b>::digits10;
template <bool b> constexpr int numeric_limits_impl_u128<b>::max_digits10;
template <bool b> constexpr int numeric_limits_impl_u128<b>::radix;
template <bool b> constexpr int numeric_limits_impl_u128<b>::min_exponent;
template <bool b> constexpr int numeric_limits_impl_u128<b>::min_exponent10;
template <bool b> constexpr int numeric_limits_impl_u128<b>::max_exponent;
template <bool b> constexpr int numeric_limits_impl_u128<b>::max_exponent10;
template <bool b> constexpr bool numeric_limits_impl_u128<b>::traps;
template <bool b> constexpr bool numeric_limits_impl_u128<b>::tinyness_before;

#endif // !defined(__cpp_inline_variables) || __cpp_inline_variables < 201606L


} // namespace detail

} // namespace int128
} // namespace boost

namespace std {

#ifdef __clang__
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wmismatched-tags"
#endif

template <>
class numeric_limits<boost::int128::uint128> :
    public boost::int128::detail::numeric_limits_impl_u128<true> {};

#ifdef __clang__
#  pragma clang diagnostic pop
#endif

} // namespace std

#endif //BOOST_INT128_DETAIL_UINT128_IMP_HPP
// ===== END boost/int128/detail/uint128_imp.hpp =====
// ===== BEGIN boost/int128/detail/conversions.hpp =====
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_CONVERSIONS_HPP
#define BOOST_INT128_CONVERSIONS_HPP

// [amalgamate] skipped duplicate include of boost/int128/detail/int128_imp.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/uint128_imp.hpp

namespace boost {
namespace int128 {

namespace detail {

template <typename T>
struct valid_overload
{
    static constexpr bool value = std::is_same<T, uint128>::value || std::is_same<T, int128>::value;
};

template <typename T>
BOOST_INT128_INLINE_CONSTEXPR bool is_valid_overload_v = valid_overload<T>::value;

} // namespace detail

#if BOOST_INT128_ENDIAN_LITTLE_BYTE

BOOST_INT128_HOST_DEVICE constexpr int128::int128(const uint128& v) noexcept : low {v.low}, high {v.high} {}

BOOST_INT128_HOST_DEVICE constexpr uint128::uint128(const int128& v) noexcept : low {v.low}, high {v.high} {}

#else

BOOST_INT128_HOST_DEVICE constexpr int128::int128(const uint128& v) noexcept : high {v.high}, low {v.low} {}

BOOST_INT128_HOST_DEVICE constexpr uint128::uint128(const int128& v) noexcept : high {v.high}, low {v.low} {}

#endif // BOOST_INT128_ENDIAN_LITTLE_BYTE

//=====================================
// Comparison Operators
//=====================================

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable: 4127)
#endif

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool operator==(const T lhs, const U rhs) noexcept
{
    return static_cast<uint128>(lhs) == static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool operator!=(const T lhs, const U rhs) noexcept
{
    return static_cast<uint128>(lhs) != static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool operator<(const T lhs, const U rhs) noexcept
{
    return static_cast<uint128>(lhs) < static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool operator<=(const T lhs, const U rhs) noexcept
{
    return static_cast<uint128>(lhs) <= static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool operator>(const T lhs, const U rhs) noexcept
{
    return static_cast<uint128>(lhs) > static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool operator>=(const T lhs, const U rhs) noexcept
{
    return static_cast<uint128>(lhs) >= static_cast<uint128>(rhs);
}

#ifdef BOOST_INT128_HAS_SPACESHIP_OPERATOR

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr std::strong_ordering operator<=>(const T lhs, const U rhs) noexcept
{
    return static_cast<uint128>(lhs) <=> static_cast<uint128>(rhs);
}

#endif

//=====================================
// Arithmetic Operators
//=====================================

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator+(const T lhs, const U rhs) noexcept
{
    return static_cast<uint128>(lhs) + static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator-(const T lhs, const U rhs) noexcept
{
    return static_cast<uint128>(lhs) - static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator*(const T lhs, const U rhs) noexcept
{
    return static_cast<uint128>(lhs) * static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator/(const T lhs, const U rhs) noexcept
{
    return static_cast<uint128>(lhs) / static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator%(const T lhs, const U rhs) noexcept
{
    return static_cast<uint128>(lhs) % static_cast<uint128>(rhs);
}

//=====================================
// Cross-type Bitwise Operators
//=====================================

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator|(const T lhs, const U rhs) noexcept
{
    return static_cast<uint128>(lhs) | static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator&(const T lhs, const U rhs) noexcept
{
    return static_cast<uint128>(lhs) & static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr uint128 operator^(const T lhs, const U rhs) noexcept
{
    return static_cast<uint128>(lhs) ^ static_cast<uint128>(rhs);
}

//=====================================
// Cross-type Shift Operators
//=====================================

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 operator<<(const int128 lhs, const uint128 rhs) noexcept
{
    return lhs << static_cast<int128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 operator<<(const uint128 lhs, const int128 rhs) noexcept
{
    return lhs << static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 operator>>(const int128 lhs, const uint128 rhs) noexcept
{
    return lhs >> static_cast<int128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 operator>>(const uint128 lhs, const int128 rhs) noexcept
{
    return lhs >> static_cast<uint128>(rhs);
}

//=====================================
// int128 with builtin unsigned __int128 comparison operators
//
// These live here (not in int128_imp.hpp) 
// to avoid C++20 rewritten-candidate ambiguity on MSVC
//=====================================

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator==(const int128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return static_cast<uint128>(lhs) == rhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator==(const detail::builtin_u128 lhs, const int128 rhs) noexcept
{
    return lhs == static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator!=(const int128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return static_cast<uint128>(lhs) != rhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator!=(const detail::builtin_u128 lhs, const int128 rhs) noexcept
{
    return lhs != static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator<(const int128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return static_cast<uint128>(lhs) < rhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator<(const detail::builtin_u128 lhs, const int128 rhs) noexcept
{
    return lhs < static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator<=(const int128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return static_cast<uint128>(lhs) <= rhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator<=(const detail::builtin_u128 lhs, const int128 rhs) noexcept
{
    return lhs <= static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator>(const int128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return static_cast<uint128>(lhs) > rhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator>(const detail::builtin_u128 lhs, const int128 rhs) noexcept
{
    return lhs > static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator>=(const int128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return static_cast<uint128>(lhs) >= rhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR bool operator>=(const detail::builtin_u128 lhs, const int128 rhs) noexcept
{
    return lhs >= static_cast<uint128>(rhs);
}

#endif // BOOST_INT128_HAS_INT128

//=====================================
// int128 with builtin unsigned __int128 binary operators
//=====================================

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator|(const int128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return static_cast<uint128>(lhs) | rhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator|(const detail::builtin_u128 lhs, const int128 rhs) noexcept
{
    return lhs | static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator&(const int128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return static_cast<uint128>(lhs) & rhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator&(const detail::builtin_u128 lhs, const int128 rhs) noexcept
{
    return lhs & static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator^(const int128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return static_cast<uint128>(lhs) ^ rhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator^(const detail::builtin_u128 lhs, const int128 rhs) noexcept
{
    return lhs ^ static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator+(const int128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return static_cast<uint128>(lhs) + rhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator+(const detail::builtin_u128 lhs, const int128 rhs) noexcept
{
    return lhs + static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator-(const int128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return static_cast<uint128>(lhs) - rhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator-(const detail::builtin_u128 lhs, const int128 rhs) noexcept
{
    return lhs - static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator*(const int128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return static_cast<uint128>(lhs) * rhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator*(const detail::builtin_u128 lhs, const int128 rhs) noexcept
{
    return lhs * static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator/(const int128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return static_cast<uint128>(lhs) / rhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator/(const detail::builtin_u128 lhs, const int128 rhs) noexcept
{
    return lhs / static_cast<uint128>(rhs);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator%(const int128 lhs, const detail::builtin_u128 rhs) noexcept
{
    return static_cast<uint128>(lhs) % rhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_BUILTIN_CONSTEXPR uint128 operator%(const detail::builtin_u128 lhs, const int128 rhs) noexcept
{
    return lhs % static_cast<uint128>(rhs);
}

#endif // BOOST_INT128_HAS_INT128

//=====================================
// Compound assignment onto int128 from a uint128 right operand
//=====================================

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128& operator|=(int128& lhs, const uint128& rhs) noexcept
{
    lhs = static_cast<int128>(static_cast<uint128>(lhs) | rhs);
    return lhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128& operator&=(int128& lhs, const uint128& rhs) noexcept
{
    lhs = static_cast<int128>(static_cast<uint128>(lhs) & rhs);
    return lhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128& operator^=(int128& lhs, const uint128& rhs) noexcept
{
    lhs = static_cast<int128>(static_cast<uint128>(lhs) ^ rhs);
    return lhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128& operator+=(int128& lhs, const uint128& rhs) noexcept
{
    lhs = static_cast<int128>(static_cast<uint128>(lhs) + rhs);
    return lhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128& operator-=(int128& lhs, const uint128& rhs) noexcept
{
    lhs = static_cast<int128>(static_cast<uint128>(lhs) - rhs);
    return lhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128& operator*=(int128& lhs, const uint128& rhs) noexcept
{
    lhs = static_cast<int128>(static_cast<uint128>(lhs) * rhs);
    return lhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128& operator/=(int128& lhs, const uint128& rhs) noexcept
{
    lhs = static_cast<int128>(static_cast<uint128>(lhs) / rhs);
    return lhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128& operator%=(int128& lhs, const uint128& rhs) noexcept
{
    lhs = static_cast<int128>(static_cast<uint128>(lhs) % rhs);
    return lhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128& operator<<=(int128& lhs, const uint128& rhs) noexcept
{
    lhs = lhs << rhs;
    return lhs;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128& operator>>=(int128& lhs, const uint128& rhs) noexcept
{
    lhs = lhs >> rhs;
    return lhs;
}

#ifdef _MSC_VER
#pragma warning(pop)
#endif

} // namespace int128
} // namespace boost

#endif // BOOST_INT128_CONVERSIONS_HPP
// ===== END boost/int128/detail/conversions.hpp =====

#endif // BOOST_INT128_INT128_HPP
// ===== END boost/int128/int128.hpp =====
// ===== BEGIN boost/int128/bit.hpp =====
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_BIT_HPP
#define BOOST_INT128_BIT_HPP

// [amalgamate] skipped duplicate include of boost/int128/int128.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/config.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/clz.hpp
// ===== BEGIN boost/int128/detail/ctz.hpp =====
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_DETAIL_CTZ_HPP
#define BOOST_INT128_DETAIL_CTZ_HPP

// [amalgamate] skipped duplicate include of boost/int128/detail/config.hpp

#ifndef BOOST_INT128_BUILD_MODULE

#include <limits>
#include <cstdint>

#endif

namespace boost {
namespace int128 {
namespace detail {

namespace impl {

#if BOOST_INT128_HAS_BUILTIN(__builtin_ctz) && !(defined(__CUDACC__) && defined(BOOST_INT128_ENABLE_CUDA))

constexpr int countr_impl(unsigned int x) noexcept
{
    return x ? __builtin_ctz(x) : std::numeric_limits<unsigned int>::digits;
}

constexpr int countr_impl(unsigned long x) noexcept
{
    return x ? __builtin_ctzl(x) : std::numeric_limits<unsigned long>::digits;
}

constexpr int countr_impl(unsigned long long x) noexcept
{
    return x ? __builtin_ctzll(x) : std::numeric_limits<unsigned long long>::digits;
}

#endif

#if !(defined(__CUDACC__) && defined(BOOST_INT128_ENABLE_CUDA))

BOOST_INT128_INLINE_CONSTEXPR int countr_mod37[37] = {
    32, 0, 1, 26, 2, 23, 27, 0,
    3, 16, 24, 30, 28, 11, 0, 13,
    4, 7, 17, 0, 25, 22, 31, 15,
    29, 10, 12, 6, 0, 21, 14, 9,
    5, 20, 8, 19, 18
};

#endif

#if defined(_MSC_VER) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION) && !BOOST_INT128_HAS_BUILTIN(__builtin_ctz)

#pragma warning(push)
#pragma warning(disable : 4146) // unary minus operator applied to unsigned type, result still unsigned

constexpr int countr_impl(std::uint32_t x) noexcept
{
    if (BOOST_INT128_IS_CONSTANT_EVALUATED(x))
    {
        return countr_mod37[(-x & x) % 37]; // LCOV_EXCL_LINE
    }
    else
    {
        unsigned long r {};

        if(_BitScanForward(&r, x))
        {
            return static_cast<int>(r);
        }
        else
        {
            return 32;
        }
    }
}

#pragma warning(pop)

#elif !BOOST_INT128_HAS_BUILTIN(__builtin_ctz) || (defined(__CUDACC__) && defined(BOOST_INT128_ENABLE_CUDA))

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4146) // unary minus operator applied to unsigned type, result still unsigned
#endif

BOOST_INT128_HOST_DEVICE constexpr int countr_impl(std::uint32_t x) noexcept
{
    #if defined(__CUDACC__) && defined(BOOST_INT128_ENABLE_CUDA)

    constexpr int countr_mod37[37] = {
        32, 0, 1, 26, 2, 23, 27, 0,
        3, 16, 24, 30, 28, 11, 0, 13,
        4, 7, 17, 0, 25, 22, 31, 15,
        29, 10, 12, 6, 0, 21, 14, 9,
        5, 20, 8, 19, 18
    };

    #endif

    return countr_mod37[(-x & x) % 37];
}

#ifdef _MSC_VER
#pragma warning(pop)
#endif

#endif

#if (defined(_M_AMD64) || defined(_M_ARM64)) && !defined(__GNUC__) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION) && !BOOST_INT128_HAS_BUILTIN(__builtin_ctz) && !(defined(__CUDACC__) && defined(BOOST_INT128_ENABLE_CUDA))

constexpr int countr_impl(std::uint64_t x) noexcept
{
    if (BOOST_INT128_IS_CONSTANT_EVALUATED(x))
    {
        return static_cast<std::uint32_t>(x) != 0 ? countr_impl(static_cast<std::uint32_t>(x)) : countr_impl(static_cast<std::uint32_t>(x >> 32)) + 32; // LCOV_EXCL_LINE
    }
    else
    {
        unsigned long r {};

        if(_BitScanForward64(&r, x))
        {
            return static_cast<int>(r);
        }
        else
        {
            return 64;
        }
    }
}

#elif !BOOST_INT128_HAS_BUILTIN(__builtin_ctz) || (defined(__CUDACC__) && defined(BOOST_INT128_ENABLE_CUDA))

BOOST_INT128_HOST_DEVICE constexpr int countr_impl(std::uint64_t x) noexcept
{
    return static_cast<std::uint32_t>(x) != 0 ? countr_impl(static_cast<std::uint32_t>(x)) :
                                                countr_impl(static_cast<std::uint32_t>(x >> 32)) + 32;
}

#endif

} // namespace impl

template <typename T>
BOOST_INT128_HOST_DEVICE constexpr int countr_zero(T x) noexcept
{
    static_assert(std::numeric_limits<T>::is_integer && !std::numeric_limits<T>::is_signed,
                  "Can only count with unsigned integers");

    return impl::countr_impl(x);
}

} // namespace detail
} // namespace int128
} // namespace boost

#endif // BOOST_INT128_DETAIL_CTZ_HPP
// ===== END boost/int128/detail/ctz.hpp =====

namespace boost {
namespace int128 {

namespace impl {

BOOST_INT128_HOST_DEVICE constexpr int countl_zero_impl(const uint128 x) noexcept
{
    return x.high == 0 ? 64 + detail::countl_zero(x.low) : detail::countl_zero(x.high);
}

} // namespace impl

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int countl_zero(const uint128 x) noexcept
{
    #if defined(BOOST_INT128_HAS_INT128) && !(defined(__CUDACC__) && defined(BOOST_INT128_ENABLE_CUDA)) && BOOST_INT128_HAS_BUILTIN(__builtin_clzg) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(x))
    {
        return impl::countl_zero_impl(x);
    }

    // The second argument is the result for x == 0, which is undefined without it
    return __builtin_clzg(static_cast<detail::builtin_u128>(x), 128);

    #else

    return impl::countl_zero_impl(x);

    #endif
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int countl_one(const uint128 x) noexcept
{
    return countl_zero(~x);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int bit_width(const uint128 x) noexcept
{
    return x ? 128 - countl_zero(x) : 0;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 bit_ceil(const uint128 x) noexcept
{
    // __builtin_stdc_bit_ceil not available, but this is equivalent
    return x <= 1U ? static_cast<uint128>(1) : static_cast<uint128>(2) << (127 - countl_zero(x - 1));
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 bit_floor(const uint128 x) noexcept
{
    // __builtin_stdc_bit_floor not available, but this is equivalent
    return x == 0U ? static_cast<uint128>(0) : static_cast<uint128>(1) << (127 - countl_zero(x));
}

namespace impl {

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int countr_zero_impl(const uint128 x) noexcept
{
    return x.low == 0 ? 64 + detail::countr_zero(x.high) : detail::countr_zero(x.low);
}

} // namespace impl

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int countr_zero(const uint128 x) noexcept
{
    #if defined(BOOST_INT128_HAS_INT128) && !(defined(__CUDACC__) && defined(BOOST_INT128_ENABLE_CUDA)) && BOOST_INT128_HAS_BUILTIN(__builtin_ctzg) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(x))
    {
        return impl::countr_zero_impl(x);
    }

    // The second argument is the result for x == 0, which is undefined without it
    return __builtin_ctzg(static_cast<detail::builtin_u128>(x), 128);

    #else

    return impl::countr_zero_impl(x);

    #endif
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int countr_one(const uint128 x) noexcept
{
    return countr_zero(~x);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 rotl(const uint128 x, const int s) noexcept
{
    // __builtin_stdc_rotate_left not available; negate in unsigned so s == INT_MIN is defined
    constexpr auto mask {127U};
    return x << (static_cast<unsigned>(s) & mask) | x >> ((0U - static_cast<unsigned>(s)) & mask);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 rotr(const uint128 x, const int s) noexcept
{
    // __builtin_stdc_rotate_right not available; negate in unsigned so s == INT_MIN is defined
    constexpr auto mask {127U};
    return x >> (static_cast<unsigned>(s) & mask) | x << ((0U - static_cast<unsigned>(s)) & mask);
}

namespace impl {

BOOST_int128EST_EXPORT BOOST_INT128_HOST_DEVICE constexpr int popcount_impl(std::uint64_t x) noexcept
{
    x = x - ((x >> 1U) & UINT64_C(0x5555555555555555));
    x = (x & UINT64_C(0x3333333333333333)) + ((x >> 2U) & UINT64_C(0x3333333333333333));
    x = (x + (x >> 4U)) & UINT64_C(0x0F0F0F0F0F0F0F0F);

    return static_cast<int>((x * UINT64_C(0x0101010101010101)) >> 56U);
}

// The exact-match overload above is selected for the 64-bit halves
BOOST_int128EST_EXPORT BOOST_INT128_HOST_DEVICE constexpr int popcount_impl(const uint128 x) noexcept
{
    return popcount_impl(x.high) + popcount_impl(x.low);
}

} // namespace impl

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int popcount(const uint128 x) noexcept
{
    #if defined(BOOST_INT128_HAS_INT128) && !(defined(__CUDACC__) && defined(BOOST_INT128_ENABLE_CUDA)) && BOOST_INT128_HAS_BUILTIN(__builtin_popcountg) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(x))
    {
        return impl::popcount_impl(x);
    }

    return __builtin_popcountg(static_cast<detail::builtin_u128>(x));

    #elif BOOST_INT128_HAS_BUILTIN(__builtin_popcountll) && !(defined(__CUDACC__) && defined(BOOST_INT128_ENABLE_CUDA))

    return __builtin_popcountll(x.high) + __builtin_popcountll(x.low);

    #elif defined(_M_AMD64) && !defined(__GNUC__) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(x))
    {
        return impl::popcount_impl(x); // LCOV_EXCL_LINE
    }
    else
    {
        #ifdef __AVX__

        return static_cast<int>(_mm_popcnt_u64(x.high) +  _mm_popcnt_u64(x.low));

        #else

        return static_cast<int>(__popcnt64(x.high) + __popcnt64(x.low));

        #endif
    }

    #elif defined(_M_IX86) && !defined(__GNUC__) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(x))
    {
        return impl::popcount_impl(x); // LCOV_EXCL_LINE
    }
    else
    {
        #ifdef __AVX__

        return static_cast<int>(
               _mm_popcnt_u32(static_cast<unsigned>(x.high)) +
               _mm_popcnt_u32(static_cast<unsigned>(x.high >> 32U)) +
               _mm_popcnt_u32(static_cast<unsigned>(x.low)) +
               _mm_popcnt_u32(static_cast<unsigned>(x.low >> 32U)));

        #else

        return static_cast<int>(
               __popcnt(static_cast<unsigned>(x.high)) +
               __popcnt(static_cast<unsigned>(x.high >> 32U)) +
               __popcnt(static_cast<unsigned>(x.low)) +
               __popcnt(static_cast<unsigned>(x.low >> 32U)));

        #endif
    }

    #else

    return impl::popcount_impl(x);

    #endif
}

namespace impl {

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr std::uint64_t byteswap_impl(const std::uint64_t x) noexcept
{
    const auto step32 {x << 32U | x >> 32U};
    const auto step16 {(step32 & UINT64_C(0x0000FFFF0000FFFF)) << 16U | (step32 & UINT64_C(0xFFFF0000FFFF0000)) >> 16U};
    return (step16 & UINT64_C(0x00FF00FF00FF00FF)) << 8U | (step16 & UINT64_C(0xFF00FF00FF00FF00)) >> 8U;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 byteswap_impl(const uint128 x) noexcept
{
    return {byteswap_impl(x.low), byteswap_impl(x.high)};
}

} // namespace impl

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 byteswap(const uint128 x) noexcept
{
    // The whole-width builtins are deliberately ranked below the paired 64-bit form.
    // Measured today (7/29/2026) they are a regression: the 128-bit value blocks the loop vectorization
    // the paired __builtin_bswap64 receives, costing up to 1.5x on arm64, and on x86-64 both
    // forms emit identical code. Revisit if the codegen improves.
    #if BOOST_INT128_HAS_BUILTIN(__builtin_bswap64) && !(defined(__CUDACC__) && defined(BOOST_INT128_ENABLE_CUDA))

    return {__builtin_bswap64(x.low), __builtin_bswap64(x.high)};

    // __builtin_bswapg is clang-only (LLVM 22.1) and __builtin_bswap128 is GCC-only (GCC 11),
    // so at most one of the two whole-width branches is ever live
    #elif defined(BOOST_INT128_HAS_INT128) && !(defined(__CUDACC__) && defined(BOOST_INT128_ENABLE_CUDA)) && BOOST_INT128_HAS_BUILTIN(__builtin_bswapg) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(x))
    {
        return impl::byteswap_impl(x);
    }

    return static_cast<uint128>(__builtin_bswapg(static_cast<detail::builtin_u128>(x)));

    #elif defined(BOOST_INT128_HAS_INT128) && !(defined(__CUDACC__) && defined(BOOST_INT128_ENABLE_CUDA)) && BOOST_INT128_HAS_BUILTIN(__builtin_bswap128) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(x))
    {
        return impl::byteswap_impl(x);
    }

    return static_cast<uint128>(__builtin_bswap128(static_cast<detail::builtin_u128>(x)));

    #elif defined(_MSC_VER) && !defined(BOOST_INT128_NO_CONSTEVAL_DETECTION)

    if (BOOST_INT128_IS_CONSTANT_EVALUATED(x))
    {
        return impl::byteswap_impl(x); // LCOV_EXCL_LINE
    }
    else
    {
        return {_byteswap_uint64(x.low), _byteswap_uint64(x.high)};
    }

    #else

    return impl::byteswap_impl(x);

    #endif
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr bool has_single_bit(const uint128 x) noexcept
{
    return popcount(x) == 1;
}

} // namespace int128
} // namespace boost

#endif // BOOST_INT128_BIT_HPP
// ===== END boost/int128/bit.hpp =====
// ===== BEGIN boost/int128/byte_conversions.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_BYTE_CONVERSIONS_HPP
#define BOOST_INT128_BYTE_CONVERSIONS_HPP

// [amalgamate] skipped duplicate include of boost/int128/int128.hpp
// [amalgamate] skipped duplicate include of boost/int128/bit.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/config.hpp

#ifndef BOOST_INT128_BUILD_MODULE

#include <array>
#include <cstddef>
#include <cstdint>
#include <type_traits>

#endif

namespace boost {
namespace int128 {

//=====================================
// Whole value byte order conversions
//=====================================

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 to_be(const uint128 value) noexcept
{
    #if BOOST_INT128_ENDIAN_BIG_BYTE

    return value;

    #else

    return byteswap(value);

    #endif
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 to_be(const int128 value) noexcept
{
    #if BOOST_INT128_ENDIAN_BIG_BYTE

    return value;

    #else

    // Reversing the two's complement bit pattern is the same operation for both signs
    return static_cast<int128>(byteswap(static_cast<uint128>(value)));

    #endif
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 from_be(const uint128 value) noexcept
{
    // Self-inverse
    return to_be(value);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 from_be(const int128 value) noexcept
{
    // Self-inverse
    return to_be(value);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 to_le(const uint128 value) noexcept
{
    #if BOOST_INT128_ENDIAN_LITTLE_BYTE

    return value;

    #else

    return byteswap(value);

    #endif
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 to_le(const int128 value) noexcept
{
    #if BOOST_INT128_ENDIAN_LITTLE_BYTE

    return value;

    #else

    // Reversing the two's complement bit pattern is the same operation for both signs
    return static_cast<int128>(byteswap(static_cast<uint128>(value)));

    #endif
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 from_le(const uint128 value) noexcept
{
    // Self-inverse
    return to_le(value);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 from_le(const int128 value) noexcept
{
    // Self-inverse
    return to_le(value);
}

namespace detail {

// The byte-like element types that the byte array functions operate on.
// std::byte only exists from C++17, and the library is usable from C++14.
template <typename T>
struct byte_like
{
    static constexpr bool value = std::is_same<T, char>::value ||
                                  std::is_same<T, signed char>::value ||
                                  std::is_same<T, unsigned char>::value
                                  #if defined(__cpp_lib_byte) && __cpp_lib_byte >= 201603L
                                  || std::is_same<T, std::byte>::value
                                  #endif
                                  ;
};

template <typename T>
BOOST_INT128_INLINE_CONSTEXPR bool is_byte_like_v = byte_like<T>::value;

// Reads the byte sitting at bit offset shift of a 64-bit word
template <typename ByteType>
BOOST_INT128_HOST_DEVICE constexpr ByteType extract_byte(const std::uint64_t word, const unsigned shift) noexcept
{
    return static_cast<ByteType>(static_cast<unsigned char>((word >> shift) & UINT64_C(0xFF)));
}

// Places a byte at bit offset shift of a 64-bit word
template <typename ByteType>
BOOST_INT128_HOST_DEVICE constexpr std::uint64_t insert_byte(const ByteType value, const unsigned shift) noexcept
{
    return static_cast<std::uint64_t>(static_cast<unsigned char>(value)) << shift;
}

// Rebuilds either library type from the raw two's complement words
template <typename T>
struct word_builder;

template <>
struct word_builder<uint128>
{
    static BOOST_INT128_HOST_DEVICE constexpr uint128 build(const std::uint64_t hi, const std::uint64_t lo) noexcept
    {
        return uint128{hi, lo};
    }
};

template <>
struct word_builder<int128>
{
    static BOOST_INT128_HOST_DEVICE constexpr int128 build(const std::uint64_t hi, const std::uint64_t lo) noexcept
    {
        return from_bits(hi, lo);
    }
};

// The byte arrays are built from shifts rather than from the object representation,
// so all four functions below are exact on either endianness. Bytes is anything
// that can be indexed with the subscript operator: a std::array or a pointer.

template <typename ByteType>
BOOST_INT128_HOST_DEVICE constexpr std::array<ByteType, sizeof(uint128)> to_be_bytes_impl(const std::uint64_t hi, const std::uint64_t lo) noexcept
{
    return {{extract_byte<ByteType>(hi, 56U), extract_byte<ByteType>(hi, 48U),
             extract_byte<ByteType>(hi, 40U), extract_byte<ByteType>(hi, 32U),
             extract_byte<ByteType>(hi, 24U), extract_byte<ByteType>(hi, 16U),
             extract_byte<ByteType>(hi, 8U),  extract_byte<ByteType>(hi, 0U),
             extract_byte<ByteType>(lo, 56U), extract_byte<ByteType>(lo, 48U),
             extract_byte<ByteType>(lo, 40U), extract_byte<ByteType>(lo, 32U),
             extract_byte<ByteType>(lo, 24U), extract_byte<ByteType>(lo, 16U),
             extract_byte<ByteType>(lo, 8U),  extract_byte<ByteType>(lo, 0U)}};
}

template <typename ByteType>
BOOST_INT128_HOST_DEVICE constexpr std::array<ByteType, sizeof(uint128)> to_le_bytes_impl(const std::uint64_t hi, const std::uint64_t lo) noexcept
{
    return {{extract_byte<ByteType>(lo, 0U),  extract_byte<ByteType>(lo, 8U),
             extract_byte<ByteType>(lo, 16U), extract_byte<ByteType>(lo, 24U),
             extract_byte<ByteType>(lo, 32U), extract_byte<ByteType>(lo, 40U),
             extract_byte<ByteType>(lo, 48U), extract_byte<ByteType>(lo, 56U),
             extract_byte<ByteType>(hi, 0U),  extract_byte<ByteType>(hi, 8U),
             extract_byte<ByteType>(hi, 16U), extract_byte<ByteType>(hi, 24U),
             extract_byte<ByteType>(hi, 32U), extract_byte<ByteType>(hi, 40U),
             extract_byte<ByteType>(hi, 48U), extract_byte<ByteType>(hi, 56U)}};
}

template <typename T, typename Bytes>
BOOST_INT128_HOST_DEVICE constexpr T from_be_bytes_impl(const Bytes& bytes) noexcept
{
    return word_builder<T>::build(insert_byte(bytes[0], 56U) | insert_byte(bytes[1], 48U) |
                                  insert_byte(bytes[2], 40U) | insert_byte(bytes[3], 32U) |
                                  insert_byte(bytes[4], 24U) | insert_byte(bytes[5], 16U) |
                                  insert_byte(bytes[6], 8U)  | insert_byte(bytes[7], 0U),
                                  insert_byte(bytes[8], 56U) | insert_byte(bytes[9], 48U) |
                                  insert_byte(bytes[10], 40U) | insert_byte(bytes[11], 32U) |
                                  insert_byte(bytes[12], 24U) | insert_byte(bytes[13], 16U) |
                                  insert_byte(bytes[14], 8U)  | insert_byte(bytes[15], 0U));
}

template <typename T, typename Bytes>
BOOST_INT128_HOST_DEVICE constexpr T from_le_bytes_impl(const Bytes& bytes) noexcept
{
    return word_builder<T>::build(insert_byte(bytes[8], 0U)  | insert_byte(bytes[9], 8U) |
                                  insert_byte(bytes[10], 16U) | insert_byte(bytes[11], 24U) |
                                  insert_byte(bytes[12], 32U) | insert_byte(bytes[13], 40U) |
                                  insert_byte(bytes[14], 48U) | insert_byte(bytes[15], 56U),
                                  insert_byte(bytes[0], 0U)  | insert_byte(bytes[1], 8U) |
                                  insert_byte(bytes[2], 16U) | insert_byte(bytes[3], 24U) |
                                  insert_byte(bytes[4], 32U) | insert_byte(bytes[5], 40U) |
                                  insert_byte(bytes[6], 48U) | insert_byte(bytes[7], 56U));
}

} // namespace detail

//=====================================
// Byte array conversions
//=====================================

BOOST_INT128_EXPORT template <typename ByteType = std::uint8_t, std::enable_if_t<detail::is_byte_like_v<ByteType>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr std::array<ByteType, sizeof(uint128)> to_be_bytes(const uint128 value) noexcept
{
    return detail::to_be_bytes_impl<ByteType>(value.high, value.low);
}

BOOST_INT128_EXPORT template <typename ByteType = std::uint8_t, std::enable_if_t<detail::is_byte_like_v<ByteType>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr std::array<ByteType, sizeof(int128)> to_be_bytes(const int128 value) noexcept
{
    return detail::to_be_bytes_impl<ByteType>(value.high, value.low);
}

BOOST_INT128_EXPORT template <typename T, typename ByteType, std::size_t N>
BOOST_INT128_HOST_DEVICE constexpr T from_be_bytes(const std::array<ByteType, N>& bytes) noexcept
{
    static_assert(detail::is_valid_overload_v<T>,
                  "The target type must be boost::int128::uint128 or boost::int128::int128");
    static_assert(detail::is_byte_like_v<ByteType>,
                  "The source bytes must be char, signed char, unsigned char, or std::byte");
    static_assert(N == sizeof(T), "The number of bytes provided, and the target type number of bytes do not match");

    return detail::from_be_bytes_impl<T>(bytes);
}

// Reads sizeof(T) bytes starting at bytes
BOOST_INT128_EXPORT template <typename T, typename ByteType>
BOOST_INT128_HOST_DEVICE constexpr T from_be_bytes(const ByteType* bytes) noexcept
{
    static_assert(detail::is_valid_overload_v<T>,
                  "The target type must be boost::int128::uint128 or boost::int128::int128");
    static_assert(detail::is_byte_like_v<ByteType>,
                  "The source bytes must be char, signed char, unsigned char, or std::byte");

    return detail::from_be_bytes_impl<T>(bytes);
}

BOOST_INT128_EXPORT template <typename ByteType = std::uint8_t, std::enable_if_t<detail::is_byte_like_v<ByteType>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr std::array<ByteType, sizeof(uint128)> to_le_bytes(const uint128 value) noexcept
{
    return detail::to_le_bytes_impl<ByteType>(value.high, value.low);
}

BOOST_INT128_EXPORT template <typename ByteType = std::uint8_t, std::enable_if_t<detail::is_byte_like_v<ByteType>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr std::array<ByteType, sizeof(int128)> to_le_bytes(const int128 value) noexcept
{
    return detail::to_le_bytes_impl<ByteType>(value.high, value.low);
}

BOOST_INT128_EXPORT template <typename T, typename ByteType, std::size_t N>
BOOST_INT128_HOST_DEVICE constexpr T from_le_bytes(const std::array<ByteType, N>& bytes) noexcept
{
    static_assert(detail::is_valid_overload_v<T>,
                  "The target type must be boost::int128::uint128 or boost::int128::int128");
    static_assert(detail::is_byte_like_v<ByteType>,
                  "The source bytes must be char, signed char, unsigned char, or std::byte");
    static_assert(N == sizeof(T), "The number of bytes provided, and the target type number of bytes do not match");

    return detail::from_le_bytes_impl<T>(bytes);
}

// Reads sizeof(T) bytes starting at bytes
BOOST_INT128_EXPORT template <typename T, typename ByteType>
BOOST_INT128_HOST_DEVICE constexpr T from_le_bytes(const ByteType* bytes) noexcept
{
    static_assert(detail::is_valid_overload_v<T>,
                  "The target type must be boost::int128::uint128 or boost::int128::int128");
    static_assert(detail::is_byte_like_v<ByteType>,
                  "The source bytes must be char, signed char, unsigned char, or std::byte");

    return detail::from_le_bytes_impl<T>(bytes);
}

BOOST_INT128_EXPORT template <typename ByteType = std::uint8_t, std::enable_if_t<detail::is_byte_like_v<ByteType>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr std::array<ByteType, sizeof(uint128)> to_ne_bytes(const uint128 value) noexcept
{
    #if BOOST_INT128_ENDIAN_LITTLE_BYTE

    return detail::to_le_bytes_impl<ByteType>(value.high, value.low);

    #else

    return detail::to_be_bytes_impl<ByteType>(value.high, value.low);

    #endif
}

BOOST_INT128_EXPORT template <typename ByteType = std::uint8_t, std::enable_if_t<detail::is_byte_like_v<ByteType>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr std::array<ByteType, sizeof(int128)> to_ne_bytes(const int128 value) noexcept
{
    #if BOOST_INT128_ENDIAN_LITTLE_BYTE

    return detail::to_le_bytes_impl<ByteType>(value.high, value.low);

    #else

    return detail::to_be_bytes_impl<ByteType>(value.high, value.low);

    #endif
}

BOOST_INT128_EXPORT template <typename T, typename ByteType, std::size_t N>
BOOST_INT128_HOST_DEVICE constexpr T from_ne_bytes(const std::array<ByteType, N>& bytes) noexcept
{
    static_assert(detail::is_valid_overload_v<T>,
                  "The target type must be boost::int128::uint128 or boost::int128::int128");
    static_assert(detail::is_byte_like_v<ByteType>,
                  "The source bytes must be char, signed char, unsigned char, or std::byte");
    static_assert(N == sizeof(T), "The number of bytes provided, and the target type number of bytes do not match");

    #if BOOST_INT128_ENDIAN_LITTLE_BYTE

    return detail::from_le_bytes_impl<T>(bytes);

    #else

    return detail::from_be_bytes_impl<T>(bytes);

    #endif
}

// Reads sizeof(T) bytes starting at bytes
BOOST_INT128_EXPORT template <typename T, typename ByteType>
BOOST_INT128_HOST_DEVICE constexpr T from_ne_bytes(const ByteType* bytes) noexcept
{
    static_assert(detail::is_valid_overload_v<T>,
                  "The target type must be boost::int128::uint128 or boost::int128::int128");
    static_assert(detail::is_byte_like_v<ByteType>,
                  "The source bytes must be char, signed char, unsigned char, or std::byte");

    #if BOOST_INT128_ENDIAN_LITTLE_BYTE

    return detail::from_le_bytes_impl<T>(bytes);

    #else

    return detail::from_be_bytes_impl<T>(bytes);

    #endif
}

} // namespace int128
} // namespace boost

#endif // BOOST_INT128_BYTE_CONVERSIONS_HPP
// ===== END boost/int128/byte_conversions.hpp =====
// ===== BEGIN boost/int128/iostream.hpp =====
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_IOSTREAM_HPP
#define BOOST_INT128_IOSTREAM_HPP

// [amalgamate] skipped duplicate include of boost/int128/int128.hpp
// ===== BEGIN boost/int128/detail/mini_from_chars.hpp =====
// Copyright 2022 Peter Dimov
// Copyright 2023 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef MINI_FROM_CHARS_HPP
#define MINI_FROM_CHARS_HPP

// [amalgamate] skipped duplicate include of boost/int128/detail/uint128_imp.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/int128_imp.hpp

#ifndef BOOST_INT128_BUILD_MODULE

#include <cerrno>
#include <limits>
#include <cstddef>

#if !(defined(BOOST_INT128_HAS_GPU_SUPPORT) || defined(BOOST_INT128_DISABLE_EXCEPTIONS))
#include <stdexcept>
#endif

#endif

namespace boost {
namespace int128 {
namespace detail {

namespace impl {

#if !defined(BOOST_INT128_HAS_GPU_SUPPORT)

BOOST_INT128_INLINE_CONSTEXPR unsigned char uchar_values[] =
     {255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
      255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
      255, 255, 255, 255, 255, 255, 255, 254, 255, 255, 255, 255, 255, 255, 255, 255,
        0,   1,   2,   3,   4,   5,   6,   7,   8,   9, 255, 255, 255, 255, 255, 255,
      255,  10,  11,  12,  13,  14,  15,  16,  17,  18,  19,  20,  21,  22,  23,  24,
       25,  26,  27,  28,  29,  30,  31,  32,  33,  34,  35, 255, 255, 255, 255, 255,
      255,  10,  11,  12,  13,  14,  15,  16,  17,  18,  19,  20,  21,  22,  23,  24,
       25,  26,  27,  28,  29,  30,  31,  32,  33,  34,  35, 255, 255, 255, 255, 255,
      255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
      255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
      255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
      255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
      255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
      255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
      255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
      255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255};

static_assert(sizeof(uchar_values) == 256, "uchar_values should represent all 256 values of unsigned char");

#endif // __NVCC__

// Convert characters for 0-9, A-Z, a-z to 0-35. The digit separator ' is 254. Anything else is 255
BOOST_INT128_HOST_DEVICE BOOST_INT128_FORCE_INLINE constexpr auto digit_from_char(char val) noexcept -> unsigned char
{
    #if defined(BOOST_INT128_HAS_GPU_SUPPORT)

    constexpr unsigned char uchar_values[] =
    {255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 255, 254, 255, 255, 255, 255, 255, 255, 255, 255,
       0,   1,   2,   3,   4,   5,   6,   7,   8,   9, 255, 255, 255, 255, 255, 255,
     255,  10,  11,  12,  13,  14,  15,  16,  17,  18,  19,  20,  21,  22,  23,  24,
      25,  26,  27,  28,  29,  30,  31,  32,  33,  34,  35, 255, 255, 255, 255, 255,
     255,  10,  11,  12,  13,  14,  15,  16,  17,  18,  19,  20,  21,  22,  23,  24,
      25,  26,  27,  28,  29,  30,  31,  32,  33,  34,  35, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255};

    static_assert(sizeof(uchar_values) == 256, "uchar_values should represent all 256 values of unsigned char");

    #endif // __NVCC__

    return uchar_values[static_cast<unsigned char>(val)];
}

template <typename Integer, typename Unsigned_Integer, bool is_literal_parse = false>
BOOST_INT128_HOST_DEVICE constexpr int from_chars_integer_impl(const char* first, const char* last, Integer& value, int base) noexcept
{
    if (last - first <= 0)
    {
        return EINVAL;
    }

    // A base outside 2..36 has no digit set; base 0 would divide by zero below
    if (base < 2 || base > 36)
    {
        return EINVAL;
    }

    Unsigned_Integer result {};
    Unsigned_Integer overflow_value {};
    Unsigned_Integer max_digit {};

    const auto unsigned_base = static_cast<Unsigned_Integer>(base);

    // Strip sign if the type is signed
    // Negative sign will be appended at the end of parsing
    bool is_negative = false;
    static_cast<void>(is_negative);
    auto next = first;

    BOOST_INT128_IF_CONSTEXPR (std::numeric_limits<Integer>::is_signed)
    {
        if (*next == '-')
        {
            is_negative = true;
            ++next;
        }

        overflow_value = static_cast<Unsigned_Integer>((std::numeric_limits<Integer>::max)());
        max_digit = static_cast<Unsigned_Integer>((std::numeric_limits<Integer>::max)());

        if (is_negative)
        {
            ++overflow_value;
            ++max_digit;
        }
    }
    else
    {
        if (*next == '-' || *next == '+')
        {
            return EINVAL;
        }

        overflow_value = (std::numeric_limits<Unsigned_Integer>::max)();
        max_digit = (std::numeric_limits<Unsigned_Integer>::max)();
    }


    overflow_value /= unsigned_base;
    max_digit %= unsigned_base;

    // If the only character was a sign abort now
    if (next == last)
    {
        return EINVAL;
    }

    bool overflowed = false;

    const std::ptrdiff_t nc = last - next;

    // For bases 2..10 the first digits10 characters always fit in the unsigned
    // For bases above 10, the safe window is shorter, so we must check with each iteration
    const std::ptrdiff_t nd {
        base <= 10
            ? static_cast<std::ptrdiff_t>(std::numeric_limits<Integer>::digits10)
            : std::ptrdiff_t{0}
    };

    const std::ptrdiff_t fast_limit {nd < nc ? nd : nc};
    std::ptrdiff_t i = 0;

    for (; i < fast_limit; ++i)
    {
        const auto raw_digit = digit_from_char(*next);

        // When parsing a user-defined literal skip the digit separator ' (marked as 254)
        BOOST_INT128_IF_CONSTEXPR (is_literal_parse)
        {
            if (raw_digit == 254)
            {
                ++next;
                continue;
            }
        }

        const auto current_digit = static_cast<Unsigned_Integer>(raw_digit);

        if (current_digit >= unsigned_base)
        {
            break;
        }

        result = static_cast<Unsigned_Integer>(result * unsigned_base + current_digit);
        ++next;
    }

    for (; i < nc; ++i)
    {
        const auto raw_digit = digit_from_char(*next);

        // When parsing a user-defined literal skip the digit separator ' (marked as 254)
        BOOST_INT128_IF_CONSTEXPR (is_literal_parse)
        {
            if (raw_digit == 254)
            {
                ++next;
                continue;
            }
        }

        const auto current_digit = static_cast<Unsigned_Integer>(raw_digit);

        if (current_digit >= unsigned_base)
        {
            break;
        }

        if (result < overflow_value || (result == overflow_value && current_digit <= max_digit))
        {
            result = static_cast<Unsigned_Integer>(result * unsigned_base + current_digit);
        }
        else
        {
            overflowed = true;
            break;
        }

        ++next;
    }

    // Return the parsed value, adding the sign back if applicable
    // If we have overflowed, then we do not return the result
    if (overflowed)
    {
        return EDOM;
    }

    // Nothing consumed means the first character was not a digit in this base. The
    // output is left untouched, as std::from_chars specifies, and 0 is returned.
    if (next == first || (is_negative && next == first + 1))
    {
        return 0;
    }

    value = static_cast<Integer>(result);

    BOOST_INT128_IF_CONSTEXPR (std::numeric_limits<Integer>::is_signed)
    {
        if (is_negative)
        {
            value = static_cast<Integer>(-(static_cast<Unsigned_Integer>(value)));
        }
    }

    // This value will be negative to differentiate from errno values
    // since they are in the range of acceptable distances

    // This cast is useless on 32-bit platforms
    #if defined(__GNUC__) && !defined(__clang__)
    #  pragma GCC diagnostic push
    #  pragma GCC diagnostic ignored "-Wuseless-cast"
    #endif

    return static_cast<int>(first - next);

    #if defined(__GNUC__) && !defined(__clang__)
    #  pragma GCC diagnostic pop
    #endif
}
} // namespace impl

BOOST_int128EST_EXPORT BOOST_INT128_HOST_DEVICE constexpr int from_chars(const char* first, const char* last, uint128& value, int base = 10) noexcept
{
    return impl::from_chars_integer_impl<uint128, uint128>(first, last, value, base);
}

BOOST_int128EST_EXPORT BOOST_INT128_HOST_DEVICE constexpr int from_chars(const char* first, const char* last, int128& value, int base = 10) noexcept
{
    return impl::from_chars_integer_impl<int128, uint128>(first, last, value, base);
}

// Parsing entry points for the user-defined literals. Unlike from_chars these skip the
// C++ digit separator ' so that literals such as 1'234'567_u128 are accepted.
BOOST_int128EST_EXPORT BOOST_INT128_HOST_DEVICE constexpr int from_chars_literal(const char* first, const char* last, uint128& value, int base = 10) noexcept
{
    return impl::from_chars_integer_impl<uint128, uint128, true>(first, last, value, base);
}

BOOST_int128EST_EXPORT BOOST_INT128_HOST_DEVICE constexpr int from_chars_literal(const char* first, const char* last, int128& value, int base = 10) noexcept
{
    return impl::from_chars_integer_impl<int128, uint128, true>(first, last, value, base);
}

// Rejects an out of range literal
[[noreturn]] BOOST_INT128_HOST_DEVICE inline void parse_literal_out_of_range()
{
    #if defined(BOOST_INT128_HAS_GPU_SUPPORT) || defined(BOOST_INT128_DISABLE_EXCEPTIONS)
    BOOST_INT128_UNREACHABLE;
    #else
    BOOST_INT128_THROW_EXCEPTION(std::out_of_range("Literal is out of range of the target type"));
    #endif
}

// Rejects an invalid literal
[[noreturn]] BOOST_INT128_HOST_DEVICE inline void parse_invalid_literal()
{
    #if defined(BOOST_INT128_HAS_GPU_SUPPORT) || defined(BOOST_INT128_DISABLE_EXCEPTIONS)
    BOOST_INT128_UNREACHABLE;
    #else
    BOOST_INT128_THROW_EXCEPTION(std::invalid_argument("Literal is not a valid integer"));
    #endif
}

// GCC before 6 rejects a constexpr function that contains a throw-expression or a
// call to a non-constexpr function anywhere in its body so we need to use unreachable in that case
#if defined(__GNUC__) && !defined(__clang__) && __GNUC__ < 6
#  define BOOST_INT128_REJECT_LITERAL(reporter) BOOST_INT128_UNREACHABLE
#else
#  define BOOST_INT128_REJECT_LITERAL(reporter) reporter()
#endif

// Parse a user-defined literal, hard-failing on any malformed or out-of-range input.
// A C++ base prefix (0x/0X hex, 0b/0B binary, or a leading 0 for octal) is stripped and
// the digits parsed in that base, otherwise handled as base 10
// A malformed or out-of-range literal is a compile-time error in a constant expression and
// terminates the program at run time (the reporters throw out of this noexcept function).
template <typename Integer>
BOOST_INT128_HOST_DEVICE constexpr Integer parse_literal(const char* first, const char* last) noexcept
{
    Integer parse_value {};

    // A leading sign stays with the digits; a base prefix, if present, follows it.
    auto next = first;
    const bool negative {next != last && *next == '-'};
    if (negative)
    {
        ++next;
    }

    int base {10};
    bool prefixed {false};

    if (last - next >= 2 && *next == '0')
    {
        const char marker {next[1]};
        if (marker == 'x' || marker == 'X')
        {
            base = 16;
            next += 2;
            prefixed = true;
        }
        else if (marker == 'b' || marker == 'B')
        {
            base = 2;
            next += 2;
            prefixed = true;
        }
        else
        {
            base = 8;
            next += 1;
            prefixed = true;
        }
    }

    // With no prefix, from_chars_literal handles the sign and the full decimal range.
    // Overflow is reported as EDOM; anything else short of full consumption is malformed.
    if (!prefixed)
    {
        const auto status = from_chars_literal(first, last, parse_value);
        if (status == EDOM)
        {
            BOOST_INT128_REJECT_LITERAL(parse_literal_out_of_range);
        }
        else if (status != first - last)
        {
            BOOST_INT128_REJECT_LITERAL(parse_invalid_literal);
        }

        return parse_value;
    }

    uint128 magnitude {};
    const auto status = from_chars_literal(next, last, magnitude, base);
    if (status == EDOM)
    {
        BOOST_INT128_REJECT_LITERAL(parse_literal_out_of_range);
    }
    else if (status != next - last)
    {
        BOOST_INT128_REJECT_LITERAL(parse_invalid_literal);
    }

    BOOST_INT128_IF_CONSTEXPR (std::numeric_limits<Integer>::is_signed)
    {
        const uint128 limit {negative ? static_cast<uint128>((std::numeric_limits<Integer>::max)()) + UINT64_C(1)
                                       : static_cast<uint128>((std::numeric_limits<Integer>::max)())};

        if (magnitude > limit)
        {
            BOOST_INT128_REJECT_LITERAL(parse_literal_out_of_range);
        }
    }

    parse_value = static_cast<Integer>(magnitude);

    if (negative)
    {
        BOOST_INT128_IF_CONSTEXPR (std::numeric_limits<Integer>::is_signed)
        {
            parse_value = static_cast<Integer>(-parse_value);
        }
        else
        {
            BOOST_INT128_REJECT_LITERAL(parse_literal_out_of_range);
        }
    }

    return parse_value;
}

} // namespace detail
} // namespace int128
} // namespace boost

#undef BOOST_INT128_REJECT_LITERAL

#endif //MINI_FROM_CHARS_HPP
// ===== END boost/int128/detail/mini_from_chars.hpp =====
// ===== BEGIN boost/int128/detail/mini_to_chars.hpp =====
// Copyright 2022 Peter Dimov
// Copyright 2023 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_DETAIL_MINI_TO_CHARS_HPP
#define BOOST_INT128_DETAIL_MINI_TO_CHARS_HPP

// [amalgamate] skipped duplicate include of boost/int128/int128.hpp

namespace boost {
namespace int128 {
namespace detail {

// A 128-bit integer needs up to 128 binary digits (base 2); allow for a leading sign and a
// null terminator so mini_to_chars is safe for every supported base (2, 8, 10, 16).
constexpr std::size_t mini_to_chars_buffer_size = 130;

#if !defined(BOOST_INT128_HAS_GPU_SUPPORT)

BOOST_INT128_INLINE_CONSTEXPR char lower_case_digit_table[] = {
    '0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
    'a', 'b', 'c', 'd', 'e', 'f'
};

static_assert(sizeof(lower_case_digit_table) == sizeof(char) * 16, "10 numbers, and 6 letters");

BOOST_INT128_INLINE_CONSTEXPR char upper_case_digit_table[] = {
    '0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
    'A', 'B', 'C', 'D', 'E', 'F'
};

static_assert(sizeof(upper_case_digit_table) == sizeof(char) * 16, "10 numbers, and 6 letters");

#endif // !__NVCC__

BOOST_INT128_HOST_DEVICE constexpr char* mini_to_chars(char (&buffer)[mini_to_chars_buffer_size], uint128 v, const int base, const bool uppercase) noexcept
{
    #if defined(BOOST_INT128_HAS_GPU_SUPPORT)
    constexpr char lower_case_digit_table[] = {
        '0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
        'a', 'b', 'c', 'd', 'e', 'f'
    };

    constexpr char upper_case_digit_table[] = {
        '0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
        'A', 'B', 'C', 'D', 'E', 'F'
    };
    #endif

    char* last {buffer + sizeof(buffer)};
    *--last = '\0';

    if (v == 0U)
    {
        *--last = '0';
        return last;
    }

    const auto digit_table {uppercase ? upper_case_digit_table : lower_case_digit_table};

    switch (base)
    {
        case 2:
            while (v != 0U)
            {
                *--last = v.low & 1U ? '1' : '0';
                v >>= 1U;
            }
            break;

        case 8:
            while (v != 0U)
            {
                constexpr unsigned zero {48U};
                *--last = static_cast<char>(zero + (v & 7U));
                v >>= 3U;
            }
            break;

        case 10:
            while (v != 0U)
            {
                *--last = digit_table[static_cast<std::size_t>(v % 10U)];
                v /= 10U;
            }
            break;

        case 16:
            while (v != 0U)
            {
                *--last = digit_table[static_cast<std::size_t>(v & 15U)];
                v >>= 4U;
            }
            break;

        default:                        // LCOV_EXCL_LINE
            BOOST_INT128_UNREACHABLE;   // LCOV_EXCL_LINE
    }

    return last;
}

BOOST_INT128_HOST_DEVICE constexpr char* mini_to_chars(char (&buffer)[mini_to_chars_buffer_size], const int128 v, const int base, const bool uppercase) noexcept
{
    char* p {nullptr};

    if (v < 0)
    {
        // We cant negate the min value inside the signed type, but we know what the result will be
        if (v == (std::numeric_limits<int128>::min)())
        {
            p = mini_to_chars(buffer, uint128{UINT64_C(0x8000000000000000), 0}, base, uppercase);
        }
        else
        {
            const auto neg_v {-v};
            p = mini_to_chars(buffer, static_cast<uint128>(neg_v), base, uppercase);
        }

        *--p = '-';
    }
    else
    {
        p = mini_to_chars(buffer, static_cast<uint128>(v), base, uppercase);
    }

    return p;
}

} // namespace detail
} // namespace int128
} // namespace boost

#endif // BOOST_INT128_DETAIL_MINI_TO_CHARS_HPP
// ===== END boost/int128/detail/mini_to_chars.hpp =====
// ===== BEGIN boost/int128/detail/utilities.hpp =====
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_DETAIL_UTILITIES_HPP
#define BOOST_INT128_DETAIL_UTILITIES_HPP

// [amalgamate] skipped duplicate include of boost/int128/detail/config.hpp

#ifndef BOOST_INT128_BUILD_MODULE

#include <cstddef>

#endif

namespace boost {
namespace int128 {
namespace detail {

template <typename T>
BOOST_INT128_HOST_DEVICE constexpr std::size_t strlen(const T* str) noexcept
{
    std::size_t i {};
    while (*str != '\0')
    {
        ++str;
        ++i;
    }

    return i;
}

} // namespace detail
} // namespace int128
} // namespace boost

#endif // BOOST_INT128_DETAIL_UTILITIES_HPP
// ===== END boost/int128/detail/utilities.hpp =====
// [amalgamate] skipped duplicate include of boost/int128/detail/config.hpp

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
// ===== END boost/int128/iostream.hpp =====
// ===== BEGIN boost/int128/literals.hpp =====
// Copyright 2022 Peter Dimov
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_LITERALS_HPP
#define BOOST_INT128_LITERALS_HPP

// [amalgamate] skipped duplicate include of boost/int128/int128.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/mini_from_chars.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/utilities.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/config.hpp

namespace boost {
namespace int128 {
namespace literals {

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_CONSTEVAL uint128 operator ""_u128(const char* str) noexcept
{
    return detail::parse_literal<uint128>(str, str + detail::strlen(str));
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_CONSTEVAL uint128 operator ""_U128(const char* str) noexcept
{
    return detail::parse_literal<uint128>(str, str + detail::strlen(str));
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_CONSTEVAL uint128 operator ""_u128(const char* str, std::size_t len) noexcept
{
    return detail::parse_literal<uint128>(str, str + len);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_CONSTEVAL uint128 operator ""_U128(const char* str, std::size_t len) noexcept
{
    return detail::parse_literal<uint128>(str, str + len);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_CONSTEVAL int128 operator ""_i128(const char* str) noexcept
{
    return detail::parse_literal<int128>(str, str + detail::strlen(str));
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_CONSTEVAL int128 operator ""_I128(const char* str) noexcept
{
    return detail::parse_literal<int128>(str, str + detail::strlen(str));
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_CONSTEVAL int128 operator ""_i128(const char* str, std::size_t len) noexcept
{
    return detail::parse_literal<int128>(str, str + len);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE BOOST_INT128_CONSTEVAL int128 operator ""_I128(const char* str, std::size_t len) noexcept
{
    return detail::parse_literal<int128>(str, str + len);
}

} // namespace literals
} // namespace int128
} // namespace boost

// ===== BEGIN boost/int128/detail/literal_macros.hpp =====
// Copyright 2022 Peter Dimov
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_DETAIL_LITERAL_MACROS_HPP
#define BOOST_INT128_DETAIL_LITERAL_MACROS_HPP

// Convenience macros for the user-defined literals. This header intentionally has
// no includes and declares nothing, so module consumers can pull it in on its own
// to obtain the macros (macros are never part of a module's exported interface).

#define BOOST_INT128_STRINGIFY(x) #x
#define BOOST_INT128_UINT128_C(x) boost::int128::literals::operator""_u128(BOOST_INT128_STRINGIFY(x))
#define BOOST_INT128_INT128_C(x) boost::int128::literals::operator""_i128(BOOST_INT128_STRINGIFY(x))

#endif // BOOST_INT128_DETAIL_LITERAL_MACROS_HPP
// ===== END boost/int128/detail/literal_macros.hpp =====

#endif // BOOST_INT128_LITERALS_HPP
// ===== END boost/int128/literals.hpp =====
// ===== BEGIN boost/int128/numeric.hpp =====
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_NUMERIC_HPP
#define BOOST_INT128_NUMERIC_HPP

// [amalgamate] skipped duplicate include of boost/int128/bit.hpp
// ===== BEGIN boost/int128/cstdlib.hpp =====
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_CSTDLIB_HPP
#define BOOST_INT128_CSTDLIB_HPP

// [amalgamate] skipped duplicate include of boost/int128/int128.hpp

namespace boost {
namespace int128 {

BOOST_INT128_EXPORT struct u128div_t
{
    uint128 quot;
    uint128 rem;
};

BOOST_INT128_EXPORT struct i128div_t
{
    int128 quot;
    int128 rem;
};

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr u128div_t div(const uint128 x, const uint128 y) noexcept
{
    if (y == 0U)
    {
        BOOST_INT128_UNREACHABLE;
    }

    BOOST_INT128_SIZE_RETURN(x, detail::size_div_result<u128div_t, false>(x, y))

    if (x < y)
    {
        return u128div_t{0U, x};
    }
    else if (y.high != 0U)
    {
        u128div_t res {};
        res.quot = detail::knuth_div(x, y, res.rem);
        return res;
    }
    else
    {
        if (x.high == 0U)
        {
            return u128div_t{x.low / y.low, x.low % y.low};
        }
        else
        {
            u128div_t res {};
            detail::one_word_div(x, y.low, res.quot, res.rem);
            return res;
        }
    }
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr i128div_t div(const int128 x, const int128 y) noexcept
{
    if (y == 0)
    {
        BOOST_INT128_UNREACHABLE;
    }

    BOOST_INT128_SIZE_RETURN(x, detail::size_div_result<i128div_t, true>(x, y))

    // Explicit types: nvcc 12.8 drops the cast from `const auto x {static_cast<T>(e)}`
    const uint128 abs_lhs {static_cast<uint128>(abs(x))};
    const uint128 abs_rhs {static_cast<uint128>(abs(y))};

    if (abs_rhs > abs_lhs)
    {
        return {0, x};
    }

    const auto negative_quot {(x.signed_high() < 0) != (y.signed_high() < 0)};
    const auto negative_rem {x.signed_high() < 0};

    #if defined(BOOST_INT128_HAS_INT128)

    if (abs_rhs.high != 0)
    {
        const auto builtin_x {static_cast<detail::builtin_i128>(x)};
        const auto builtin_y {static_cast<detail::builtin_i128>(y)};
        return i128div_t{static_cast<int128>(builtin_x / builtin_y),
                         static_cast<int128>(builtin_x % builtin_y)};
    }

    #endif

    const auto unsigned_res {div(abs_lhs, abs_rhs)};

    i128div_t res {static_cast<int128>(unsigned_res.quot), static_cast<int128>(unsigned_res.rem)};

    res.quot = negative_quot ? -res.quot : res.quot;
    res.rem = negative_rem ? -res.rem : res.rem;

    return res;
}

} // namespace int128
} // namespace boost

#endif // BOOST_INT128_CSTDLIB_HPP
// ===== END boost/int128/cstdlib.hpp =====
// [amalgamate] skipped duplicate include of boost/int128/detail/traits.hpp
// ===== BEGIN boost/int128/utilities.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_UTILITIES_HPP
#define BOOST_INT128_UTILITIES_HPP

// [amalgamate] skipped duplicate include of boost/int128/int128.hpp
// [amalgamate] skipped duplicate include of boost/int128/bit.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/config.hpp

#ifndef BOOST_INT128_BUILD_MODULE

#include <cstddef>
#include <cstdint>
#include <limits>
#include <type_traits>

#endif

namespace boost {
namespace int128 {

namespace detail {

// Modular addition for 128-bit operands assuming 0 <= a, b < m
BOOST_INT128_HOST_DEVICE constexpr uint128 addmod(const uint128 a, const uint128 b, const uint128 m) noexcept
{
    const uint128 s {a + b};

    if (s < a || s >= m)
    {
        return s - m;
    }

    return s;
}

// Modular multiplication via shift-and-add for the full 128-bit modulus case
BOOST_int128EST_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 mulmod_shift(uint128 a, uint128 b, const uint128 m) noexcept
{
    uint128 result {0};

    while (b != 0U)
    {
        if (static_cast<bool>(b.low & 1U))
        {
            result = addmod(result, a, m);
        }

        a = addmod(a, a, m);
        b >>= 1;
    }

    return result;
}

// Modular multiplication when the modulus fits in 64 bits
BOOST_INT128_HOST_DEVICE constexpr std::uint64_t mulmod_word(const std::uint64_t a, const std::uint64_t b, const std::uint64_t m) noexcept
{
    return ((uint128{a} * uint128{b}) % uint128{m}).low;
}

} // namespace detail

// Computes (base ^ exp) mod m using fast modular exponentiation with
// optimizations specific to the boost::int128 library types
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 powm(uint128 base, uint128 exp, const uint128 m) noexcept
{
    if (BOOST_INT128_UNLIKELY(m == 0U))
    {
        return uint128{0};
    }

    if (m == 1U)
    {
        return uint128{0};
    }

    if (exp == 0U)
    {
        return uint128{1};
    }

    base %= m;

    if (base == 0U)
    {
        return uint128{0};
    }

    // Power-of-two modulus: reduction is just a bitmask.
    if (has_single_bit(m))
    {
        const uint128 mask {m - 1U};
        uint128 result {1};

        while (exp != 0U)
        {
            if (static_cast<bool>(exp.low & 1U))
            {
                result = (result * base) & mask;
            }

            base = (base * base) & mask;
            exp >>= 1;
        }

        return result;
    }

    // Modulus fits in 64 bits: stay in 64-bit lanes.
    if (m.high == 0U)
    {
        const auto mm {m.low};
        std::uint64_t result {1};
        auto b {base.low};

        while (exp != 0U)
        {
            if (static_cast<bool>(exp.low & 1U))
            {
                result = detail::mulmod_word(result, b, mm);
            }

            b = detail::mulmod_word(b, b, mm);
            exp >>= 1;
        }

        return uint128{result};
    }

    // General 128-bit modulus: shift-and-add for each squaring keeps every
    // intermediate strictly below m without needing a 256-bit product.
    uint128 result {1};

    while (exp != 0U)
    {
        if (static_cast<bool>(exp.low & 1U))
        {
            result = detail::mulmod_shift(result, base, m);
        }

        base = detail::mulmod_shift(base, base, m);
        exp >>= 1;
    }

    return result;
}

// Signed overload. Returns the non-negative residue in [0, m)
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 powm(const int128 base, const int128 exp, const int128 m) noexcept
{
    if (BOOST_INT128_UNLIKELY(m <= 0 || exp < 0))
    {
        return int128{0};
    }

    const uint128 um {static_cast<uint128>(m)};

    uint128 ub {};

    if (base.signed_high() < 0)
    {
        const uint128 magnitude {static_cast<uint128>(abs(base))};
        const uint128 r {magnitude % um};
        ub = r == 0U ? uint128{0} : um - r;
    }
    else
    {
        ub = static_cast<uint128>(base) % um;
    }

    return static_cast<int128>(powm(ub, static_cast<uint128>(exp), um));
}

// Computes base^exp using exponentiation by squaring. The result is reduced
// modulo 2^128, mirroring the wrap-around behavior of operator*.
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 ipow(uint128 base, std::uint64_t exp) noexcept
{
    uint128 result {1};

    while (exp != 0U)
    {
        if (static_cast<bool>(exp & 1U))
        {
            result *= base;
        }

        exp >>= 1;

        if (exp != 0U)
        {
            base *= base;
        }
    }

    return result;
}

// Signed overload. Wraps modulo 2^128 on overflow, matching operator*.
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 ipow(int128 base, std::uint64_t exp) noexcept
{
    int128 result {1};

    while (exp != 0U)
    {
        if (static_cast<bool>(exp & 1U))
        {
            result *= base;
        }

        exp >>= 1;

        if (exp != 0U)
        {
            base *= base;
        }
    }

    return result;
}

// Integer square root: returns floor(sqrt(n)).
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 isqrt(const uint128 n) noexcept
{
    if (n < 2U)
    {
        return n;
    }

    // 2^ceil(bit_width(n)/2) is the smallest power of two whose square exceeds n.
    uint128 x {uint128{1} << ((bit_width(n) + 1) / 2)};

    while (true)
    {
        const uint128 y {(x + n / x) >> 1};

        if (y >= x)
        {
            return x;
        }

        x = y;
    }
}

// Signed overload. Negative inputs are documented to return 0.
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 isqrt(const int128 n) noexcept
{
    if (BOOST_INT128_UNLIKELY(n < 0))
    {
        return int128{0};
    }

    return static_cast<int128>(isqrt(static_cast<uint128>(n)));
}

namespace detail {

// The C23 checked integer macros accept any integer type for their operands
// except bool, plain char, enumerated types, and bit-precise (_BitInt) types.
template <typename T>
struct valid_checked_type : std::integral_constant<bool, std::is_integral<T>::value &&
                                                         !std::is_same<T, bool>::value &&
                                                         !std::is_same<T, char>::value> {};

template <>
struct valid_checked_type<int128> : std::true_type {};

template <>
struct valid_checked_type<uint128> : std::true_type {};

// Widen an integer operand to its 128-bit two's complement bit pattern, returned as a uint128
template <typename T>
BOOST_INT128_HOST_DEVICE constexpr uint128 ckd_widen(const T value) noexcept
{
    BOOST_INT128_IF_CONSTEXPR (std::numeric_limits<T>::is_signed)
    {
        return static_cast<uint128>(static_cast<int128>(value));
    }
    else
    {
        return static_cast<uint128>(value);
    }
}

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4324) // Follow structs are padded
#endif

// Sign and magnitude of an operand together with its 128-bit two's complement
// image. magnitude is the absolute value; negative records the sign.
struct ckd_operand
{
    uint128 raw;
    uint128 magnitude;
    bool negative;
};

// Exact signed sum of two operands given as (magnitude, sign). carry marks a
// 129th bit, which no 128-bit or narrower target can represent.
struct ckd_sum_result
{
    uint128 magnitude;
    bool negative;
    bool carry;
};

#ifdef _MSC_VER
#pragma warning(pop)
#endif

template <typename T>
BOOST_INT128_HOST_DEVICE constexpr ckd_operand ckd_decompose(const T value) noexcept
{
    const uint128 raw {ckd_widen(value)};
    const bool negative {std::numeric_limits<T>::is_signed && ((raw >> 127) != 0U)};
    return ckd_operand{raw, negative ? uint128{0} - raw : raw, negative};
}

BOOST_INT128_HOST_DEVICE constexpr ckd_sum_result ckd_signed_sum(const uint128 a_magnitude, const bool a_negative,
                                                                 const uint128 b_magnitude, const bool b_negative) noexcept
{
    if (a_negative == b_negative)
    {
        // Equal signs: magnitudes add and may overflow into a 129th bit.
        const uint128 magnitude {a_magnitude + b_magnitude};
        return ckd_sum_result{magnitude, a_negative, magnitude < a_magnitude};
    }

    // Opposite signs: the smaller magnitude is subtracted and never carries.
    if (a_magnitude >= b_magnitude)
    {
        return ckd_sum_result{a_magnitude - b_magnitude, a_negative, false};
    }

    return ckd_sum_result{b_magnitude - a_magnitude, b_negative, false};
}

// Whether a result of the given sign and magnitude fits in T1. exceeds_width
// forces overflow when the true magnitude does not even fit in 128 bits.
template <typename T1>
BOOST_INT128_HOST_DEVICE constexpr bool ckd_overflows(const uint128 magnitude, const bool negative, const bool exceeds_width) noexcept
{
    if (exceeds_width)
    {
        return true;
    }

    const uint128 max_magnitude {static_cast<uint128>((std::numeric_limits<T1>::max)())};

    if (negative)
    {
        const uint128 min_magnitude {std::numeric_limits<T1>::is_signed ? max_magnitude + uint128{1} : uint128{0}};
        return magnitude > min_magnitude;
    }

    return magnitude > max_magnitude;
}

// Builtin 128-bit types keep their real width even if numeric_limits is unspecialized.
template <typename T>
struct ckd_is_signed : std::integral_constant<bool, std::numeric_limits<T>::is_signed> {};

template <typename T>
struct ckd_digits : std::integral_constant<int, std::numeric_limits<T>::digits> {};

template <typename T>
struct ckd_is_builtin_128 : std::false_type {};

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

template <>
struct ckd_is_signed<builtin_i128> : std::true_type {};

template <>
struct ckd_is_signed<builtin_u128> : std::false_type {};

template <>
struct ckd_digits<builtin_i128> : std::integral_constant<int, 127> {};

template <>
struct ckd_digits<builtin_u128> : std::integral_constant<int, 128> {};

template <>
struct ckd_is_builtin_128<builtin_i128> : std::true_type {};

template <>
struct ckd_is_builtin_128<builtin_u128> : std::true_type {};

#endif

template <typename T2, typename T3>
struct ckd_wider_digits : std::integral_constant<int,
    (ckd_digits<T2>::value > ckd_digits<T3>::value) ? ckd_digits<T2>::value : ckd_digits<T3>::value> {};

// Every sum of a T2 and a T3 fits in T1.
// The sum needs one more bit than the wider operand.
// An unsigned result cannot represent a negative operand.
template <typename T1, typename T2, typename T3>
struct ckd_add_never_overflows : std::integral_constant<bool,
    (ckd_digits<T1>::value > ckd_wider_digits<T2, T3>::value) &&
    (ckd_is_signed<T1>::value || (!ckd_is_signed<T2>::value && !ckd_is_signed<T3>::value))> {};

// Every difference a - b fits in T1.
// Some difference is negative, so T1 is signed.
// Two unsigned operands fit when T1 is at least as wide as the wider one.
// A signed operand needs one extra bit.
template <typename T1, typename T2, typename T3>
struct ckd_sub_never_overflows : std::integral_constant<bool,
    ckd_is_signed<T1>::value &&
    ((!ckd_is_signed<T2>::value && !ckd_is_signed<T3>::value)
        ? (ckd_digits<T1>::value >= ckd_wider_digits<T2, T3>::value)
        : (ckd_digits<T1>::value > ckd_wider_digits<T2, T3>::value))> {};

// Every product fits in T1.
// Unsigned operands need digits(T1) >= digits(T2) + digits(T3).
// Two signed operands need a strictly wider product: min * min is a power of two.
// A mixed pair can be negative, so T1 is signed and the product width is enough.
template <typename T1, typename T2, typename T3>
struct ckd_mul_never_overflows
{
    static constexpr int product_digits {ckd_digits<T2>::value + ckd_digits<T3>::value};
    static constexpr bool both_unsigned {!ckd_is_signed<T2>::value && !ckd_is_signed<T3>::value};
    static constexpr bool both_signed {ckd_is_signed<T2>::value && ckd_is_signed<T3>::value};

    static constexpr bool value {
        both_unsigned ? (product_digits <= ckd_digits<T1>::value) :
        (ckd_is_signed<T1>::value &&
            (both_signed ? (product_digits < ckd_digits<T1>::value) : (product_digits <= ckd_digits<T1>::value)))};
};

enum ckd_fast_route
{
    ckd_fast_trivial,
    ckd_fast_unsigned_same,
    ckd_fast_signed_same,
    ckd_fast_general
};

// Same-type builtin 128-bit values stay on the general path. Their operators
// already are the operation, and numeric_limits is not portable for them.
template <typename T1, typename T2, typename T3, bool NeverOverflows>
struct ckd_route : std::integral_constant<int,
    NeverOverflows ? static_cast<int>(ckd_fast_trivial) :
    ((std::is_same<T1, T2>::value && std::is_same<T1, T3>::value && !ckd_is_builtin_128<T1>::value)
        ? (ckd_is_signed<T1>::value ? static_cast<int>(ckd_fast_signed_same) : static_cast<int>(ckd_fast_unsigned_same))
        : static_cast<int>(ckd_fast_general))> {};

// Two's-complement wrap. Signed overflow is undefined, so the bits are added as unsigned.
template <typename T, std::enable_if_t<std::is_same<T, int128>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr T ckd_wrap_add(const T a, const T b) noexcept
{
    return static_cast<T>(static_cast<uint128>(a) + static_cast<uint128>(b));
}

template <typename T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr T ckd_wrap_add(const T a, const T b) noexcept
{
    using unsigned_type = std::make_unsigned_t<T>;
    const unsigned_type bits {static_cast<unsigned_type>(static_cast<unsigned_type>(a) + static_cast<unsigned_type>(b))};
    return static_cast<T>(bits);
}

template <typename T, std::enable_if_t<std::is_same<T, int128>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr T ckd_wrap_sub(const T a, const T b) noexcept
{
    return static_cast<T>(static_cast<uint128>(a) - static_cast<uint128>(b));
}

template <typename T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr T ckd_wrap_sub(const T a, const T b) noexcept
{
    using unsigned_type = std::make_unsigned_t<T>;
    const unsigned_type bits {static_cast<unsigned_type>(static_cast<unsigned_type>(a) - static_cast<unsigned_type>(b))};
    return static_cast<T>(bits);
}

template <typename T, std::enable_if_t<std::is_same<T, int128>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr T ckd_wrap_mul(const T a, const T b) noexcept
{
    return static_cast<T>(static_cast<uint128>(a) * static_cast<uint128>(b));
}

template <typename T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr T ckd_wrap_mul(const T a, const T b) noexcept
{
    using unsigned_type = std::make_unsigned_t<T>;
    const unsigned_type bits {static_cast<unsigned_type>(static_cast<unsigned_type>(a) * static_cast<unsigned_type>(b))};
    return static_cast<T>(bits);
}

template <int Route>
struct ckd_add_dispatch;

template <>
struct ckd_add_dispatch<ckd_fast_trivial>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const T1 x {static_cast<T1>(a)};
        const T1 y {static_cast<T1>(b)};
        *result = static_cast<T1>(x + y);
        return false;
    }
};

template <>
struct ckd_add_dispatch<ckd_fast_unsigned_same>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const T1 x {static_cast<T1>(a)};
        const T1 y {static_cast<T1>(b)};
        *result = static_cast<T1>(x + y);
        return *result < x;
    }
};

template <>
struct ckd_add_dispatch<ckd_fast_signed_same>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const T1 x {static_cast<T1>(a)};
        const T1 y {static_cast<T1>(b)};
        const T1 limit_max {(std::numeric_limits<T1>::max)()};
        const T1 limit_min {(std::numeric_limits<T1>::min)()};

        bool overflow {false};

        if (x >= 0 && y >= 0)
        {
            overflow = x > limit_max - y;
        }
        else if (x < 0 && y < 0)
        {
            overflow = x < limit_min - y;
        }

        *result = ckd_wrap_add(x, y);
        return overflow;
    }
};

template <>
struct ckd_add_dispatch<ckd_fast_general>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const auto op_a {ckd_decompose(a)};
        const auto op_b {ckd_decompose(b)};

        // The modular sum of the widened images is the exact sum mod 2^128, which
        // is all the wrapped result needs for any target no wider than 128 bits.
        *result = static_cast<T1>(op_a.raw + op_b.raw);

        const auto sum {ckd_signed_sum(op_a.magnitude, op_a.negative, op_b.magnitude, op_b.negative)};
        return ckd_overflows<T1>(sum.magnitude, sum.negative, sum.carry);
    }
};

template <int Route>
struct ckd_sub_dispatch;

template <>
struct ckd_sub_dispatch<ckd_fast_trivial>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const T1 x {static_cast<T1>(a)};
        const T1 y {static_cast<T1>(b)};
        *result = static_cast<T1>(x - y);
        return false;
    }
};

template <>
struct ckd_sub_dispatch<ckd_fast_unsigned_same>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const T1 x {static_cast<T1>(a)};
        const T1 y {static_cast<T1>(b)};
        *result = static_cast<T1>(x - y);
        return x < y;
    }
};

template <>
struct ckd_sub_dispatch<ckd_fast_signed_same>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const T1 x {static_cast<T1>(a)};
        const T1 y {static_cast<T1>(b)};
        const T1 limit_max {(std::numeric_limits<T1>::max)()};
        const T1 limit_min {(std::numeric_limits<T1>::min)()};

        bool overflow {false};

        if (x >= 0 && y < 0)
        {
            overflow = x > limit_max + y;
        }
        else if (x < 0 && y >= 0)
        {
            overflow = x < limit_min + y;
        }

        *result = ckd_wrap_sub(x, y);
        return overflow;
    }
};

template <>
struct ckd_sub_dispatch<ckd_fast_general>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const auto op_a {ckd_decompose(a)};
        const auto op_b {ckd_decompose(b)};

        *result = static_cast<T1>(op_a.raw - op_b.raw);

        // a - b is a + (-b): negating b flips its sign while keeping its magnitude.
        const auto difference {ckd_signed_sum(op_a.magnitude, op_a.negative, op_b.magnitude, !op_b.negative)};
        return ckd_overflows<T1>(difference.magnitude, difference.negative, difference.carry);
    }
};

template <int Route>
struct ckd_mul_dispatch;

template <>
struct ckd_mul_dispatch<ckd_fast_trivial>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const T1 x {static_cast<T1>(a)};
        const T1 y {static_cast<T1>(b)};
        *result = static_cast<T1>(x * y);
        return false;
    }
};

template <>
struct ckd_mul_dispatch<ckd_fast_unsigned_same>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const T1 x {static_cast<T1>(a)};
        const T1 y {static_cast<T1>(b)};
        *result = static_cast<T1>(x * y);

        if (x == 0U || y == 0U)
        {
            return false;
        }

        return y > ((std::numeric_limits<T1>::max)() / x);
    }
};

template <>
struct ckd_mul_dispatch<ckd_fast_signed_same>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const T1 x {static_cast<T1>(a)};
        const T1 y {static_cast<T1>(b)};
        const T1 limit_max {(std::numeric_limits<T1>::max)()};
        const T1 limit_min {(std::numeric_limits<T1>::min)()};

        *result = ckd_wrap_mul(x, y);

        if (x == 0 || y == 0)
        {
            return false;
        }

        if (x > 0)
        {
            if (y > 0)
            {
                return x > limit_max / y;
            }

            return y < limit_min / x;
        }

        if (y > 0)
        {
            return x < limit_min / y;
        }

        // Both negative. min / -1 is undefined, and min times any negative overflows.
        if (x == limit_min || y == limit_min)
        {
            return true;
        }

        return x < limit_max / y;
    }
};

template <>
struct ckd_mul_dispatch<ckd_fast_general>
{
    template <typename T1, typename T2, typename T3>
    BOOST_INT128_HOST_DEVICE static constexpr bool call(T1* result, const T2 a, const T3 b) noexcept
    {
        const auto op_a {ckd_decompose(a)};
        const auto op_b {ckd_decompose(b)};

        *result = static_cast<T1>(op_a.raw * op_b.raw);

        // The product magnitude needs more than 128 bits exactly when it exceeds
        // UINT128_MAX. Dividing the maximum by one magnitude tests that without
        // forming a 256-bit product.
        const bool exceeds_width {op_a.magnitude != 0U &&
                                  op_b.magnitude > ((std::numeric_limits<uint128>::max)() / op_a.magnitude)};

        const uint128 product_magnitude {op_a.magnitude * op_b.magnitude};
        const bool product_negative {op_a.negative != op_b.negative};

        return ckd_overflows<T1>(product_magnitude, product_negative, exceeds_width);
    }
};

} // namespace detail

// Checked addition following the C23 <stdckdint.h> ckd_add contract.
//
// Computes a + b as if both operands were represented in a signed integer
// type of infinite range and then converts that exact result to the type
// pointed to by result. *result always receives the exact result wrapped
// around to the width of *result. Returns false when *result represents the
// exact mathematical sum, and true when the sum did not fit and wrap-around
// occurred.
BOOST_INT128_EXPORT template <typename T1, typename T2, typename T3>
BOOST_INT128_HOST_DEVICE constexpr bool ckd_add(T1* result, const T2 a, const T3 b) noexcept
{
    static_assert(detail::valid_checked_type<T1>::value &&
                  detail::valid_checked_type<T2>::value &&
                  detail::valid_checked_type<T3>::value,
                  "ckd_add operands must be integer types other than bool and plain char.");

    return detail::ckd_add_dispatch<
        detail::ckd_route<T1, T2, T3, detail::ckd_add_never_overflows<T1, T2, T3>::value>::value>::call(result, a, b);
}

// Checked subtraction following the C23 <stdckdint.h> ckd_sub contract.
//
// Behaves as ckd_add for a - b: *result receives the exact difference wrapped
// to its width, and the return value reports whether that difference did not
// fit.
BOOST_INT128_EXPORT template <typename T1, typename T2, typename T3>
BOOST_INT128_HOST_DEVICE constexpr bool ckd_sub(T1* result, const T2 a, const T3 b) noexcept
{
    static_assert(detail::valid_checked_type<T1>::value &&
                  detail::valid_checked_type<T2>::value &&
                  detail::valid_checked_type<T3>::value,
                  "ckd_sub operands must be integer types other than bool and plain char.");

    return detail::ckd_sub_dispatch<
        detail::ckd_route<T1, T2, T3, detail::ckd_sub_never_overflows<T1, T2, T3>::value>::value>::call(result, a, b);
}

// Checked multiplication following the C23 <stdckdint.h> ckd_mul contract.
//
// Computes a * b as if both operands had infinite range, stores the result
// wrapped to the width of *result, and returns true when the exact product did
// not fit.
BOOST_INT128_EXPORT template <typename T1, typename T2, typename T3>
BOOST_INT128_HOST_DEVICE constexpr bool ckd_mul(T1* result, const T2 a, const T3 b) noexcept
{
    static_assert(detail::valid_checked_type<T1>::value &&
                  detail::valid_checked_type<T2>::value &&
                  detail::valid_checked_type<T3>::value,
                  "ckd_mul operands must be integer types other than bool and plain char.");

    return detail::ckd_mul_dispatch<
        detail::ckd_route<T1, T2, T3, detail::ckd_mul_never_overflows<T1, T2, T3>::value>::value>::call(result, a, b);
}

namespace detail {

// See: https://eel.is/c++draft/utility.intcmp
// [Note 1: These function templates cannot be used to compare byte, char, char8_t, char16_t, char32_t, wchar_t, and bool. end note]
template <typename T>
struct valid_comparison_type
{
    static constexpr bool value = std::is_integral<T>::value &&
                                  !std::is_same<T, char>::value &&
                                      !std::is_same<T, char16_t>::value &&
                                          !std::is_same<T, char32_t>::value &&
                                              !std::is_same<T, wchar_t>::value &&
                                                  !std::is_same<T, bool>::value
                                                    #if defined(__cpp_char8_t)
                                                    && !std::is_same<T, char8_t>::value
                                                    #endif
                                                    #if defined(__cpp_lib_byte) && __cpp_lib_byte >= 201603L
                                                    && !std::is_same<T, std::byte>::value
                                                    #endif
    ;
};

template <typename T>
BOOST_INT128_INLINE_CONSTEXPR bool is_valid_comparison_type_v = valid_comparison_type<T>::value;

// Allow the builtins to be used when available
template <typename T>
BOOST_INT128_INLINE_CONSTEXPR bool is_int128_type_v = std::is_same<T, int128>::value ||
                                                      std::is_same<T, uint128>::value
    #if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)
                                                      || std::is_same<T, builtin_i128>::value
                                                      || std::is_same<T, builtin_u128>::value
    #endif
                                                      ;

template <typename T>
BOOST_INT128_INLINE_CONSTEXPR bool is_valid_comparison_operand_v = is_valid_comparison_type_v<T> ||
                                                                   is_int128_type_v<T>;

// Maps the builtin 128-bit types onto the library equivalents
template <typename T>
struct comparison_canonical
{
    using type = T;
};

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

template <>
struct comparison_canonical<builtin_i128>
{
    using type = int128;
};

template <>
struct comparison_canonical<builtin_u128>
{
    using type = uint128;
};

#endif

template <typename T>
using comparison_canonical_t = typename comparison_canonical<T>::type;

template <typename T>
BOOST_INT128_HOST_DEVICE constexpr comparison_canonical_t<T> canonical_comparison_operand(const T value) noexcept
{
    return static_cast<comparison_canonical_t<T>>(value);
}

// Builtin 128-bit types share the signedness of the library type they map to.
template <typename T, typename U>
struct comparison_same_signedness : std::integral_constant<bool,
    std::numeric_limits<comparison_canonical_t<T>>::is_signed ==
    std::numeric_limits<comparison_canonical_t<U>>::is_signed>
{};

template <typename T, typename U>
BOOST_INT128_INLINE_CONSTEXPR bool comparison_same_signedness_v = comparison_same_signedness<T, U>::value;

// True when every value of T is representable in R, so in_range is constantly true.
// Same signedness needs R at least as wide. An unsigned T needs a strictly wider signed R.
template <typename R, typename T>
struct in_range_is_trivial
{
    using target_type = comparison_canonical_t<R>;
    using source_type = comparison_canonical_t<T>;

    static constexpr bool target_signed {std::numeric_limits<target_type>::is_signed};
    static constexpr bool source_signed {std::numeric_limits<source_type>::is_signed};
    static constexpr int target_digits {std::numeric_limits<target_type>::digits};
    static constexpr int source_digits {std::numeric_limits<source_type>::digits};

    static constexpr bool value {
        (target_signed == source_signed && target_digits >= source_digits) ||
        (target_signed && !source_signed && target_digits > source_digits)};
};

template <typename R, typename T>
BOOST_INT128_INLINE_CONSTEXPR bool in_range_is_trivial_v = in_range_is_trivial<R, T>::value;

// Identical types compare with their own operators. MSVC's std::_Signed128 and std::_Unsigned128
// are excluded: std::_Base128's operators are ambiguous with the library's mixed overloads.
template <typename T, typename U>
struct comparison_uses_own_operator : std::is_same<T, U> {};

#ifdef BOOST_INT128_HAS_MSVC_INT128

template <>
struct comparison_uses_own_operator<builtin_i128, builtin_i128> : std::false_type {};

template <>
struct comparison_uses_own_operator<builtin_u128, builtin_u128> : std::false_type {};

#endif

template <typename T, typename U>
BOOST_INT128_INLINE_CONSTEXPR bool comparison_uses_own_operator_v = comparison_uses_own_operator<T, U>::value;

// Identical type: operator== is already mathematical equality.
template <typename T, typename U, std::enable_if_t<comparison_same_signedness_v<T, U> && comparison_uses_own_operator_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_equal_impl(const T lhs, const U rhs) noexcept
{
    return lhs == rhs;
}

// Same signedness otherwise. Compare the canonical values so a builtin
// 128-bit operand and the library type share one operator.
template <typename T, typename U, std::enable_if_t<comparison_same_signedness_v<T, U> && !comparison_uses_own_operator_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_equal_impl(const T lhs, const U rhs) noexcept
{
    return canonical_comparison_operand(lhs) == canonical_comparison_operand(rhs);
}

// Opposite signedness: equality of the (sign, magnitude) decompositions.
template <typename T, typename U, std::enable_if_t<!comparison_same_signedness_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_equal_impl(const T lhs, const U rhs) noexcept
{
    const auto a {ckd_decompose(canonical_comparison_operand(lhs))};
    const auto b {ckd_decompose(canonical_comparison_operand(rhs))};

    return (a.negative == b.negative) && (a.magnitude == b.magnitude);
}

// Identical type: operator< is already the mathematical order.
template <typename T, typename U, std::enable_if_t<comparison_same_signedness_v<T, U> && comparison_uses_own_operator_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_less_impl(const T lhs, const U rhs) noexcept
{
    return lhs < rhs;
}

// Same signedness otherwise. Compare the canonical values so a builtin
// 128-bit operand and the library type share one operator.
template <typename T, typename U, std::enable_if_t<comparison_same_signedness_v<T, U> && !comparison_uses_own_operator_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_less_impl(const T lhs, const U rhs) noexcept
{
    return canonical_comparison_operand(lhs) < canonical_comparison_operand(rhs);
}

// Opposite signedness: order the (sign, magnitude) decompositions.
template <typename T, typename U, std::enable_if_t<!comparison_same_signedness_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_less_impl(const T lhs, const U rhs) noexcept
{
    const auto a {ckd_decompose(canonical_comparison_operand(lhs))};
    const auto b {ckd_decompose(canonical_comparison_operand(rhs))};

    if (a.negative != b.negative)
    {
        return a.negative;
    }

    return a.negative ? (a.magnitude > b.magnitude) : (a.magnitude < b.magnitude);
}

template <typename T, typename U>
BOOST_INT128_INLINE_CONSTEXPR bool enable_comparison_v = is_valid_comparison_operand_v<T> &&
                                                        is_valid_comparison_operand_v<U> &&
                                                        (is_int128_type_v<T> || is_int128_type_v<U>);

} // namespace detail

// C++26 integer comparison functions (https://eel.is/c++draft/utility.intcmp)
// extended to the library and builtin 128-bit types and available from C++14.

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::enable_comparison_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_equal(const T lhs, const U rhs) noexcept
{
    return detail::cmp_equal_impl(lhs, rhs);
}

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::enable_comparison_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_not_equal(const T lhs, const U rhs) noexcept
{
    return !detail::cmp_equal_impl(lhs, rhs);
}

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::enable_comparison_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_less(const T lhs, const U rhs) noexcept
{
    return detail::cmp_less_impl(lhs, rhs);
}

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::enable_comparison_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_greater(const T lhs, const U rhs) noexcept
{
    return detail::cmp_less_impl(rhs, lhs);
}

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::enable_comparison_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_less_equal(const T lhs, const U rhs) noexcept
{
    return !detail::cmp_less_impl(rhs, lhs);
}

BOOST_INT128_EXPORT template <typename T, typename U, std::enable_if_t<detail::enable_comparison_v<T, U>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool cmp_greater_equal(const T lhs, const U rhs) noexcept
{
    return !detail::cmp_less_impl(lhs, rhs);
}

// Whether t is representable in the target type R.
// Every value of T fits in R, so the check is a constant and emits no comparison.
BOOST_INT128_EXPORT template <typename R, typename T, std::enable_if_t<detail::enable_comparison_v<R, T> && detail::in_range_is_trivial_v<R, T>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool in_range(const T) noexcept
{
    return true;
}

// Whether t is representable in the target type R.
BOOST_INT128_EXPORT template <typename R, typename T, std::enable_if_t<detail::enable_comparison_v<R, T> && !detail::in_range_is_trivial_v<R, T>, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr bool in_range(const T t) noexcept
{
    using limits = std::numeric_limits<detail::comparison_canonical_t<R>>;

    return !detail::cmp_less_impl(t, (limits::min)()) &&
           !detail::cmp_less_impl((limits::max)(), t);
}

} // namespace int128
} // namespace boost

#endif // BOOST_INT128_UTILITIES_HPP
// ===== END boost/int128/utilities.hpp =====

#ifndef BOOST_INT128_BUILD_MODULE

#include <limits>
#include <utility>

#endif

namespace boost {
namespace int128 {

namespace detail {

template <typename IntegerType>
struct reduced_integers
{
    static constexpr bool value {std::is_same<IntegerType, signed char>::value ||
                                 std::is_same<IntegerType, unsigned char>::value ||
                                 std::is_same<IntegerType, signed short>::value ||
                                 std::is_same<IntegerType, unsigned short>::value ||
                                 std::is_same<IntegerType, signed int>::value ||
                                 std::is_same<IntegerType, unsigned int>::value ||
                                 std::is_same<IntegerType, signed long>::value ||
                                 std::is_same<IntegerType, unsigned long>::value ||
                                 std::is_same<IntegerType, signed long long>::value ||
                                 std::is_same<IntegerType, unsigned long long>::value ||
                                 std::is_same<IntegerType, int128>::value ||
                                 std::is_same<IntegerType, uint128>::value};
};

#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)

template <typename IntegerType>
BOOST_INT128_INLINE_CONSTEXPR bool is_reduced_integer_v {reduced_integers<IntegerType>::value ||
                                              std::is_same<IntegerType, detail::builtin_i128>::value ||
                                              std::is_same<IntegerType, detail::builtin_u128>::value};

#else

template <typename IntegerType>
BOOST_INT128_INLINE_CONSTEXPR bool is_reduced_integer_v {reduced_integers<IntegerType>::value};

#endif // 128-bit

template <typename TargetType>
struct is_unsigned_128_target : std::integral_constant<bool, std::is_same<TargetType, uint128>::value
#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)
    || std::is_same<TargetType, builtin_u128>::value
#endif
> {};

template <typename TargetType>
struct is_signed_128_target : std::integral_constant<bool, std::is_same<TargetType, int128>::value
#if defined(BOOST_INT128_HAS_INT128) || defined(BOOST_INT128_HAS_MSVC_INT128)
    || std::is_same<TargetType, builtin_i128>::value
#endif
> {};

} // namespace detail

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 saturating_add(const uint128 x, const uint128 y) noexcept
{
    const auto z {x + y};

    if (z < x)
    {
        return (std::numeric_limits<uint128>::max)();
    }

    return z;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 saturating_sub(const uint128 x, const uint128 y) noexcept
{
    const auto z {x - y};

    if (z > x)
    {
        return (std::numeric_limits<uint128>::min)();
    }

    return z;
}

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4307) // Addition Overflow
#  pragma warning(disable : 4146) // Unary minus applied to unsigned type
#endif

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 saturating_add(const int128 x, const int128 y) noexcept
{
    // Detect overflow BEFORE the addition to avoid signed overflow UB.
    // When both are non-negative: overflow iff x > max - y (subtraction safe: max - non_negative >= 0)
    // When both are negative: overflow iff x < min - y (subtraction safe: min - negative > min)
    // Mixed signs: overflow is impossible.

    if (x.signed_high() >= 0 && y.signed_high() >= 0)
    {
        if (x > (std::numeric_limits<int128>::max)() - y)
        {
            return (std::numeric_limits<int128>::max)();
        }
    }
    else if (x.signed_high() < 0 && y.signed_high() < 0)
    {
        if (x < (std::numeric_limits<int128>::min)() - y)
        {
            return (std::numeric_limits<int128>::min)();
        }
    }

    return x + y;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 saturating_sub(const int128 x, const int128 y) noexcept
{
    // Detect overflow BEFORE the subtraction to avoid signed overflow UB.
    // Positive overflow: x >= 0 and y < 0 and x > max + y (safe: max + negative < max)
    // Negative overflow: x < 0 and y >= 0 and x < min + y (safe: min + non_negative > min)
    // Same signs: overflow is impossible.

    if (x.signed_high() >= 0 && y.signed_high() < 0)
    {
        if (x > (std::numeric_limits<int128>::max)() + y)
        {
            return (std::numeric_limits<int128>::max)();
        }
    }
    else if (x.signed_high() < 0 && y.signed_high() >= 0)
    {
        if (x < (std::numeric_limits<int128>::min)() + y)
        {
            return (std::numeric_limits<int128>::min)();
        }
    }

    return x - y;
}

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 saturating_mul(const uint128 x, const uint128 y) noexcept
{
    uint128 res {};
    return ckd_mul(&res, x, y) ? (std::numeric_limits<uint128>::max)() : res;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 saturating_mul(const int128 x, const int128 y) noexcept
{
    int128 res {};
    const auto overflowed {ckd_mul(&res, x, y)};

    if (overflowed)
    {
        return (x < 0) != (y < 0) ? (std::numeric_limits<int128>::min)() : (std::numeric_limits<int128>::max)();
    }

    return res;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 saturating_div(const uint128 x, const uint128 y) noexcept
{
    return x / y;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 saturating_div(const int128 x, const int128 y) noexcept
{
    if (BOOST_INT128_UNLIKELY(x == (std::numeric_limits<int128>::min)() && y == -1))
    {
        // This is the only possible case of overflow
        return (std::numeric_limits<int128>::max)();
    }

    return x / y;
}

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable: 4267)
#endif

// Same unsigned 128-bit range: the value already fits.
BOOST_INT128_EXPORT template <typename TargetType, std::enable_if_t<detail::is_reduced_integer_v<TargetType> && detail::is_unsigned_128_target<TargetType>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr TargetType saturating_cast(const uint128 value) noexcept
{
    return static_cast<TargetType>(value);
}

BOOST_INT128_EXPORT template <typename TargetType, std::enable_if_t<detail::is_reduced_integer_v<TargetType> && !detail::is_unsigned_128_target<TargetType>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr TargetType saturating_cast(const uint128 value) noexcept
{
    if (value > static_cast<uint128>((std::numeric_limits<TargetType>::max)()))
    {
        return (std::numeric_limits<TargetType>::max)();
    }

    return static_cast<TargetType>(value);
}

// Same signed 128-bit range: the value already fits.
BOOST_INT128_EXPORT template <typename TargetType, std::enable_if_t<detail::is_reduced_integer_v<TargetType> && detail::is_signed_128_target<TargetType>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr TargetType saturating_cast(const int128 value) noexcept
{
    return static_cast<TargetType>(value);
}

// Every non-negative int128 fits in an unsigned 128-bit target. Negatives saturate to zero.
BOOST_INT128_EXPORT template <typename TargetType, std::enable_if_t<detail::is_reduced_integer_v<TargetType> && detail::is_unsigned_128_target<TargetType>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr TargetType saturating_cast(const int128 value) noexcept
{
    return value < 0 ? static_cast<TargetType>(0) : static_cast<TargetType>(value);
}

BOOST_INT128_EXPORT template <typename TargetType, std::enable_if_t<detail::is_reduced_integer_v<TargetType> && !detail::is_signed_128_target<TargetType>::value && !detail::is_unsigned_128_target<TargetType>::value, bool> = true>
BOOST_INT128_HOST_DEVICE constexpr TargetType saturating_cast(const int128 value) noexcept
{
    if (value > static_cast<int128>((std::numeric_limits<TargetType>::max)()))
    {
        return (std::numeric_limits<TargetType>::max)();
    }
    else if (value < static_cast<int128>((std::numeric_limits<TargetType>::min)()))
    {
        return (std::numeric_limits<TargetType>::min)();
    }

    return static_cast<TargetType>(value);
}

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

namespace detail {

BOOST_int128EST_EXPORT BOOST_INT128_HOST_DEVICE constexpr std::uint64_t gcd64(std::uint64_t x, std::uint64_t y) noexcept
{
    if (x == 0)
    {
        return y;
    }
    if (y == 0)
    {
        return x;
    }

    const auto s {impl::countr_impl(x | y)};
    x >>= impl::countr_impl(x);

    do
    {
        y >>= impl::countr_impl(y);
        if (x > y)
        {
            const auto temp {x};
            x = y;
            y = temp;
        }

        y -= x;
    } while (y);

    return x << s;
}

} // namespace detail

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 gcd(uint128 a, uint128 b) noexcept
{
    // Base case
    if (a == 0U)
    {
        return b;
    }
    if (b == 0U)
    {
        return a;
    }

    const auto a_zero {countr_zero(a)};
    const auto b_zero {countr_zero(b)};
    const auto shift {b_zero < a_zero ? b_zero : a_zero};
    a >>= shift;
    b >>= shift;

    // The invariant of the loop below is that a is odd
    a >>= countr_zero(a);

    while (true)
    {
        b >>= countr_zero(b);

        if (a > b)
        {
            const uint128 temp {a};
            a = b;
            b = temp;
        }

        b -= a;

        // The result is a itself, whatever its width: dropping to gcd64 here would
        // discard a.high (gcd(2^64 + 1, 2^64 + 1) used to return 1)
        if (b == 0U)
        {
            return a << shift;
        }

        // Stop doing 128-bit math as soon as we can
        if ((a.high | b.high) == UINT64_C(0))
        {
            return uint128{0, detail::gcd64(a.low, b.low)} << shift;
        }
    }
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 gcd(const int128 a, const int128 b) noexcept
{
    return static_cast<int128>(gcd(static_cast<uint128>(abs(a)), static_cast<uint128>(abs(b))));
}

// For unknown reasons this implementation fails for MSVC x86 only in release mode
// Directly calculating leads to the same failures, so unfortunately we have a viable,
// but very slow impl that we know works.
#if !(defined(_M_IX86) && !defined(_NDEBUG))

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 lcm(const uint128 a, const uint128 b) noexcept
{
    if (a == 0U || b == 0U)
    {
        return static_cast<uint128>(0);
    }

    // Calculate GCD first
    const auto g {gcd(a, b)};

    // Compute LCM avoiding overflow: (a/gcd) * b
    return (a / g) * b;
}

#else

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 lcm(uint128 a, uint128 b) noexcept
{
    if (a == 0U || b == 0U)
    {
        return uint128{0};
    }


    unsigned shift{};
    while ((a & 1U) == 0U && (b & 1U) == 0U) 
    {
        a >>= 1U;
        b >>= 1U;
        shift++;
    }

    // Ensure a >= b
    if (a < b)
    {
        std::swap(a, b);
    }

    uint128 lcm{a};

    while (lcm % b != 0U) 
    {
        lcm += a;
    }

    return lcm << shift;
}

#endif

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 lcm(const int128 a, const int128 b) noexcept
{
    return static_cast<int128>(lcm(static_cast<uint128>(abs(a)), static_cast<uint128>(abs(b))));
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 midpoint(const uint128 a, const uint128 b) noexcept
{
    // Bit manipulation formula works for unsigned integers
    auto mid {(a & b) + ((a ^ b) >> 1)};

    // std::midpoint rounds towards the first parameter
    if ((a ^ b) & 1U && a > b)
    {
        ++mid;
    }

    return mid;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 midpoint(const int128 a, const int128 b) noexcept
{
    // For signed integers, we use a + (b - a) / 2 or a - (a - b) / 2
    // The subtraction is done in unsigned arithmetic to handle overflow correctly
    // Integer division automatically rounds toward the first argument
    //
    // Use direct field access for both the uint128 construction and the
    // comparison to avoid NVCC host compiler issues with operator<= and
    // static_cast on int128 for large-magnitude values

    const uint128 ua {a.high, a.low};
    const uint128 ub {b.high, b.low};

    const bool a_le_b {a.high == b.high ? a.low <= b.low : a.signed_high() < b.signed_high()};

    if (a_le_b)
    {
        // diff = b - a (computed in unsigned, handles wrap-around correctly)
        const auto diff {ub - ua};
        return a + static_cast<int128>(diff / 2U);
    }
    else
    {
        // diff = a - b (computed in unsigned, handles wrap-around correctly)
        const auto diff {ua - ub};
        return a - static_cast<int128>(diff / 2U);
    }
}

// Quotient and remainder of a single division, following the div_result<T> proposed for the
// standard library by P3724 (Integer division)
BOOST_INT128_EXPORT template <typename T>
struct div_result
{
    T quotient;
    T remainder;
};

BOOST_INT128_EXPORT template <typename T>
BOOST_INT128_HOST_DEVICE constexpr bool operator==(const div_result<T>& lhs, const div_result<T>& rhs) noexcept
{
    return lhs.quotient == rhs.quotient && lhs.remainder == rhs.remainder;
}

BOOST_INT128_EXPORT template <typename T>
BOOST_INT128_HOST_DEVICE constexpr bool operator!=(const div_result<T>& lhs, const div_result<T>& rhs) noexcept
{
    return !(lhs == rhs);
}

#ifdef BOOST_INT128_HAS_SPACESHIP_OPERATOR

BOOST_INT128_EXPORT template <typename T>
BOOST_INT128_HOST_DEVICE constexpr std::strong_ordering operator<=>(const div_result<T>& lhs, const div_result<T>& rhs) noexcept
{
    const auto quotient_order {lhs.quotient <=> rhs.quotient};
    return quotient_order != std::strong_ordering::equal ? quotient_order : lhs.remainder <=> rhs.remainder;
}

#endif // BOOST_INT128_HAS_SPACESHIP_OPERATOR

namespace detail {

// -1 when the exact quotient of x / y is negative, and 1 otherwise
BOOST_INT128_HOST_DEVICE constexpr int quotient_sign(const int128 x, const int128 y) noexcept
{
    return (x < 0) != (y < 0) ? -1 : 1;
}

// Applies the quotient offset d (-1, 0, or 1) to a truncated division result, and returns the
// remainder matching the adjusted quotient. The remainder is evaluated in unsigned arithmetic
// so that the d * y term cannot overflow when y is INT128_MIN.
BOOST_INT128_HOST_DEVICE constexpr div_result<int128> offset_quotient(const i128div_t truncated, const int128 y, const int d) noexcept
{
    const uint128 unsigned_rem {truncated.rem.high, truncated.rem.low};
    const uint128 unsigned_y {y.high, y.low};

    uint128 rem {unsigned_rem};

    if (d > 0)
    {
        rem = unsigned_rem - unsigned_y;
    }
    else if (d < 0)
    {
        rem = unsigned_rem + unsigned_y;
    }

    return div_result<int128>{truncated.quot + d, static_cast<int128>(rem)};
}

// An unsigned quotient is never rounded down, so the only offsets are 0 and 1. The remainder
// of an incremented quotient is negative, and is returned reduced modulo 2^128.
BOOST_INT128_HOST_DEVICE constexpr div_result<uint128> offset_quotient(const u128div_t truncated, const uint128 y, const bool increment) noexcept
{
    return div_result<uint128>{increment ? truncated.quot + 1U : truncated.quot,
                                 increment ? truncated.rem - y : truncated.rem};
}

// Round-to-nearest comparison shared by the ties functions: the truncated quotient grows in
// magnitude when the remainder is more than half the divisor. truncate_ties selects the strict
// form, which both breaks an exact tie towards zero and recovers the bit that abs(y) / 2 drops
// when y is odd.
BOOST_INT128_HOST_DEVICE constexpr bool nearest_increment(const uint128 abs_rem, const uint128 abs_half_y, const bool truncate_ties) noexcept
{
    return truncate_ties ? abs_rem > abs_half_y : abs_rem >= abs_half_y;
}

// Magnitude of the remainder of a truncated signed division. The magnitude is always less
// than abs(y), so it is representable for every valid divisor.
BOOST_INT128_HOST_DEVICE constexpr uint128 abs_remainder(const i128div_t truncated) noexcept
{
    return static_cast<uint128>(abs(truncated.rem));
}

// floor(abs(y) / 2), exact for every y including INT128_MIN
BOOST_INT128_HOST_DEVICE constexpr uint128 abs_half_divisor(const int128 y) noexcept
{
    return static_cast<uint128>(abs(y)) >> 1U;
}

// An odd divisor cannot produce an exact tie, so every ties function truncates on it
BOOST_INT128_HOST_DEVICE constexpr bool is_odd(const int128 x) noexcept
{
    return (x.low & 1U) != 0U;
}

BOOST_INT128_HOST_DEVICE constexpr bool is_odd(const uint128 x) noexcept
{
    return (x.low & 1U) != 0U;
}

} // namespace detail

// Rounds towards zero, which is what operator/ already does
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr div_result<uint128> div_rem_to_zero(const uint128 x, const uint128 y) noexcept
{
    const auto truncated {div(x, y)};
    return div_result<uint128>{truncated.quot, truncated.rem};
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr div_result<int128> div_rem_to_zero(const int128 x, const int128 y) noexcept
{
    const auto truncated {div(x, y)};
    return div_result<int128>{truncated.quot, truncated.rem};
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 div_to_zero(const uint128 x, const uint128 y) noexcept
{
    return x / y;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 div_to_zero(const int128 x, const int128 y) noexcept
{
    return x / y;
}

// Rounds away from zero, so the quotient grows in magnitude unless the division is exact
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr div_result<uint128> div_rem_away_zero(const uint128 x, const uint128 y) noexcept
{
    const auto truncated {div(x, y)};
    return detail::offset_quotient(truncated, y, truncated.rem != 0U);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr div_result<int128> div_rem_away_zero(const int128 x, const int128 y) noexcept
{
    const auto truncated {div(x, y)};
    return detail::offset_quotient(truncated, y, truncated.rem != 0 ? detail::quotient_sign(x, y) : 0);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 div_away_zero(const uint128 x, const uint128 y) noexcept
{
    return div_rem_away_zero(x, y).quotient;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 div_away_zero(const int128 x, const int128 y) noexcept
{
    return div_rem_away_zero(x, y).quotient;
}

// Rounds towards positive infinity, which for an unsigned quotient is away from zero
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr div_result<uint128> div_rem_to_pos_inf(const uint128 x, const uint128 y) noexcept
{
    const auto truncated {div(x, y)};
    return detail::offset_quotient(truncated, y, truncated.rem != 0U);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr div_result<int128> div_rem_to_pos_inf(const int128 x, const int128 y) noexcept
{
    const auto truncated {div(x, y)};
    const auto adjust {truncated.rem != 0 && detail::quotient_sign(x, y) > 0};
    return detail::offset_quotient(truncated, y, adjust ? 1 : 0);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 div_to_pos_inf(const uint128 x, const uint128 y) noexcept
{
    return div_rem_to_pos_inf(x, y).quotient;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 div_to_pos_inf(const int128 x, const int128 y) noexcept
{
    return div_rem_to_pos_inf(x, y).quotient;
}

// Rounds towards negative infinity, which for an unsigned quotient is truncation
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr div_result<uint128> div_rem_to_neg_inf(const uint128 x, const uint128 y) noexcept
{
    const auto truncated {div(x, y)};
    return div_result<uint128>{truncated.quot, truncated.rem};
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr div_result<int128> div_rem_to_neg_inf(const int128 x, const int128 y) noexcept
{
    const auto truncated {div(x, y)};
    const auto adjust {truncated.rem != 0 && detail::quotient_sign(x, y) < 0};
    return detail::offset_quotient(truncated, y, adjust ? -1 : 0);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 div_to_neg_inf(const uint128 x, const uint128 y) noexcept
{
    return x / y;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 div_to_neg_inf(const int128 x, const int128 y) noexcept
{
    return div_rem_to_neg_inf(x, y).quotient;
}

// Euclidean division, whose remainder is always in [0, abs(y)). Only a negative remainder
// needs fixing, and growing the quotient magnitude by one makes the remainder positive.
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr div_result<uint128> div_rem_euclid(const uint128 x, const uint128 y) noexcept
{
    const auto truncated {div(x, y)};
    return div_result<uint128>{truncated.quot, truncated.rem};
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr div_result<int128> div_rem_euclid(const int128 x, const int128 y) noexcept
{
    const auto truncated {div(x, y)};
    return detail::offset_quotient(truncated, y, truncated.rem < 0 ? detail::quotient_sign(x, y) : 0);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 div_euclid(const uint128 x, const uint128 y) noexcept
{
    return x / y;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 div_euclid(const int128 x, const int128 y) noexcept
{
    return div_rem_euclid(x, y).quotient;
}

// Rounds to nearest, breaking an exact tie towards zero
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr div_result<uint128> div_rem_ties_to_zero(const uint128 x, const uint128 y) noexcept
{
    const auto truncated {div(x, y)};
    return detail::offset_quotient(truncated, y, detail::nearest_increment(truncated.rem, y >> 1U, true));
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr div_result<int128> div_rem_ties_to_zero(const int128 x, const int128 y) noexcept
{
    const auto truncated {div(x, y)};
    const auto increment {detail::nearest_increment(detail::abs_remainder(truncated), detail::abs_half_divisor(y), true)};
    return detail::offset_quotient(truncated, y, increment ? detail::quotient_sign(x, y) : 0);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 div_ties_to_zero(const uint128 x, const uint128 y) noexcept
{
    return div_rem_ties_to_zero(x, y).quotient;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 div_ties_to_zero(const int128 x, const int128 y) noexcept
{
    return div_rem_ties_to_zero(x, y).quotient;
}

// Rounds to nearest, breaking an exact tie away from zero
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr div_result<uint128> div_rem_ties_away_zero(const uint128 x, const uint128 y) noexcept
{
    const auto truncated {div(x, y)};
    return detail::offset_quotient(truncated, y, detail::nearest_increment(truncated.rem, y >> 1U, detail::is_odd(y)));
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr div_result<int128> div_rem_ties_away_zero(const int128 x, const int128 y) noexcept
{
    const auto truncated {div(x, y)};
    const auto increment {detail::nearest_increment(detail::abs_remainder(truncated), detail::abs_half_divisor(y), detail::is_odd(y))};
    return detail::offset_quotient(truncated, y, increment ? detail::quotient_sign(x, y) : 0);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 div_ties_away_zero(const uint128 x, const uint128 y) noexcept
{
    return div_rem_ties_away_zero(x, y).quotient;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 div_ties_away_zero(const int128 x, const int128 y) noexcept
{
    return div_rem_ties_away_zero(x, y).quotient;
}

// Rounds to nearest, breaking an exact tie towards positive infinity. A tie only grows the
// magnitude when the quotient is positive.
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr div_result<uint128> div_rem_ties_to_pos_inf(const uint128 x, const uint128 y) noexcept
{
    const auto truncated {div(x, y)};
    return detail::offset_quotient(truncated, y, detail::nearest_increment(truncated.rem, y >> 1U, detail::is_odd(y)));
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr div_result<int128> div_rem_ties_to_pos_inf(const int128 x, const int128 y) noexcept
{
    const auto truncated {div(x, y)};
    const auto sign {detail::quotient_sign(x, y)};
    const auto increment {detail::nearest_increment(detail::abs_remainder(truncated), detail::abs_half_divisor(y), detail::is_odd(y) || sign < 0)};
    return detail::offset_quotient(truncated, y, increment ? sign : 0);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 div_ties_to_pos_inf(const uint128 x, const uint128 y) noexcept
{
    return div_rem_ties_to_pos_inf(x, y).quotient;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 div_ties_to_pos_inf(const int128 x, const int128 y) noexcept
{
    return div_rem_ties_to_pos_inf(x, y).quotient;
}

// Rounds to nearest, breaking an exact tie towards negative infinity. A tie only grows the
// magnitude when the quotient is negative, so an unsigned tie always truncates.
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr div_result<uint128> div_rem_ties_to_neg_inf(const uint128 x, const uint128 y) noexcept
{
    const auto truncated {div(x, y)};
    return detail::offset_quotient(truncated, y, detail::nearest_increment(truncated.rem, y >> 1U, true));
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr div_result<int128> div_rem_ties_to_neg_inf(const int128 x, const int128 y) noexcept
{
    const auto truncated {div(x, y)};
    const auto sign {detail::quotient_sign(x, y)};
    const auto increment {detail::nearest_increment(detail::abs_remainder(truncated), detail::abs_half_divisor(y), detail::is_odd(y) || sign > 0)};
    return detail::offset_quotient(truncated, y, increment ? sign : 0);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 div_ties_to_neg_inf(const uint128 x, const uint128 y) noexcept
{
    return div_rem_ties_to_neg_inf(x, y).quotient;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 div_ties_to_neg_inf(const int128 x, const int128 y) noexcept
{
    return div_rem_ties_to_neg_inf(x, y).quotient;
}

// Rounds to nearest, breaking an exact tie to the odd quotient, so a tie only grows the
// magnitude when truncation would have produced an even quotient
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr div_result<uint128> div_rem_ties_to_odd(const uint128 x, const uint128 y) noexcept
{
    const auto truncated {div(x, y)};
    const auto increment {detail::nearest_increment(truncated.rem, y >> 1U, detail::is_odd(y) || detail::is_odd(truncated.quot))};
    return detail::offset_quotient(truncated, y, increment);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr div_result<int128> div_rem_ties_to_odd(const int128 x, const int128 y) noexcept
{
    const auto truncated {div(x, y)};
    const auto truncate_ties {detail::is_odd(y) || detail::is_odd(truncated.quot)};
    const auto increment {detail::nearest_increment(detail::abs_remainder(truncated), detail::abs_half_divisor(y), truncate_ties)};
    return detail::offset_quotient(truncated, y, increment ? detail::quotient_sign(x, y) : 0);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 div_ties_to_odd(const uint128 x, const uint128 y) noexcept
{
    return div_rem_ties_to_odd(x, y).quotient;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 div_ties_to_odd(const int128 x, const int128 y) noexcept
{
    return div_rem_ties_to_odd(x, y).quotient;
}

// Rounds to nearest, breaking an exact tie to the even quotient, so a tie only grows the
// magnitude when truncation would have produced an odd quotient
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr div_result<uint128> div_rem_ties_to_even(const uint128 x, const uint128 y) noexcept
{
    const auto truncated {div(x, y)};
    const auto increment {detail::nearest_increment(truncated.rem, y >> 1U, detail::is_odd(y) || !detail::is_odd(truncated.quot))};
    return detail::offset_quotient(truncated, y, increment);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr div_result<int128> div_rem_ties_to_even(const int128 x, const int128 y) noexcept
{
    const auto truncated {div(x, y)};
    const auto truncate_ties {detail::is_odd(y) || !detail::is_odd(truncated.quot)};
    const auto increment {detail::nearest_increment(detail::abs_remainder(truncated), detail::abs_half_divisor(y), truncate_ties)};
    return detail::offset_quotient(truncated, y, increment ? detail::quotient_sign(x, y) : 0);
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 div_ties_to_even(const uint128 x, const uint128 y) noexcept
{
    return div_rem_ties_to_even(x, y).quotient;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 div_ties_to_even(const int128 x, const int128 y) noexcept
{
    return div_rem_ties_to_even(x, y).quotient;
}

// The Euclidean remainder, which is always in [0, abs(y)). Only a negative remainder needs
// fixing, and abs(y) is added in unsigned arithmetic so that INT128_MIN is handled.
BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr uint128 rem_euclid(const uint128 x, const uint128 y) noexcept
{
    return x % y;
}

BOOST_INT128_EXPORT BOOST_INT128_HOST_DEVICE constexpr int128 rem_euclid(const int128 x, const int128 y) noexcept
{
    const auto rem {x % y};

    if (rem < 0)
    {
        const uint128 unsigned_rem {rem.high, rem.low};
        return static_cast<int128>(unsigned_rem + static_cast<uint128>(abs(y)));
    }

    return rem;
}

} // namespace int128
} // namespace boost

#endif // BOOST_INT128_NUMERIC_HPP
// ===== END boost/int128/numeric.hpp =====
// ===== BEGIN boost/int128/format.hpp =====
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_FORMAT_HPP
#define BOOST_INT128_FORMAT_HPP

// The feature-test macros below are only visible once <version> has been seen.
// The module build gets them from the global module fragment instead.
#ifndef BOOST_INT128_BUILD_MODULE
#  if __has_include(<version>)
#    include <version>
#  endif
#endif

#if __has_include(<format>) && defined(__cpp_lib_format) && __cpp_lib_format >= 201907L

// [amalgamate] skipped duplicate include of boost/int128/detail/mini_to_chars.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/config.hpp
// [amalgamate] skipped duplicate include of boost/int128/int128.hpp

#ifndef BOOST_INT128_BUILD_MODULE
#include <climits>
#include <limits>
#include <locale>
#include <string>
#include <format>
#include <tuple>
#include <type_traits>
#endif

#define BOOST_INT128_HAS_FORMAT

#if defined(__cpp_lib_constexpr_format) && __cpp_lib_constexpr_format >= 202511L
#  define BOOST_INT128_HAS_CONSTEXPR_FORMAT
#  define BOOST_INT128_CONSTEXPR_FORMAT constexpr
#else
#  define BOOST_INT128_CONSTEXPR_FORMAT
#endif

namespace boost::int128::detail {

enum class sign_option
{
    plus,
    negative,
    space
};

enum class alignment
{
    none,
    left,   // <
    right,  // >
    center  // ^
};

// Everything the parser learns from one replacement field
struct format_spec
{
    int base {10};
    int padding_digits {0};     // A literal width
    int width_arg_id {-1};      // The argument that holds the width, or -1
    sign_option sign {sign_option::negative};
    bool is_upper {false};
    bool prefix {false};
    bool zero_pad {false};
    bool localized {false};     // The L option
    bool as_char {false};       // The c presentation type
    char fill_char {' '};
    alignment align {alignment::none};
};

// Reads the decimal digits at it into value and returns the position after them.
// A number that does not fit in an int is an error, so the accumulation never overflows.
template <typename Iterator>
constexpr auto parse_bounded_number(Iterator it, const Iterator end, int& value, const char* message) -> Iterator
{
    static_cast<void>(message); // Unused when exceptions are disabled

    while (it != end && *it >= '0' && *it <= '9')
    {
        const auto digit {static_cast<int>(*it - '0')};
        if (value > (INT_MAX - digit) / 10)
        {
            BOOST_INT128_THROW_EXCEPTION(std::format_error(message));
        }
        else
        {
            value = value * 10 + digit;
        }
        ++it;
    }

    return it;
}

// Parses [[fill]align][sign][#][0][width][L][type] into spec and returns the end of the field.
// The width is a number, or an argument reference: {} or {n}.
template <typename ParseContext>
constexpr auto parse_impl(ParseContext& ctx, format_spec& spec)
{
    auto it {ctx.begin()};

    // Parse fill and alignment: [[fill]align]
    // Alignment characters are: < (left), > (right), ^ (center)
    if (it != ctx.end())
    {
        // Check if we have [fill]align (fill char followed by alignment)
        auto next = it;
        ++next;
        if (next != ctx.end() && (*next == '<' || *next == '>' || *next == '^'))
        {
            spec.fill_char = *it;
            it = next;
            switch (*it)
            {
                case '<':
                    spec.align = alignment::left;
                    break;
                case '>':
                    spec.align = alignment::right;
                    break;
                case '^':
                    spec.align = alignment::center;
                    break;
                default:                        // LCOV_EXCL_LINE
                    BOOST_INT128_UNREACHABLE;   // LCOV_EXCL_LINE
            }
            ++it;
        }
        // Check if we just have align (no fill char)
        else if (*it == '<' || *it == '>' || *it == '^')
        {
            switch (*it)
            {
                case '<':
                    spec.align = alignment::left;
                    break;
                case '>':
                    spec.align = alignment::right;
                    break;
                case '^':
                    spec.align = alignment::center;
                    break;
                default:                        // LCOV_EXCL_LINE
                    BOOST_INT128_UNREACHABLE;   // LCOV_EXCL_LINE
            }
            ++it;
        }
    }

    // Handle sign or space
    if (it != ctx.end())
    {
        switch (*it) {
            case ' ':
                spec.sign = sign_option::space;
                ++it;
                break;
            case '+':
                spec.sign = sign_option::plus;
                ++it;
                break;
            case '-':
                spec.sign = sign_option::negative;
                ++it;
                break;
            default:
                break;
        }
    }

    // Alternate form option
    if (it != ctx.end() && *it == '#')
    {
        spec.prefix = true;
        ++it;
    }

    // Zero-pad flag (std::format places '0' before the width)
    if (it != ctx.end() && *it == '0')
    {
        spec.zero_pad = true;
        ++it;
    }

    // Parse the width. Any width that fits in an int is accepted; a larger one is an error.
    if (it != ctx.end() && *it == '{')
    {
        // The width comes from an argument, which is resolved when the value is formatted
        ++it;
        int arg_id {0};
        if (it != ctx.end() && *it == '}')
        {
            arg_id = static_cast<int>(ctx.next_arg_id());
        }
        else if (it != ctx.end() && *it >= '0' && *it <= '9')
        {
            // An index is 0 or starts with a nonzero digit
            if (*it == '0')
            {
                ++it;
            }
            else
            {
                it = parse_bounded_number(it, ctx.end(), arg_id, "Argument index is too large");
            }

            ctx.check_arg_id(static_cast<std::size_t>(arg_id));
        }
        else
        {
            BOOST_INT128_THROW_EXCEPTION(std::format_error("Expected an argument index or '}' in the width"));
        }

        if (it != ctx.end() && *it == '}')
        {
            spec.width_arg_id = arg_id;
            ++it;

            // Where the context knows the argument types (C++26), check that the width can be an integer
            if constexpr (requires { ctx.check_dynamic_spec_integral(static_cast<std::size_t>(arg_id)); })
            {
                ctx.check_dynamic_spec_integral(static_cast<std::size_t>(arg_id));
            }
        }
        else
        {
            BOOST_INT128_THROW_EXCEPTION(std::format_error("Expected '}' after the width argument"));
        }
    }
    else
    {
        it = parse_bounded_number(it, ctx.end(), spec.padding_digits, "Width is too large");
    }

    // Locale specific form
    if (it != ctx.end() && *it == 'L')
    {
        spec.localized = true;
        ++it;
    }

    // Integer presentation
    if (it != ctx.end() && *it != '}')
    {
        switch (*it++)
        {
            case 'b':
                spec.base = 2;
                break;
            case 'B':
                spec.base = 2;
                spec.is_upper = true;
                break;

            case 'o':
                spec.base = 8;
                break;

            case 'd':
                spec.base = 10;
                break;

            case 'x':
                spec.base = 16;
                break;
            case 'X':
                spec.base = 16;
                spec.is_upper = true;
                break;

            case 'c':
                spec.as_char = true;
                break;

            default:                                                                                // LCOV_EXCL_LINE
                BOOST_INT128_THROW_EXCEPTION(std::format_error("Unsupported format specifier"));    // LCOV_EXCL_LINE
        }
    }

    // A character has no sign, prefix or zero fill: those options are accepted and ignored
    if (spec.as_char)
    {
        spec.zero_pad = false;
    }

    // Verify we're at the closing brace
    if (it != ctx.end() && *it != '}')
    {
        BOOST_INT128_THROW_EXCEPTION(std::format_error("Expected '}' in format string")); // LCOV_EXCL_LINE
    }

    return it;
}

// Takes the width from a format argument. Only the standard integer types hold a width, and the value
// must be non-negative and no larger than INT_MAX. Anything else gives -1.
struct width_visitor
{
    template <typename U>
    constexpr auto operator()([[maybe_unused]] const U value) const -> int
    {
        int result {-1};

        if constexpr (std::is_same_v<U, int> || std::is_same_v<U, unsigned> ||
                      std::is_same_v<U, long long> || std::is_same_v<U, unsigned long long>)
        {
            bool non_negative {true};
            if constexpr (std::is_signed_v<U>)
            {
                non_negative = value >= 0;
            }

            if (non_negative && static_cast<unsigned long long>(value) <= static_cast<unsigned long long>(INT_MAX))
            {
                result = static_cast<int>(value);
            }
        }

        return result;
    }
};

template <typename FormatContext>
BOOST_INT128_CONSTEXPR_FORMAT auto dynamic_width(FormatContext& ctx, const int arg_id) -> std::size_t
{
    const auto arg {ctx.arg(static_cast<std::size_t>(arg_id))};

    // C++26 replaces std::visit_format_arg with a member function, and deprecates the former
    int width {-1};
    if constexpr (requires { arg.visit(width_visitor{}); })
    {
        width = arg.visit(width_visitor{});
    }
    else
    {
        width = std::visit_format_arg(width_visitor{}, arg);
    }

    if (width < 0)
    {
        BOOST_INT128_THROW_EXCEPTION(std::format_error("The width argument must be a non-negative standard integer no larger than INT_MAX"));
    }

    return width < 0 ? std::size_t{0} : static_cast<std::size_t>(width);
}

// Inserts the separator of the locale between the digit groups of s (the digits only, no sign or prefix).
// The last group size repeats; a size of zero or less, or CHAR_MAX, ends the grouping.
inline void group_digits(std::string& s, const std::locale& loc)
{
    const auto& facet {std::use_facet<std::numpunct<char>>(loc)};
    const auto grouping {facet.grouping()};
    const auto separator {facet.thousands_sep()};

    std::string result;
    std::size_t group_index {0};
    auto remaining {s.size()};

    while (remaining != 0U)
    {
        std::size_t group_size {0};
        if (!grouping.empty())
        {
            const auto index {group_index < grouping.size() ? group_index : grouping.size() - 1U};
            const auto size_value {static_cast<int>(grouping[index])};
            if (size_value > 0 && size_value != CHAR_MAX)
            {
                group_size = static_cast<std::size_t>(size_value);
            }
        }

        // No more groups: the remaining digits stay together
        if (group_size == 0U || group_size >= remaining)
        {
            result.insert(0, s, 0, remaining);
            break;
        }

        result.insert(0, s, remaining - group_size, group_size);
        result.insert(result.begin(), separator);
        remaining -= group_size;
        ++group_index;
    }

    s = result;
}

// Converts a value to the character it names. A value outside the range of char is an error.
template <typename T>
constexpr auto integer_to_char(const T v) -> char
{
    bool in_range {v <= T{static_cast<int>((std::numeric_limits<char>::max)())}};

    if constexpr (std::is_same_v<T, boost::int128::int128>)
    {
        in_range = in_range && v >= T{static_cast<int>((std::numeric_limits<char>::min)())};
    }

    char result {};
    if (in_range)
    {
        result = static_cast<char>(static_cast<int>(v));
    }
    else
    {
        BOOST_INT128_THROW_EXCEPTION(std::format_error("The value is not representable as a character"));
    }

    return result;
}

template <typename T>
struct is_library_type_impl
{
    static constexpr bool value {std::is_same_v<T, boost::int128::uint128> || std::is_same_v<T, boost::int128::int128>};
};

template <typename T>
BOOST_INT128_INLINE_CONSTEXPR bool is_library_type_v = is_library_type_impl<T>::value;

template <typename T>
concept is_library_type = is_library_type_v<T>;

} // namespace boost::int128::detail

namespace std {

template <boost::int128::detail::is_library_type T>
struct formatter<T>
{
    boost::int128::detail::format_spec spec {};

    constexpr formatter() = default;

    constexpr auto parse(format_parse_context& ctx)
    {
        spec = boost::int128::detail::format_spec{};

        return boost::int128::detail::parse_impl(ctx, spec);
    }

    template <typename FormatContext>
    BOOST_INT128_CONSTEXPR_FORMAT auto format(T v, FormatContext& ctx) const
    {
        const std::size_t width {spec.width_arg_id >= 0 ? boost::int128::detail::dynamic_width(ctx, spec.width_arg_id)
                                                        : static_cast<std::size_t>(spec.padding_digits)};

        std::string s;

        if (spec.as_char)
        {
            s.push_back(boost::int128::detail::integer_to_char(v));
        }
        else
        {
            char buffer[boost::int128::detail::mini_to_chars_buffer_size];
            bool isneg {false};
            boost::int128::uint128 abs_v {};

            if constexpr (std::is_same_v<T, boost::int128::int128>)
            {
                if (v < 0)
                {
                    isneg = true;
                    // Can't negate int128::min(), handle specially
                    if (v == (std::numeric_limits<T>::min)())
                    {
                        abs_v = boost::int128::uint128{UINT64_C(0x8000000000000000), 0};
                    }
                    else
                    {
                        abs_v = static_cast<boost::int128::uint128>(-v);
                    }
                }
                else
                {
                    abs_v = static_cast<boost::int128::uint128>(v);
                }
            }
            else
            {
                abs_v = static_cast<boost::int128::uint128>(v);
            }

            // The buffer ends in a terminator, which is not part of the digits
            const auto end {boost::int128::detail::mini_to_chars(buffer, abs_v, spec.base, spec.is_upper)};
            s.assign(end, buffer + sizeof(buffer) - 1);

            if (spec.localized)
            {
                boost::int128::detail::group_digits(s, ctx.locale());
            }

            // The alternate form never adds an octal prefix to a zero: std::format("{:#o}", 0) is "0"
            const bool add_prefix {spec.prefix && !(spec.base == 8 && abs_v == 0U)};

            // Calculate prefix length that will be added later
            std::size_t prefix_len {0};
            if (add_prefix)
            {
                switch (spec.base)
                {
                    case 2:
                    case 16:
                        prefix_len = 2;  // "0b", "0B", "0x", or "0X"
                        break;
                    case 8:
                        prefix_len = 1;  // "0"
                        break;
                    default:
                        break;
                }
            }

            // Calculate sign length that will be added later
            std::size_t sign_len {0};
            if (spec.sign == boost::int128::detail::sign_option::plus || spec.sign == boost::int128::detail::sign_option::space || isneg)
            {
                sign_len = 1;
            }

            // Zero-padding applies only with the '0' flag and no explicit alignment.
            // Account for prefix and sign in the padding calculation.
            if (spec.zero_pad && spec.align == boost::int128::detail::alignment::none && width > 0U)
            {
                auto target_digit_width {width};
                if (target_digit_width > prefix_len + sign_len)
                {
                    target_digit_width -= prefix_len + sign_len;
                }
                else
                {
                    target_digit_width = 0;
                }

                if (s.size() < target_digit_width)
                {
                    s.insert(s.begin(), target_digit_width - s.size(), '0');
                }
            }

            if (add_prefix)
            {
                switch (spec.base)
                {
                    case 2:
                        if (spec.is_upper)
                        {
                            s.insert(s.begin(), 'B');
                        }
                        else
                        {
                            s.insert(s.begin(), 'b');
                        }
                        s.insert(s.begin(), '0');
                        break;
                    case 8:
                        s.insert(s.begin(), '0');
                        break;
                    case 16:
                        if (spec.is_upper)
                        {
                            s.insert(s.begin(), 'X');
                        }
                        else
                        {
                            s.insert(s.begin(), 'x');
                        }
                        s.insert(s.begin(), '0');
                        break;
                    default:
                        // Nothing to do
                        break;
                }
            }

            // Insert our sign
            switch (spec.sign)
            {
                case boost::int128::detail::sign_option::plus:
                    if (isneg)
                    {
                        s.insert(s.begin(), '-');
                    }
                    else
                    {
                        s.insert(s.begin(), '+');
                    }
                    break;
                case boost::int128::detail::sign_option::space:
                    if (!isneg)
                    {
                        s.insert(s.begin(), ' ');
                    }
                    if constexpr (std::is_same_v<T, boost::int128::int128>)
                    {
                        if (isneg)
                        {
                            s.insert(s.begin(), '-');
                        }
                    }
                    break;
                case boost::int128::detail::sign_option::negative:
                    if constexpr (std::is_same_v<T, boost::int128::int128>)
                    {
                        if (isneg)
                        {
                            s.insert(s.begin(), '-');
                        }
                    }
                    break;
                default:                        // LCOV_EXCL_LINE
                    BOOST_INT128_UNREACHABLE;   // LCOV_EXCL_LINE
            }
        }

        // An explicit alignment wins; otherwise integers align right (matching std::format)
        // and a character aligns left. Zero padding was applied above.
        if (s.size() < width &&
            (spec.align != boost::int128::detail::alignment::none || !spec.zero_pad))
        {
            auto fill_count {width - s.size()};
            auto effective_align {spec.align};
            if (effective_align == boost::int128::detail::alignment::none)
            {
                effective_align = spec.as_char ? boost::int128::detail::alignment::left : boost::int128::detail::alignment::right;
            }

            switch (effective_align)
            {
                case boost::int128::detail::alignment::left:
                    s.append(fill_count, spec.fill_char);
                    break;
                case boost::int128::detail::alignment::right:
                    s.insert(s.begin(), fill_count, spec.fill_char);
                    break;
                case boost::int128::detail::alignment::center:
                {
                    auto left_fill = fill_count / 2;
                    auto right_fill = fill_count - left_fill;
                    s.insert(s.begin(), left_fill, spec.fill_char);
                    s.append(right_fill, spec.fill_char);
                    break;
                }
                default:                        // LCOV_EXCL_LINE
                    break;                      // LCOV_EXCL_LINE
            }
        }

        return std::format_to(ctx.out(), "{}", s);
    }
};

} // namespace std

#endif

#endif // BOOST_INT128_FORMAT_HPP
// ===== END boost/int128/format.hpp =====
// ===== BEGIN boost/int128/limits.hpp =====
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_LIMITS_HPP
#define BOOST_INT128_LIMITS_HPP

// [amalgamate] skipped duplicate include of boost/int128/detail/int128_imp.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/uint128_imp.hpp

#endif // BOOST_INT128_LIMITS_HPP
// ===== END boost/int128/limits.hpp =====
// ===== BEGIN boost/int128/climits.hpp =====
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_CLIMITS_HPP
#define BOOST_INT128_CLIMITS_HPP

// [amalgamate] skipped duplicate include of boost/int128/detail/int128_imp.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/uint128_imp.hpp
#include <climits>

#define BOOST_INT128_UINT128_MAX boost::int128::uint128{UINT64_MAX, UINT64_MAX}

#define BOOST_INT128_INT128_MIN  boost::int128::int128{INT64_MIN, 0}
#define BOOST_INT128_INT128_MAX  boost::int128::int128{INT64_MAX, UINT64_MAX}

#endif // BOOST_INT128_CLIMITS_HPP
// ===== END boost/int128/climits.hpp =====
// [amalgamate] skipped duplicate include of boost/int128/cstdlib.hpp
// ===== BEGIN boost/int128/string.hpp =====
// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_STRING_HPP
#define BOOST_INT128_STRING_HPP

// [amalgamate] skipped duplicate include of boost/int128/int128.hpp
// [amalgamate] skipped duplicate include of boost/int128/detail/mini_to_chars.hpp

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
// ===== END boost/int128/string.hpp =====
// [amalgamate] skipped duplicate include of boost/int128/utilities.hpp
// ===== BEGIN boost/int128/hash.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT128_HASH_HPP
#define BOOST_INT128_HASH_HPP

// [amalgamate] skipped duplicate include of boost/int128/int128.hpp

#ifndef BOOST_INT128_BUILD_MODULE

#include <cstddef>
#include <cstdint>
#include <functional>

#endif

namespace boost {
namespace int128 {
namespace detail {

// The cast is only useless for 64-bit platforms
// Without we get an implicit conversion warning which is arguably worse
#if defined(__GNUC__) && !defined(__clang__)
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wuseless-cast"
#endif

// splitmix64 finalizer: mixes all 64 input bits into the result before any narrowing to size_t.
// This is required for correctness on platforms where size_t is 32 bits
inline std::size_t hash_finalize_64(std::uint64_t v) noexcept
{
    v ^= v >> 30;
    v *= UINT64_C(0xbf58476d1ce4e5b9);
    v ^= v >> 27;
    v *= UINT64_C(0x94d049bb133111eb);
    v ^= v >> 31;
    return static_cast<std::size_t>(v);
}

#if defined(__GNUC__) && !defined(__clang__)
#  pragma GCC diagnostic pop
#endif

} // namespace detail
} // namespace int128
} // namespace boost

namespace std {

template <>
struct hash<boost::int128::int128>
{
    auto operator()(const boost::int128::int128 v) const noexcept -> std::size_t
    {
        const std::size_t low_hash {boost::int128::detail::hash_finalize_64(v.low)};
        const std::size_t high_hash {boost::int128::detail::hash_finalize_64(v.high)};

        // boost::hash_combine style mixing of the two finalized halves
        constexpr std::size_t golden_ratio {0x9e3779b9U};
        return low_hash ^ (high_hash + golden_ratio + (low_hash << 6) + (low_hash >> 2));
    }
};

template <>
struct hash<boost::int128::uint128>
{
    auto operator()(const boost::int128::uint128 v) const noexcept -> std::size_t
    {
        const std::size_t low_hash {boost::int128::detail::hash_finalize_64(v.low)};
        const std::size_t high_hash {boost::int128::detail::hash_finalize_64(v.high)};

        // boost::hash_combine style mixing of the two finalized halves
        constexpr std::size_t golden_ratio {0x9e3779b9U};
        return low_hash ^ (high_hash + golden_ratio + (low_hash << 6) + (low_hash >> 2));
    }
};

} // namespace std

namespace boost {
namespace int128 {

inline std::size_t hash_value(const uint128 v) noexcept
{
    return std::hash<uint128>{}(v);
}

inline std::size_t hash_value(const int128 v) noexcept
{
    return std::hash<int128>{}(v);
}

} // namespace int128
} // namespace boost

#endif // BOOST_INT128_HASH_HPP
// ===== END boost/int128/hash.hpp =====

#endif // BOOST_INT128_HPP
// ===== END boost/int128.hpp =====
