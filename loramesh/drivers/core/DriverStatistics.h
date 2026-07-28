/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : DriverStatistics.h
 *  Description : Common driver statistics.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

namespace LoRaMesh
{

//==============================================================================
// Driver Statistics
//==============================================================================

struct DriverStatistics
{
    //----------------------------------------------------------------------
    // Data Counters
    //----------------------------------------------------------------------

    std::uint64_t bytesTransmitted = 0;

    std::uint64_t bytesReceived = 0;

    std::uint32_t packetsTransmitted = 0;

    std::uint32_t packetsReceived = 0;

    //----------------------------------------------------------------------
    // Error Counters
    //----------------------------------------------------------------------

    std::uint32_t transmitErrors = 0;

    std::uint32_t receiveErrors = 0;

    std::uint32_t crcErrors = 0;

    std::uint32_t timeoutErrors = 0;

    std::uint32_t bufferOverruns = 0;

    //----------------------------------------------------------------------
    // Driver Events
    //----------------------------------------------------------------------

    std::uint32_t reconnectCount = 0;

    std::uint32_t resetCount = 0;

    std::uint32_t startCount = 0;

    std::uint32_t stopCount = 0;

    //----------------------------------------------------------------------
    // Runtime
    //----------------------------------------------------------------------

    std::uint32_t uptime = 0;

    std::uint32_t lastActivity = 0;

    //----------------------------------------------------------------------
    // Utilities
    //----------------------------------------------------------------------

    constexpr void clear() noexcept
    {
        *this = {};
    }

    [[nodiscard]]
    constexpr std::uint32_t totalErrors() const noexcept
    {
        return transmitErrors +
               receiveErrors +
               crcErrors +
               timeoutErrors +
               bufferOverruns;
    }

    [[nodiscard]]
    constexpr bool healthy() const noexcept
    {
        return totalErrors() == 0;
    }
};

} // namespace LoRaMesh