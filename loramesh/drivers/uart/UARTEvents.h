./******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : UARTEvents.h
 *  Description : UART driver event definitions.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{

//==============================================================================
// UART Event Type
//==============================================================================

enum class UARTEventType : std::uint8_t
{
    None = 0,

    Initialized,
    Started,
    Stopped,

    DataReceived,
    DataTransmitted,

    RXTimeout,
    TXTimeout,

    BufferOverflow,
    BufferUnderflow,

    FrameError,
    ParityError,
    BreakDetected,

    FIFOOverflow,

    PatternDetected,

    Connected,
    Disconnected,

    Error
};

//==============================================================================
// UART Event
//==============================================================================

struct UARTEvent
{
    UARTEventType type = UARTEventType::None;

    std::size_t length = 0;

    std::uint32_t timestamp = 0;

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return type != UARTEventType::None;
    }
};

} // namespace LoRaMesh