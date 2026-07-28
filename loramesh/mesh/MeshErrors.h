/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : MeshErrors.h
 *  Description : Mesh-specific error definitions.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

namespace LoRaMesh
{

    /**
     * @brief Mesh-specific error codes.
     */
    enum class MeshError : std::uint16_t
    {
        None = 0,

        //==========================================================================
        // Address Errors
        //==========================================================================

        InvalidAddress,
        InvalidSourceAddress,
        InvalidDestinationAddress,
        BroadcastNotAllowed,

        //==========================================================================
        // Network Errors
        //==========================================================================

        InvalidNetworkId,
        NetworkMismatch,
        NetworkUnavailable,
        NodeAlreadyExists,
        NodeNotFound,

        //==========================================================================
        // Neighbor Errors
        //==========================================================================

        NeighborAlreadyExists,
        NeighborNotFound,
        NeighborTableFull,
        NeighborTimeout,

        //==========================================================================
        // Routing Errors
        //==========================================================================

        RouteAlreadyExists,
        RouteNotFound,
        RoutingTableFull,
        RouteExpired,
        NoRouteAvailable,
        HopLimitExceeded,
        TTLExpired,

        //==========================================================================
        // Discovery Errors
        //==========================================================================

        DiscoveryFailed,
        DiscoveryTimeout,
        DiscoveryInProgress,

        //==========================================================================
        // Packet Errors
        //==========================================================================

        DuplicatePacket,
        PacketLoopDetected,
        PacketDiscarded,

        //==========================================================================
        // Fragmentation Errors
        //==========================================================================

        FragmentMissing,
        FragmentTimeout,
        FragmentOverflow,
        ReassemblyFailed,

        //==========================================================================
        // Reliability Errors
        //==========================================================================

        AckTimeout,
        RetryLimitExceeded,

        //==========================================================================
        // Forwarding Errors
        //==========================================================================

        ForwardFailed,
        ForwardQueueFull,

        //==========================================================================
        // Configuration Errors
        //==========================================================================

        InvalidConfiguration,
        InvalidState,

        //==========================================================================
        // Internal Errors
        //==========================================================================

        InternalError
    };

} // namespace LoRaMesh