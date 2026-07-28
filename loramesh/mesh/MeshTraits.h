/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : MeshTraits.h
 *  Description : Compile-time mesh network traits.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{

    /**
     * @brief Generic mesh traits.
     *
     * Mesh implementations should specialize this template to describe
     * their compile-time capabilities.
     *
     * Example:
     *
     * template<>
     * struct MeshTraits<MyMesh>
     * {
     *     static constexpr bool SupportsFragmentation = true;
     * };
     */
    template <typename Mesh>
    struct MeshTraits
    {
        //==========================================================================
        // Capabilities
        //==========================================================================

        /// Supports packet forwarding.
        static constexpr bool SupportsForwarding = true;

        /// Supports routing tables.
        static constexpr bool SupportsRouting = true;

        /// Supports neighbor discovery.
        static constexpr bool SupportsDiscovery = true;

        /// Supports packet fragmentation.
        static constexpr bool SupportsFragmentation = true;

        /// Supports packet reassembly.
        static constexpr bool SupportsReassembly = true;

        /// Supports acknowledgements.
        static constexpr bool SupportsAcknowledgements = true;

        /// Supports multicast.
        static constexpr bool SupportsMulticast = false;

        /// Supports broadcast.
        static constexpr bool SupportsBroadcast = true;

        /// Supports packet encryption.
        static constexpr bool SupportsEncryption = true;

        /// Supports duplicate packet detection.
        static constexpr bool SupportsDuplicateDetection = true;

        //==========================================================================
        // Limits
        //==========================================================================

        /// Maximum hop count.
        static constexpr std::uint8_t MaximumHopCount = 15;

        /// Default packet TTL.
        static constexpr std::uint8_t DefaultTTL = 10;

        /// Maximum neighbors.
        static constexpr std::size_t MaximumNeighbors = 32;

        /// Maximum routes.
        static constexpr std::size_t MaximumRoutes = 64;

        /// Maximum packet fragments.
        static constexpr std::uint8_t MaximumFragments = 16;

        //==========================================================================
        // Policies
        //==========================================================================

        /// Enable automatic route discovery.
        static constexpr bool AutomaticRouteDiscovery = true;

        /// Enable automatic route repair.
        static constexpr bool AutomaticRouteRepair = true;

        /// Enable neighbor aging.
        static constexpr bool NeighborAging = true;

        /// Enable route aging.
        static constexpr bool RouteAging = true;
    };

} // namespace LoRaMesh