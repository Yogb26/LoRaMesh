/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : MeshRoutingTable.h
 *  Description : Mesh routing table.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

#include "../base/FixedVector.h"

#include "MeshAddress.h"
#include "MeshNeighbor.h"
#include "MeshTypes.h"

namespace LoRaMesh
{

//==============================================================================
// Route Entry
//==============================================================================

struct RouteEntry
{
    //--------------------------------------------------------------------------
    // Addresses
    //--------------------------------------------------------------------------

    MeshAddress destination;

    MeshAddress nextHop;

    //--------------------------------------------------------------------------
    // Route Information
    //--------------------------------------------------------------------------

    RouteState state { RouteState::Invalid };

    RouteMetric metricType { RouteMetric::HopCount };

    std::uint16_t metric = 0;

    std::uint8_t hopCount = 0;

    std::uint8_t sequence = 0;

    //--------------------------------------------------------------------------
    // Lifetime
    //--------------------------------------------------------------------------

    std::uint32_t createdTime = 0;

    std::uint32_t updatedTime = 0;

    std::uint32_t expiryTime = 0;

    //--------------------------------------------------------------------------
    // Validation
    //--------------------------------------------------------------------------

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return
            destination.valid() &&
            nextHop.valid() &&
            state != RouteState::Invalid;
    }

    [[nodiscard]]
    constexpr bool expired(std::uint32_t now) const noexcept
    {
        return now >= expiryTime;
    }

    void clear() noexcept
    {
        *this = {};
    }
};

//==============================================================================
// Mesh Routing Table
//==============================================================================

template<std::size_t MaxRoutes>
class MeshRoutingTable
{
public:

    using Container = FixedVector<RouteEntry, MaxRoutes>;

    //--------------------------------------------------------------------------
    // Capacity
    //--------------------------------------------------------------------------

    [[nodiscard]]
    constexpr std::size_t size() const noexcept
    {
        return m_routes.size();
    }

    [[nodiscard]]
    constexpr std::size_t capacity() const noexcept
    {
        return m_routes.capacity();
    }

    [[nodiscard]]
    constexpr bool empty() const noexcept
    {
        return m_routes.empty();
    }

    [[nodiscard]]
    constexpr bool full() const noexcept
    {
        return m_routes.full();
    }

    //--------------------------------------------------------------------------
    // Lookup
    //--------------------------------------------------------------------------

    [[nodiscard]]
    RouteEntry* find(const MeshAddress& destination) noexcept
    {
        for (auto& route : m_routes)
        {
            if (route.destination == destination)
            {
                return &route;
            }
        }

        return nullptr;
    }

    [[nodiscard]]
    const RouteEntry* find(const MeshAddress& destination) const noexcept
    {
        for (const auto& route : m_routes)
        {
            if (route.destination == destination)
            {
                return &route;
            }
        }

        return nullptr;
    }

    //--------------------------------------------------------------------------
    // Modification
    //--------------------------------------------------------------------------

    bool add(const RouteEntry& route)
    {
        return m_routes.push_back(route);
    }

    bool remove(const MeshAddress& destination)
    {
        for (std::size_t i = 0; i < m_routes.size(); ++i)
        {
            if (m_routes[i].destination == destination)
            {
                m_routes.erase(i);
                return true;
            }
        }

        return false;
    }

    void clear() noexcept
    {
        m_routes.clear();
    }

    //--------------------------------------------------------------------------
    // Iterators
    //--------------------------------------------------------------------------

    auto begin() noexcept { return m_routes.begin(); }
    auto end() noexcept { return m_routes.end(); }

    auto begin() const noexcept { return m_routes.begin(); }
    auto end() const noexcept { return m_routes.end(); }

private:

    Container m_routes;
};

} // namespace LoRaMesh