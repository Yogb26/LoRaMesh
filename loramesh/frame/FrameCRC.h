/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : FrameCRC.h
 *  Description : Generic CRC algorithms for frame validation.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{
namespace Frame
{

//==============================================================================
// CRC Types
//==============================================================================

enum class CRCType : std::uint8_t
{
    None = 0,

    CRC8,

    CRC16_CCITT,

    CRC32
};

//==============================================================================
// CRC
//==============================================================================

class CRC
{
public:

    //----------------------------------------------------------------------
    // CRC-8
    //----------------------------------------------------------------------

    [[nodiscard]]
    static std::uint8_t crc8(
        const void* data,
        std::size_t length) noexcept;

    //----------------------------------------------------------------------
    // CRC-16 (CCITT-FALSE)
    // Polynomial : 0x1021
    // Init       : 0xFFFF
    //----------------------------------------------------------------------

    [[nodiscard]]
    static std::uint16_t crc16(
        const void* data,
        std::size_t length) noexcept;

    //----------------------------------------------------------------------
    // CRC-32
    // Polynomial : 0x04C11DB7
    //----------------------------------------------------------------------

    [[nodiscard]]
    static std::uint32_t crc32(
        const void* data,
        std::size_t length) noexcept;

    //----------------------------------------------------------------------
    // Verify
    //----------------------------------------------------------------------

    [[nodiscard]]
    static bool verify16(
        const void* data,
        std::size_t length,
        std::uint16_t expected) noexcept;

    [[nodiscard]]
    static bool verify32(
        const void* data,
        std::size_t length,
        std::uint32_t expected) noexcept;

private:

    CRC() = delete;
};

} // namespace Frame
} // namespace LoRaMesh