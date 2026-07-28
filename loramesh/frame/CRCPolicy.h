/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : CRCPolicy.h
 *  Description : Common CRC algorithms used throughout the SDK.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{
namespace Frame
{

class CRCPolicy
{
public:

    CRCPolicy() = delete;
    ~CRCPolicy() = delete;

    //--------------------------------------------------------------------------
    // CRC-8
    //--------------------------------------------------------------------------

    [[nodiscard]]
    static std::uint8_t crc8(
        const std::uint8_t* data,
        std::size_t length) noexcept;

    //--------------------------------------------------------------------------
    // CRC-16 CCITT-FALSE
    //
    // Polynomial : 0x1021
    // Initial    : 0xFFFF
    // XOR Out    : 0x0000
    //
    //--------------------------------------------------------------------------

    [[nodiscard]]
    static std::uint16_t crc16(
        const std::uint8_t* data,
        std::size_t length) noexcept;

    //--------------------------------------------------------------------------
    // CRC-32 IEEE 802.3
    //--------------------------------------------------------------------------

    [[nodiscard]]
    static std::uint32_t crc32(
        const std::uint8_t* data,
        std::size_t length) noexcept;

    //--------------------------------------------------------------------------
    // Verify Helpers
    //--------------------------------------------------------------------------

    [[nodiscard]]
    static bool verify16(
        const std::uint8_t* data,
        std::size_t length,
        std::uint16_t expected) noexcept;

    [[nodiscard]]
    static bool verify32(
        const std::uint8_t* data,
        std::size_t length,
        std::uint32_t expected) noexcept;
};

} // namespace Frame
} // namespace LoRaMesh