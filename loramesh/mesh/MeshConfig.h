/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : MeshConfig.h
 *  Description : Mesh network configuration.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "MeshAddress.h"

namespace LoRaMesh
{

//==============================================================================
// Mesh Configuration
//==============================================================================

struct MeshConfig
{
    //--------------------------------------------------------------------------
    // Network
    //--------------------------------------------------------------------------

    std::uint16_t networkId = 1;

    MeshAddress localAddress {1};

    MeshAddress coordinatorAddress {1};

    //--------------------------------------------------------------------------
    // Routing
    //--------------------------------------------------------------------------

    std::uint8_t defaultTTL = 8;

    std::uint8_t maximumHopCount = 16;

    std::uint8_t maximumRetries = 3;

    //--------------------------------------------------------------------------
    // Timers (milliseconds)
    //--------------------------------------------------------------------------

    std::uint32_t discoveryInterval = 30000;

    std::uint32_t heartbeatInterval = 10000;

    std::uint32_t routeTimeout = 120000;

    std::uint32_t neighborTimeout = 60000;

    std::uint32_t acknowledgementTimeout = 2000;

    //--------------------------------------------------------------------------
    // Table Sizes
    //--------------------------------------------------------------------------

    std::size_t maximumNeighbors = 32;

    std::size_t maximumRoutes = 64;

    std::size_t maximumPendingPackets = 16;

    //--------------------------------------------------------------------------
    // Feature Control
    //--------------------------------------------------------------------------

    bool enableDiscovery = true;

    bool enableRouting = true;

    bool enableHeartbeat = true;

    bool enableAcknowledgements = true;

    bool enableDuplicateFiltering = true;

    bool enableBroadcastRelay = true;

    //--------------------------------------------------------------------------
    // Validation
    //--------------------------------------------------------------------------

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return
            networkId != 0 &&
            localAddress.valid() &&
            coordinatorAddress.valid() &&

            defaultTTL > 0 &&
            maximumHopCount >= defaultTTL &&
            maximumRetries <= 10 &&

            maximumNeighbors > 0 &&
            maximumRoutes > 0 &&
            maximumPendingPackets > 0 &&

            discoveryInterval > 0 &&
            heartbeatInterval > 0 &&
            acknowledgementTimeout > 0;
    }

    //--------------------------------------------------------------------------
    // Default Configuration
    //--------------------------------------------------------------------------

    [[nodiscard]]
    static constexpr MeshConfig Default() noexcept
    {
        return {};
    }
};

} // namespace LoRaMesh