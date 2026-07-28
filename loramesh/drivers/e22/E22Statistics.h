/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : E22Statistics.h
 *  Description : E22 radio statistics.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

namespace LoRaMesh
{

struct E22Statistics
{
    //--------------------------------------------------------------------------
    // Packet Statistics
    //--------------------------------------------------------------------------

    std::uint64_t txPackets = 0;
    std::uint64_t rxPackets = 0;

    std::uint64_t txBytes = 0;
    std::uint64_t rxBytes = 0;

    //--------------------------------------------------------------------------
    // Radio Statistics
    //--------------------------------------------------------------------------

    std::uint64_t retries = 0;

    std::uint64_t crcErrors = 0;

    std::uint64_t timeouts = 0;

    std::uint64_t uartErrors = 0;

    std::uint64_t radioErrors = 0;

    //--------------------------------------------------------------------------
    // Configuration
    //--------------------------------------------------------------------------

    std::uint64_t configurationReads = 0;

    std::uint64_t configurationWrites = 0;

    std::uint64_t modeChanges = 0;

    //--------------------------------------------------------------------------
    // RSSI
    //--------------------------------------------------------------------------

    std::int16_t lastRSSI = 0;

    std::int16_t minimumRSSI = 0;

    std::int16_t maximumRSSI = 0;

    //--------------------------------------------------------------------------
    // Lifecycle
    //--------------------------------------------------------------------------

    std::uint64_t startCount = 0;

    std::uint64_t stopCount = 0;

    std::uint64_t resetCount = 0;

    //--------------------------------------------------------------------------
    // Utilities
    //--------------------------------------------------------------------------

    constexpr void reset() noexcept
    {
        *this = {};
    }

    [[nodiscard]]
    constexpr std::uint64_t totalPackets() const noexcept
    {
        return txPackets + rxPackets;
    }

    [[nodiscard]]
    constexpr std::uint64_t totalBytes() const noexcept
    {
        return txBytes + rxBytes;
    }

    [[nodiscard]]
    constexpr std::uint64_t totalErrors() const noexcept
    {
        return
            crcErrors +
            timeouts +
            uartErrors +
            radioErrors;
    }
};

} // namespace LoRaMesh