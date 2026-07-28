/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : MeshNeighbor.h
 *  Description : Mesh neighbor information.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

#include "MeshAddress.h"
#include "MeshTypes.h"

namespace LoRaMesh
{

//==============================================================================
// Mesh Neighbor
//==============================================================================

struct MeshNeighbor
{
    //--------------------------------------------------------------------------
    // Identification
    //--------------------------------------------------------------------------

    MeshAddress address;

    NodeType nodeType { NodeType::Router };

    NeighborState state { NeighborState::Unknown };

    //--------------------------------------------------------------------------
    // Link Information
    //--------------------------------------------------------------------------

    std::int16_t rssi = 0;

    std::uint8_t lqi = 0;

    std::uint8_t hopCount = 1;

    //--------------------------------------------------------------------------
    // Statistics
    //--------------------------------------------------------------------------

    std::uint32_t packetsReceived = 0;

    std::uint32_t packetsTransmitted = 0;

    std::uint32_t packetErrors = 0;

    //--------------------------------------------------------------------------
    // Timing
    //--------------------------------------------------------------------------

    std::uint32_t firstSeen = 0;

    std::uint32_t lastSeen = 0;

    //--------------------------------------------------------------------------
    // Status
    //--------------------------------------------------------------------------

    bool active = false;

    bool reachable = false;

    //--------------------------------------------------------------------------
    // Validation
    //--------------------------------------------------------------------------

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return
            address.valid() &&
            hopCount > 0;
    }

    //--------------------------------------------------------------------------
    // Utilities
    //--------------------------------------------------------------------------

    void clear() noexcept
    {
        *this = {};
    }

    [[nodiscard]]
    constexpr bool expired(std::uint32_t currentTime,
                           std::uint32_t timeout) const noexcept
    {
        return (currentTime - lastSeen) > timeout;
    }
};

} // namespace LoRaMesh