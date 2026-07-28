/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : AckHeader.h
 *  Description : Acknowledgement packet header.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

namespace LoRaMesh
{

/**
 * @brief Packet acknowledgement header.
 *
 * Used by PacketType::DataAck and other ACK-based protocol messages.
 *
 * Serialized Size : 3 Bytes
 *
 * Byte Layout
 * -------------------------------------------------------------------------
 * Byte 0-1 : Sequence Number
 * Byte 2   : Status
 */
struct AckHeader
{
    /**
     * @brief Sequence number being acknowledged.
     */
    uint16_t sequence = 0;

    /**
     * @brief ACK status.
     *
     * 0 = Failure
     * 1 = Success
     */
    uint8_t status = 1;

    //----------------------------------------------------------------------
    // Helpers
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr bool success() const noexcept
    {
        return status != 0;
    }

    [[nodiscard]]
    constexpr bool failed() const noexcept
    {
        return status == 0;
    }

    //----------------------------------------------------------------------
    // Reset
    //----------------------------------------------------------------------

    constexpr void reset() noexcept
    {
        *this = {};
    }

    //----------------------------------------------------------------------
    // Validation
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr bool isValid() const noexcept
    {
        return status <= 1;
    }

    //----------------------------------------------------------------------
    // Constants
    //----------------------------------------------------------------------

    static constexpr std::size_t SerializedSize = 3;
};

} // namespace LoRaMesh