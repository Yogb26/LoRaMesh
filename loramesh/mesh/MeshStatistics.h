/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : MeshStatistics.h
 *  Description : Mesh network statistics.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{

//==============================================================================
// Mesh Statistics
//==============================================================================

struct MeshStatistics
{
    //--------------------------------------------------------------------------
    // Packet Statistics
    //--------------------------------------------------------------------------

    std::uint32_t packetsTransmitted = 0;

    std::uint32_t packetsReceived = 0;

    std::uint32_t packetsForwarded = 0;

    std::uint32_t packetsDropped = 0;

    std::uint32_t packetsBroadcast = 0;

    std::uint32_t packetsDuplicated = 0;

    //--------------------------------------------------------------------------
    // Byte Statistics
    //--------------------------------------------------------------------------

    std::uint64_t bytesTransmitted = 0;

    std::uint64_t bytesReceived = 0;

    //--------------------------------------------------------------------------
    // Routing Statistics
    //--------------------------------------------------------------------------

    std::uint32_t routesCreated = 0;

    std::uint32_t routesUpdated = 0;

    std::uint32_t routesExpired = 0;

    std::uint32_t routeDiscoveries = 0;

    //--------------------------------------------------------------------------
    // Neighbor Statistics
    //--------------------------------------------------------------------------

    std::uint32_t neighborsDiscovered = 0;

    std::uint32_t neighborsLost = 0;

    //--------------------------------------------------------------------------
    // Reliability Statistics
    //--------------------------------------------------------------------------

    std::uint32_t acknowledgementsSent = 0;

    std::uint32_t acknowledgementsReceived = 0;

    std::uint32_t acknowledgementTimeouts = 0;

    std::uint32_t retransmissions = 0;

    //--------------------------------------------------------------------------
    // Error Statistics
    //--------------------------------------------------------------------------

    std::uint32_t crcErrors = 0;

    std::uint32_t duplicatePackets = 0;

    std::uint32_t ttlExpired = 0;

    std::uint32_t routingFailures = 0;

    std::uint32_t invalidPackets = 0;

    //--------------------------------------------------------------------------
    // Utilities
    //--------------------------------------------------------------------------

    void reset() noexcept
    {
        *this = {};
    }

    [[nodiscard]]
    constexpr std::uint64_t totalPackets() const noexcept
    {
        return
            packetsTransmitted +
            packetsReceived +
            packetsForwarded;
    }

    [[nodiscard]]
    constexpr std::uint64_t totalBytes() const noexcept
    {
        return
            bytesTransmitted +
            bytesReceived;
    }

    [[nodiscard]]
    constexpr std::uint32_t totalErrors() const noexcept
    {
        return
            crcErrors +
            duplicatePackets +
            ttlExpired +
            routingFailures +
            invalidPackets;
    }
};

} // namespace LoRaMesh