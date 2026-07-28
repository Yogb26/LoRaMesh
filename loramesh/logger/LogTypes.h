/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : LogTypes.h
 * Description : Generic logging definitions.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

namespace LoRaMesh
{

//==============================================================================
// Log Level
//==============================================================================

enum class LogLevel : std::uint8_t
{
    Trace = 0,

    Debug,

    Info,

    Warning,

    Error,

    Critical,

    Fatal
};

//==============================================================================
// Log Domain
//==============================================================================

enum class LogDomain : std::uint8_t
{
    System = 0,

    Transport,

    Network,

    Mesh,

    Event,

    Storage,

    Security,

    OTA,

    CLI,

    Application
};

//==============================================================================
// Output
//==============================================================================

enum class LogOutput : std::uint8_t
{
    UART,

    RTT,

    BLE,

    File,

    Memory,

    Custom
};

//==============================================================================
// Log Flags
//==============================================================================

enum class LogFlags : std::uint16_t
{
    None = 0,

    Timestamp = 1 << 0,

    Thread = 1 << 1,

    Color = 1 << 2,

    Flush = 1 << 3,

    Persistent = 1 << 4
};

} // namespace LoRaMesh