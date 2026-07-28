/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : DriverConfig.h
 *  Description : Common driver configuration.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

#include "DriverTypes.h"

namespace LoRaMesh
{

//==============================================================================
// Driver Configuration
//==============================================================================

struct DriverConfig
{
    //----------------------------------------------------------------------
    // Common Configuration
    //----------------------------------------------------------------------

    bool enabled = true;

    bool autoStart = true;

    bool autoReconnect = false;

    DriverMode mode = DriverMode::Duplex;

    std::uint32_t timeout = 1000;

    std::uint32_t retryCount = 3;

    //----------------------------------------------------------------------
    // Validation
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return timeout > 0 &&
               retryCount <= 10;
    }

    //----------------------------------------------------------------------
    // Reset
    //----------------------------------------------------------------------

    constexpr void reset() noexcept
    {
        enabled         = true;
        autoStart       = true;
        autoReconnect   = false;
        mode            = DriverMode::Duplex;
        timeout         = 1000;
        retryCount      = 3;
    }
};

} // namespace LoRaMesh