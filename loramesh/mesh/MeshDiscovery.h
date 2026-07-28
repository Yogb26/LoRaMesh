/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : MeshDiscovery.h
 *  Description : Mesh neighbor discovery service.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "../base/FixedVector.h"
#include "../error/Result.h"

#include "MeshConfig.h"
#include "MeshEvents.h"
#include "MeshNeighbor.h"
#include "MeshPacket.h"

namespace LoRaMesh
{

template<std::size_t MaxNeighbors>
class MeshDiscovery
{
public:

    using NeighborContainer = FixedVector<MeshNeighbor, MaxNeighbors>;

    explicit MeshDiscovery(const MeshConfig& config) noexcept
        : m_config(config)
    {
    }

    //--------------------------------------------------------------------------
    // Lifecycle
    //--------------------------------------------------------------------------

    Result<void> initialize() noexcept;

    void reset() noexcept;

    void update(std::uint32_t currentTime) noexcept;

    //--------------------------------------------------------------------------
    // Discovery
    //--------------------------------------------------------------------------

    Result<void> processPacket(const MeshPacket& packet,
                               std::int16_t rssi = 0,
                               std::uint8_t lqi = 0) noexcept;

    Result<void> discover(const MeshAddress& address) noexcept;

    //--------------------------------------------------------------------------
    // Neighbor Access
    //--------------------------------------------------------------------------

    [[nodiscard]]
    MeshNeighbor* find(const MeshAddress& address) noexcept;

    [[nodiscard]]
    const MeshNeighbor* find(const MeshAddress& address) const noexcept;

    [[nodiscard]]
    NeighborContainer& neighbors() noexcept
    {
        return m_neighbors;
    }

    [[nodiscard]]
    const NeighborContainer& neighbors() const noexcept
    {
        return m_neighbors;
    }

    [[nodiscard]]
    constexpr std::size_t size() const noexcept
    {
        return m_neighbors.size();
    }

    [[nodiscard]]
    constexpr bool empty() const noexcept
    {
        return m_neighbors.empty();
    }

private:

    Result<void> addNeighbor(const MeshAddress& address,
                             NodeType type,
                             std::int16_t rssi,
                             std::uint8_t lqi,
                             std::uint32_t currentTime) noexcept;

    void refreshNeighbor(MeshNeighbor& neighbor,
                         std::int16_t rssi,
                         std::uint8_t lqi,
                         std::uint32_t currentTime) noexcept;

    void removeExpired(std::uint32_t currentTime) noexcept;

private:

    const MeshConfig& m_config;

    NeighborContainer m_neighbors;
};

} // namespace LoRaMesh