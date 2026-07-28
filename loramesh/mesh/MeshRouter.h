/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : MeshRouter.h
 *  Description : Mesh routing engine.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

#include "../error/Result.h"

#include "MeshConfig.h"
#include "MeshDiscovery.h"
#include "MeshPacket.h"
#include "MeshRoutingTable.h"

namespace LoRaMesh
{

template<std::size_t MaxRoutes,
         std::size_t MaxNeighbors>
class MeshRouter
{
public:

    using RoutingTable = MeshRoutingTable<MaxRoutes>;
    using Discovery    = MeshDiscovery<MaxNeighbors>;

    MeshRouter(RoutingTable& routes,
               Discovery& discovery,
               const MeshConfig& config) noexcept
        :
        m_routes(routes),
        m_discovery(discovery),
        m_config(config)
    {
    }

    //----------------------------------------------------------------------
    // Lifecycle
    //----------------------------------------------------------------------

    Result<void> initialize() noexcept;

    void reset() noexcept;

    void update(std::uint32_t currentTime) noexcept;

    //----------------------------------------------------------------------
    // Routing
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<RouteEntry*> findRoute(
        const MeshAddress& destination) noexcept;

    [[nodiscard]]
    Result<RouteEntry*> createRoute(
        const MeshAddress& destination) noexcept;

    [[nodiscard]]
    Result<void> removeRoute(
        const MeshAddress& destination) noexcept;

    [[nodiscard]]
    Result<void> updateRoute(
        const RouteEntry& route) noexcept;

    //----------------------------------------------------------------------
    // Packet Processing
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<void> routePacket(
        MeshPacket& packet) noexcept;

    [[nodiscard]]
    Result<void> forwardPacket(
        MeshPacket& packet) noexcept;

    //----------------------------------------------------------------------
    // Route Maintenance
    //----------------------------------------------------------------------

    void expireRoutes(
        std::uint32_t currentTime) noexcept;

    void refreshRoutes(
        std::uint32_t currentTime) noexcept;

    //----------------------------------------------------------------------
    // Accessors
    //----------------------------------------------------------------------

    [[nodiscard]]
    RoutingTable& routes() noexcept
    {
        return m_routes;
    }

    [[nodiscard]]
    const RoutingTable& routes() const noexcept
    {
        return m_routes;
    }

private:

    [[nodiscard]]
    Result<RouteEntry*> selectBestRoute(
        const MeshAddress& destination) noexcept;

private:

    RoutingTable& m_routes;

    Discovery& m_discovery;

    const MeshConfig& m_config;
};

} // namespace LoRaMesh