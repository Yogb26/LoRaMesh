/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : MeshManager.h
 *  Description : Mesh network manager.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

#include "../error/Result.h"
#include "../transport/core/ITransport.h"

#include "MeshConfig.h"
#include "MeshDiscovery.h"
#include "MeshEvents.h"
#include "MeshPacket.h"
#include "MeshProtocol.h"
#include "MeshRouter.h"
#include "MeshRoutingTable.h"
#include "MeshStatistics.h"

namespace LoRaMesh
{

template<
    std::size_t MaxRoutes,
    std::size_t MaxNeighbors>
class MeshManager
{
public:

    using RoutingTable = MeshRoutingTable<MaxRoutes>;
    using Discovery    = MeshDiscovery<MaxNeighbors>;
    using Router       = MeshRouter<MaxRoutes, MaxNeighbors>;

    MeshManager(ITransport& transport,
                const MeshConfig& config) noexcept
        :
        m_transport(transport),
        m_config(config),
        m_discovery(config),
        m_router(m_routes,
                 m_discovery,
                 config)
    {
    }

    MeshManager(const MeshManager&) = delete;
    MeshManager& operator=(const MeshManager&) = delete;

    //----------------------------------------------------------------------
    // Lifecycle
    //----------------------------------------------------------------------

    Result<void> initialize() noexcept;

    Result<void> start() noexcept;

    Result<void> stop() noexcept;

    Result<void> reset() noexcept;

    //----------------------------------------------------------------------
    // Runtime
    //----------------------------------------------------------------------

    void poll() noexcept;

    void update(std::uint32_t currentTime) noexcept;

    //----------------------------------------------------------------------
    // Packet API
    //----------------------------------------------------------------------

    Result<void> send(const MeshPacket& packet) noexcept;

    Result<MeshPacket> receive() noexcept;

    //----------------------------------------------------------------------
    // Information
    //----------------------------------------------------------------------

    [[nodiscard]]
    const MeshStatistics& statistics() const noexcept
    {
        return m_statistics;
    }

    [[nodiscard]]
    const MeshConfig& config() const noexcept
    {
        return m_config;
    }

    [[nodiscard]]
    RoutingTable& routingTable() noexcept
    {
        return m_routes;
    }

    [[nodiscard]]
    Discovery& discovery() noexcept
    {
        return m_discovery;
    }

    [[nodiscard]]
    Router& router() noexcept
    {
        return m_router;
    }

private:

    Result<void> processIncomingPacket() noexcept;

    Result<void> processOutgoingPacket(
        const MeshPacket& packet) noexcept;

private:

    ITransport& m_transport;

    MeshConfig m_config;

    MeshStatistics m_statistics;

    RoutingTable m_routes;

    Discovery m_discovery;

    Router m_router;
};

} // namespace LoRaMesh