
/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : EventTypes.h
 * Description : Generic event type definitions.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

namespace LoRaMesh
{

    //==============================================================================
    // Event Domain
    //==============================================================================

    enum class EventDomain : std::uint8_t
    {
        System = 0,

        Transport,

        Network,

        Mesh,

        Logger,

        Storage,

        Security,

        OTA,

        CLI,

        Application
    };

    //==============================================================================
    // Event Severity
    //==============================================================================

    enum class EventSeverity : std::uint8_t
    {
        Trace,

        Debug,

        Info,

        Warning,

        Error,

        Critical
    };

    //==============================================================================
    // Event Priority
    //==============================================================================

    enum class EventPriority : std::uint8_t
    {
        Low,

        Normal,

        High,

        Critical
    };

    //==============================================================================
    // Event Flags
    //==============================================================================

    enum class EventFlags : std::uint16_t
    {
        None = 0,

        Sticky = 1 << 0,

        Persistent = 1 << 1,

        Broadcast = 1 << 2,

        Internal = 1 << 3
    };

} // namespace LoRaMesh