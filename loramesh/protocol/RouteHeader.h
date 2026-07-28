/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : RouteHeader.h
 *  Description : Routing information header.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{

/**
 * @brief Routing information header.
 *
 * Present only in routing-related packets.
 *
 * Serialized Size : 8 Bytes
 *
 * Byte Layout
 * -------------------------------------------------------------------------
 * Byte 0-1 : Origin Address
 * Byte 2-3 : Target Address
 * Byte 4   : Hop Count
 * Byte 5   : Max Hops
 * Byte 6-7 : Route Metric
 */
struct RouteHeader
{
    /**
     * @brief Node that originated the route request.
     */
    uint16_t origin = 0;

    /**
     * @brief Destination node.
     */
    uint16_t target = 0;

    /**
     * @brief Current hop count.
     */
    uint8_t hopCount = 0;

    /**
     * @brief Maximum allowed hops.
     */
    uint8_t maxHops = 15;

    /**
     * @brief Route quality metric.
     *
     * Lower values indicate better routes.
     */
    uint16_t metric = 0;

    //----------------------------------------------------------------------
    // Helpers
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr bool isExpired() const noexcept
    {
        return hopCount >= maxHops;
    }

    [[nodiscard]]
    constexpr bool canForward() const noexcept
    {
        return hopCount < maxHops;
    }

    constexpr void incrementHop() noexcept
    {
        if (hopCount < maxHops)
        {
            ++hopCount;
        }
    }

    //----------------------------------------------------------------------
    // Reset
    //----------------------------------------------------------------------

    constexpr void reset() noexcept
    {
        *this = {};
    }

    //----------------------------------------------------------------------
    // Validation
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr bool isValid() const noexcept
    {
        return
            maxHops > 0 &&
            hopCount <= maxHops;
    }

    //----------------------------------------------------------------------
    // Constants
    //----------------------------------------------------------------------

    static constexpr std::size_t SerializedSize = 8;
};

} // namespace LoRaMesh