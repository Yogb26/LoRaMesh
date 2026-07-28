./******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : UARTStatistics.h
 *  Description : UART driver statistics.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

namespace LoRaMesh
{

//==============================================================================
// UART Statistics
//==============================================================================

struct UARTStatistics
{
    //--------------------------------------------------------------------------
    // Receive
    //--------------------------------------------------------------------------

    std::uint64_t rxBytes = 0;

    std::uint64_t rxFrames = 0;

    //--------------------------------------------------------------------------
    // Transmit
    //--------------------------------------------------------------------------

    std::uint64_t txBytes = 0;

    std::uint64_t txFrames = 0;

    //--------------------------------------------------------------------------
    // Errors
    //--------------------------------------------------------------------------

    std::uint64_t parityErrors = 0;

    std::uint64_t frameErrors = 0;

    std::uint64_t overflowErrors = 0;

    std::uint64_t underflowErrors = 0;

    std::uint64_t timeoutErrors = 0;

    std::uint64_t fifoOverflowErrors = 0;

    std::uint64_t breakDetections = 0;

    //--------------------------------------------------------------------------
    // Driver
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
    constexpr std::uint64_t totalFrames() const noexcept
    {
        return rxFrames + txFrames;
    }

    [[nodiscard]]
    constexpr std::uint64_t totalBytes() const noexcept
    {
        return rxBytes + txBytes;
    }

    [[nodiscard]]
    constexpr std::uint64_t totalErrors() const noexcept
    {
        return
            parityErrors +
            frameErrors +
            overflowErrors +
            underflowErrors +
            timeoutErrors +
            fifoOverflowErrors;
    }
};

} // namespace LoRaMesh