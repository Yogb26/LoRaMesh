./******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : UARTConfig.h
 *  Description : UART driver configuration.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "UARTTypes.h"

namespace LoRaMesh
{

//==============================================================================
// UART Configuration
//==============================================================================

struct UARTConfig
{
    //--------------------------------------------------------------------------
    // Hardware
    //--------------------------------------------------------------------------

    UARTPort port = UARTPort::UART1;

    std::uint32_t baudRate = 115200;

    std::int8_t txPin = -1;

    std::int8_t rxPin = -1;

    std::int8_t rtsPin = -1;

    std::int8_t ctsPin = -1;

    //--------------------------------------------------------------------------
    // Format
    //--------------------------------------------------------------------------

    UARTDataBits dataBits = UARTDataBits::Bits8;

    UARTStopBits stopBits = UARTStopBits::One;

    UARTParity parity = UARTParity::None;

    UARTFlowControl flowControl = UARTFlowControl::None;

    //--------------------------------------------------------------------------
    // Buffers
    //--------------------------------------------------------------------------

    std::size_t rxBufferSize = 2048;

    std::size_t txBufferSize = 2048;

    std::size_t queueLength = 20;

    //--------------------------------------------------------------------------
    // Runtime
    //--------------------------------------------------------------------------

    std::uint32_t readTimeoutMs = 100;

    std::uint32_t writeTimeoutMs = 100;

    bool installDriver = true;

    bool useEventQueue = true;

    bool enablePatternDetect = false;

    //--------------------------------------------------------------------------
    // Validation
    //--------------------------------------------------------------------------

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return
            baudRate > 0 &&
            txPin >= -1 &&
            rxPin >= -1 &&
            rxBufferSize > 0 &&
            txBufferSize > 0 &&
            queueLength > 0;
    }

    //--------------------------------------------------------------------------
    // Defaults
    //--------------------------------------------------------------------------

    [[nodiscard]]
    static constexpr UARTConfig Default() noexcept
    {
        return {};
    }
};

} // namespace LoRaMesh