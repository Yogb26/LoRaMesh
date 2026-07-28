/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : DriverTypes.h
 *  Description : Common driver type definitions.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>
#include <type_traits>

namespace LoRaMesh
{

//==============================================================================
// Driver Type
//==============================================================================

enum class DriverType : std::uint8_t
{
    None = 0,

    UART,
    BLE,
    ESPNow,
    E22,
    TCP,

    Custom
};

//==============================================================================
// Driver State
//==============================================================================

enum class DriverState : std::uint8_t
{
    Uninitialized = 0,

    Initialized,

    Started,

    Stopped,

    Error
};

//==============================================================================
// Driver Mode
//==============================================================================

enum class DriverMode : std::uint8_t
{
    Disabled = 0,

    RX,

    TX,

    Duplex
};

//==============================================================================
// Driver Capability
//==============================================================================

enum class DriverCapability : std::uint32_t
{
    None             = 0,

    Receive          = (1UL << 0),

    Transmit         = (1UL << 1),

    FullDuplex       = (1UL << 2),

    Broadcast        = (1UL << 3),

    Multicast        = (1UL << 4),

    Encryption       = (1UL << 5),

    Acknowledgement  = (1UL << 6),

    RSSI             = (1UL << 7),

    ChannelSelection = (1UL << 8),

    Sleep            = (1UL << 9)
};

using DriverCapabilities =
    std::underlying_type_t<DriverCapability>;

} // namespace LoRaMesh