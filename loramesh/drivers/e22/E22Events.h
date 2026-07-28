/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : E22Events.h
 *  Description : E22 radio event definitions.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{

//==============================================================================
// E22 Event Type
//==============================================================================

enum class E22EventType : std::uint8_t
{
    None = 0,

    // Lifecycle
    Initialized,
    Started,
    Stopped,
    Reset,

    // Configuration
    ConfigurationRead,
    ConfigurationWritten,
    ConfigurationChanged,

    // Radio Mode
    ModeChanged,

    // Communication
    PacketReceived,
    PacketTransmitted,

    // Radio Status
    RSSIUpdated,
    ChannelChanged,
    AUXReady,

    // Errors
    Timeout,
    UARTError,
    ConfigurationError,
    RadioError
};

//==============================================================================
// E22 Event
//==============================================================================

struct E22Event
{
    E22EventType type = E22EventType::None;

    std::uint32_t timestamp = 0;

    std::size_t dataLength = 0;

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return type != E22EventType::None;
    }
};

} // namespace LoRaMesh