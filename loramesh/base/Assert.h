/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : Assert.h
 * Description : Assertion macros and compiler hints.
 *
 ******************************************************************************/

#pragma once

#include <cassert>

namespace LoRaMesh
{

    //==============================================================================
    // Compiler Hints
    //==============================================================================

#if defined(__GNUC__) || defined(__clang__)

#define LM_LIKELY(x) (__builtin_expect(!!(x), 1))
#define LM_UNLIKELY(x) (__builtin_expect(!!(x), 0))
#define LM_UNREACHABLE() __builtin_unreachable()

#elif defined(_MSC_VER)

#define LM_LIKELY(x) (x)
#define LM_UNLIKELY(x) (x)
#define LM_UNREACHABLE() __assume(false)

#else

#define LM_LIKELY(x) (x)
#define LM_UNLIKELY(x) (x)
#define LM_UNREACHABLE() ((void)0)

#endif

    //==============================================================================
    // Assertions
    //==============================================================================

#ifndef LM_ASSERT

#ifdef NDEBUG

#define LM_ASSERT(expr) ((void)0)

#else

#define LM_ASSERT(expr) assert(expr)

#endif

#endif

    //==============================================================================
    // Verify
    //==============================================================================

#ifdef NDEBUG

#define LM_VERIFY(expr) ((void)(expr))

#else

#define LM_VERIFY(expr) LM_ASSERT(expr)

#endif

    //==============================================================================
    // Static Assert
    //==============================================================================

#define LM_STATIC_ASSERT(expr, msg) static_assert((expr), msg)

    //==============================================================================
    // LM_ASSUME
    //==============================================================================

#if defined(__GNUC__) || defined(__clang__)
#define LM_ASSUME(expr)              \
    do                               \
    {                                \
        if (!(expr))                 \
            __builtin_unreachable(); \
    } while (0)
#elif defined(_MSC_VER)
#define LM_ASSUME(expr) __assume(expr)
#else
#define LM_ASSUME(expr) ((void)0)
#endif

    //==============================================================================
    // LM_DEBUG_BREAK
    //==============================================================================

#if defined(_MSC_VER)
#define LM_DEBUG_BREAK() __debugbreak()
#elif defined(__GNUC__) || defined(__clang__)
#define LM_DEBUG_BREAK() __builtin_trap()
#else
#define LM_DEBUG_BREAK() abort()
#endif

    //==============================================================================
    // LM_DEBUG_BREAK
    //==============================================================================

#if defined(_MSC_VER)
#define LM_DEBUG_BREAK() __debugbreak()
#elif defined(__GNUC__) || defined(__clang__)
#define LM_DEBUG_BREAK() __builtin_trap()
#else
#define LM_DEBUG_BREAK() abort()
#endif

    //==============================================================================
    // LM_PANIC
    //==============================================================================

#define LM_PANIC(msg)            \
    do                           \
    {                            \
        LM_ASSERT(false && msg); \
        LM_UNREACHABLE();        \
    } while (0)

    //==============================================================================
    // LM_TODO
    //==============================================================================   

#define LM_TODO() \
    LM_PANIC("TODO")

    //==============================================================================
    // LM_NOT_IMPLEMENTED
    //==============================================================================

#define LM_NOT_IMPLEMENTED() \
    LM_PANIC("Not Implemented")

} // namespace LoRaMesh