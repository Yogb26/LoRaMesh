/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : Endian.h
 *  Description : Endianness utilities.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>
#include <type_traits>

namespace LoRaMesh
{

//==============================================================================
// Endian Type
//==============================================================================

enum class Endian : uint8_t
{
    Little,

    Big,

    Native
};

//==============================================================================
// Endian Detection
//==============================================================================

#if defined(__BYTE_ORDER__) && (__BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)

inline constexpr Endian NativeEndian =
    Endian::Big;

#else

inline constexpr Endian NativeEndian =
    Endian::Little;

#endif

//==============================================================================
// Byte Swap
//==============================================================================

[[nodiscard]]
constexpr uint8_t ByteSwap(
    uint8_t value) noexcept
{
    return value;
}

[[nodiscard]]
constexpr int8_t ByteSwap(
    int8_t value) noexcept
{
    return value;
}

[[nodiscard]]
constexpr uint16_t ByteSwap(
    uint16_t value) noexcept
{
    return static_cast<uint16_t>(
        ((value & 0x00FFu) << 8) |
        ((value & 0xFF00u) >> 8));
}

[[nodiscard]]
constexpr int16_t ByteSwap(
    int16_t value) noexcept
{
    return static_cast<int16_t>(
        ByteSwap(
            static_cast<uint16_t>(value)));
}

[[nodiscard]]
constexpr uint32_t ByteSwap(
    uint32_t value) noexcept
{
    return
        ((value & 0x000000FFUL) << 24) |
        ((value & 0x0000FF00UL) << 8)  |
        ((value & 0x00FF0000UL) >> 8)  |
        ((value & 0xFF000000UL) >> 24);
}

[[nodiscard]]
constexpr int32_t ByteSwap(
    int32_t value) noexcept
{
    return static_cast<int32_t>(
        ByteSwap(
            static_cast<uint32_t>(value)));
}

[[nodiscard]]
constexpr uint64_t ByteSwap(
    uint64_t value) noexcept
{
    return

        ((value & 0x00000000000000FFULL) << 56) |
        ((value & 0x000000000000FF00ULL) << 40) |
        ((value & 0x0000000000FF0000ULL) << 24) |
        ((value & 0x00000000FF000000ULL) << 8 ) |

        ((value & 0x000000FF00000000ULL) >> 8 ) |
        ((value & 0x0000FF0000000000ULL) >> 24) |
        ((value & 0x00FF000000000000ULL) >> 40) |
        ((value & 0xFF00000000000000ULL) >> 56);
}

[[nodiscard]]
constexpr int64_t ByteSwap(
    int64_t value) noexcept
{
    return static_cast<int64_t>(
        ByteSwap(
            static_cast<uint64_t>(value)));
}