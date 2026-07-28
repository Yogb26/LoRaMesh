/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : MeshConstants.h
 *  Description : Mesh networking constants.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{
    namespace MeshConstants
    {

        //==============================================================================
        // Version
        //==============================================================================

        inline constexpr std::uint16_t VersionMajor = 1;
        inline constexpr std::uint16_t VersionMinor = 0;
        inline constexpr std::uint16_t VersionPatch = 0;

        //==============================================================================
        // Addressing
        //==============================================================================

        /// Invalid mesh node address.
        inline constexpr std::uint16_t InvalidAddress = 0x0000;

        /// Broadcast address.
        inline constexpr std::uint16_t BroadcastAddress = 0xFFFF;

        /// Maximum valid node address.
        inline constexpr std::uint16_t MaximumAddress = 0xFFFE;

        /// Invalid network identifier.
        inline constexpr std::uint16_t InvalidNetworkId = 0x0000;

        /// Default network identifier.
        inline constexpr std::uint16_t DefaultNetworkId = 0x0001;

        //==============================================================================
        // Routing
        //==============================================================================

        /// Maximum hop count.
        inline constexpr std::uint8_t MaximumHopCount = 15;

        /// Default packet time-to-live.
        inline constexpr std::uint8_t DefaultTTL = 10;

        /// Maximum routing table entries.
        inline constexpr std::size_t MaximumRoutes = 64;

        /// Maximum neighbor entries.
        inline constexpr std::size_t MaximumNeighbors = 32;

        /// Maximum route discovery requests.
        inline constexpr std::size_t MaximumDiscoveries = 8;

        //==============================================================================
        // Fragmentation
        //==============================================================================

        /// Maximum fragments per packet.
        inline constexpr std::uint8_t MaximumFragments = 16;

        /// Fragment reassembly timeout (ms).
        inline constexpr std::uint32_t FragmentTimeoutMs = 5000;

        //==============================================================================
        // Discovery
        //==============================================================================

        /// Neighbor discovery interval (ms).
        inline constexpr std::uint32_t DiscoveryIntervalMs = 30000;

        /// Neighbor timeout (ms).
        inline constexpr std::uint32_t NeighborTimeoutMs = 90000;

        //==============================================================================
        // Routing Timeouts
        //==============================================================================

        /// Route lifetime (ms).
        inline constexpr std::uint32_t RouteLifetimeMs = 300000;

        /// Route discovery timeout (ms).
        inline constexpr std::uint32_t RouteDiscoveryTimeoutMs = 3000;

        //==============================================================================
        // Reliability
        //==============================================================================

        /// Default acknowledgement timeout.
        inline constexpr std::uint32_t AckTimeoutMs = 500;

        /// Default retransmission count.
        inline constexpr std::uint8_t DefaultRetries = 3;

        //==============================================================================
        // Queue Sizes
        //==============================================================================

        /// Pending packet queue.
        inline constexpr std::size_t PendingPacketQueueSize = 16;

        /// Forwarding queue.
        inline constexpr std::size_t ForwardingQueueSize = 16;

        /// Discovery queue.
        inline constexpr std::size_t DiscoveryQueueSize = 8;

        /// Reassembly queue.
        inline constexpr std::size_t ReassemblyQueueSize = 8;

        //==============================================================================
        // Statistics
        //==============================================================================

        /// Statistics moving average window.
        inline constexpr std::size_t StatisticsWindow = 16;

    } // namespace MeshConstants
} // namespace LoRaMesh