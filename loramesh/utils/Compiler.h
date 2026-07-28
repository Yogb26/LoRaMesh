/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : Compiler.h
 *  Description : Compiler abstraction layer.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>

/******************************************************************************
 *
 * Compiler Detection
 *
 ******************************************************************************/

#if defined(__clang__)

    #define LORAMESH_COMPILER_CLANG     1
    #define LORAMESH_COMPILER_NAME      "Clang"

#elif defined(__GNUC__)

    #define LORAMESH_COMPILER_GCC       1
    #define LORAMESH_COMPILER_NAME      "GNU GCC"

#elif defined(_MSC_VER)

    #define LORAMESH_COMPILER_MSVC      1
    #define LORAMESH_COMPILER_NAME      "MSVC"

#else

    #error Unsupported compiler.

#endif

/******************************************************************************
 *
 * C++ Version Check
 *
 ******************************************************************************/

#if (__cplusplus < 201703L)

#error LoRaMeshSDK requires C++17 or newer.

#endif

/******************************************************************************
 *
 * Force Inline
 *
 ******************************************************************************/

#if defined(_MSC_VER)

    #define LORAMESH_FORCE_INLINE __forceinline

#else

    #define LORAMESH_FORCE_INLINE inline __attribute__((always_inline))

#endif

/******************************************************************************
 *
 * No Inline
 *
 ******************************************************************************/

#if defined(_MSC_VER)

    #define LORAMESH_NO_INLINE __declspec(noinline)

#else

    #define LORAMESH_NO_INLINE __attribute__((noinline))

#endif

/******************************************************************************
 *
 * Branch Prediction
 *
 ******************************************************************************/

#if defined(__GNUC__) || defined(__clang__)

    #define LORAMESH_LIKELY(x)     (__builtin_expect(!!(x),1))
    #define LORAMESH_UNLIKELY(x)   (__builtin_expect(!!(x),0))

#else

    #define LORAMESH_LIKELY(x)     (x)
    #define LORAMESH_UNLIKELY(x)   (x)

#endif

/******************************************************************************
 *
 * Unreachable
 *
 ******************************************************************************/

#if defined(__GNUC__) || defined(__clang__)

    #define LORAMESH_UNREACHABLE() __builtin_unreachable()

#elif defined(_MSC_VER)

    #define LORAMESH_UNREACHABLE() __assume(false)

#else

    #define LORAMESH_UNREACHABLE()

#endif

/******************************************************************************
 *
 * Fallthrough
 *
 ******************************************************************************/

#if defined(__has_cpp_attribute)

    #if __has_cpp_attribute(fallthrough)

        #define LORAMESH_FALLTHROUGH [[fallthrough]]

    #else

        #define LORAMESH_FALLTHROUGH

    #endif

#else

    #define LORAMESH_FALLTHROUGH

#endif

/******************************************************************************
 *
 * Maybe Unused
 *
 ******************************************************************************/

#if defined(__has_cpp_attribute)

    #if __has_cpp_attribute(maybe_unused)

        #define LORAMESH_UNUSED [[maybe_unused]]

    #else

        #define LORAMESH_UNUSED

    #endif

#else

    #define LORAMESH_UNUSED

#endif

/******************************************************************************
 *
 * Restrict Pointer
 *
 ******************************************************************************/

#if defined(_MSC_VER)

    #define LORAMESH_RESTRICT __restrict

#else

    #define LORAMESH_RESTRICT __restrict__

#endif

/******************************************************************************
 *
 * Alignment
 *
 ******************************************************************************/

#if defined(_MSC_VER)

    #define LORAMESH_ALIGN(x) __declspec(align(x))

#else

    #define LORAMESH_ALIGN(x) __attribute__((aligned(x)))

#endif

/******************************************************************************
 *
 * Packed Structure
 *
 ******************************************************************************/

#if defined(_MSC_VER)

    #define LORAMESH_PACKED

#else

    #define LORAMESH_PACKED __attribute__((packed))

#endif

/******************************************************************************
 *
 * Deprecated
 *
 ******************************************************************************/

#if defined(__GNUC__) || defined(__clang__)

    #define LORAMESH_DEPRECATED(msg) \
        __attribute__((deprecated(msg)))

#elif defined(_MSC_VER)

    #define LORAMESH_DEPRECATED(msg) \
        __declspec(deprecated(msg))

#else

    #define LORAMESH_DEPRECATED(msg)

#endif

/******************************************************************************
 *
 * Debug Break
 *
 ******************************************************************************/

#if defined(_MSC_VER)

    #define LORAMESH_DEBUG_BREAK() __debugbreak()

#elif defined(__GNUC__) || defined(__clang__)

    #define LORAMESH_DEBUG_BREAK() __builtin_trap()

#else

    #define LORAMESH_DEBUG_BREAK()

#endif

/******************************************************************************
 *
 * Export
 *
 ******************************************************************************/

#if defined(_WIN32)

    #define LORAMESH_EXPORT __declspec(dllexport)

#else

    #define LORAMESH_EXPORT

#endif

/******************************************************************************
 *
 * Static Assert Wrapper
 *
 ******************************************************************************/

#define LORAMESH_STATIC_ASSERT(expr,msg) \
    static_assert((expr),(msg))

/******************************************************************************
 *
 * Version Helpers
 *
 ******************************************************************************/

#define LORAMESH_CPP17 201703L
#define LORAMESH_CPP20 202002L
#define LORAMESH_CPP23 202302L

/******************************************************************************
 *
 * Build Information
 *
 ******************************************************************************/

#define LORAMESH_FILE     __FILE__
#define LORAMESH_LINE     __LINE__
#define LORAMESH_FUNCTION __func__

/******************************************************************************
 *
 * Namespace
 *
 ******************************************************************************/

namespace LoRaMesh
{

/**
 * @brief Returns compiler name.
 */
constexpr const char* CompilerName() noexcept
{
    return LORAMESH_COMPILER_NAME;
}

/**
 * @brief Returns true if compiling with C++17 or newer.
 */
constexpr bool IsCpp17() noexcept
{
    return (__cplusplus >= LORAMESH_CPP17);
}

/**
 * @brief Returns true if compiling with C++20.
 */
constexpr bool IsCpp20() noexcept
{
    return (__cplusplus >= LORAMESH_CPP20);
}

/**
 * @brief Returns true if compiling with C++23.
 */
constexpr bool IsCpp23() noexcept
{
    return (__cplusplus >= LORAMESH_CPP23);
}

} // namespace LoRaMesh