/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : TransportEvents.h
 *  Description : Transport event definitions.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

#include "TransportTypes.h"
#include "TransportStatistics.h"

namespace LoRaMesh
{

    //==============================================================================
    // Event Type
    //==============================================================================

    enum class TransportEventType : std::uint8_t
    {
        Unknown = 0,

        // Lifecycle
        Initialized,
        Started,
        Stopped,
        Connected,
        Disconnected,
        Sleeping,
        WokeUp,

        // Packet Events
        PacketReceived,
        PacketTransmitted,
        PacketDropped,
        PacketCorrupted,

        // Queue Events
        ReceiveQueueFull,
        TransmitQueueFull,

        // Link Events
        SignalChanged,
        LinkQualityChanged,

        // Error Events
        Timeout,
        Retry,
        Error
    };

    //==============================================================================
    // Event Severity
    //==============================================================================

    enum class EventSeverity : std::uint8_t
    {
        Info,
        Warning,
        Error,
        Critical
    };

    //==============================================================================
    // Event Flags
    //==============================================================================

    enum class EventFlags : std::uint8_t
    {
        None = 0,
        Acknowledged = 1 << 0,
        UserGenerated = 1 << 1,
        TransportGenerated = 1 << 2
    };

    //==============================================================================
    // Event Header
    //==============================================================================

    struct EventHeader
    {
        /// Event type.
        TransportEventType type = TransportEventType::Unknown;

        /// Event severity.
        EventSeverity severity = EventSeverity::Info;

        /// Event flags.
        std::uint8_t flags = 0;

        /// Transport source.
        TransportType transport = TransportType::Unknown;

        /// Timestamp (milliseconds).
        std::uint64_t timestamp = 0;

        constexpr void reset() noexcept
        {
            type = TransportEventType::Unknown;
            severity = EventSeverity::Info;
            flags = 0;
            transport = TransportType::Unknown;
            timestamp = 0;
        }
    };

    //==============================================================================
    // Event Payloads
    //==============================================================================

    /// Packet-related event information.
    struct PacketEventData
    {
        /// Remote transport address.
        TransportAddress address;

        /// Payload size in bytes.
        std::size_t payloadSize = 0;

        /// Signal quality (if available).
        SignalQuality signal;

        constexpr void reset() noexcept
        {
            address.clear();
            payloadSize = 0;
            signal.clear();
        }
    };

    /// Error-related event information.
    struct ErrorEventData
    {
        /// SDK error code.
        ErrorCode error = ErrorCode::None;

        /// Native/platform-specific error code.
        std::int32_t nativeError = 0;

        constexpr void reset() noexcept
        {
            error = ErrorCode::None;
            nativeError = 0;
        }
    };

    /// Link quality event information.
    struct LinkEventData
    {
        /// Current signal quality.
        SignalQuality signal;

        /// Current link status.
        LinkStatus status = LinkStatus::Down;

        constexpr void reset() noexcept
        {
            signal.clear();
            status = LinkStatus::Down;
        }
    };

    /// Queue-related event information.
    struct QueueEventData
    {
        /// Current queue depth.
        std::size_t currentSize = 0;

        /// Maximum queue capacity.
        std::size_t maximumSize = 0;

        constexpr void reset() noexcept
        {
            currentSize = 0;
            maximumSize = 0;
        }
    };

    /// Statistics snapshot event.
    struct StatisticsEventData
    {
        /// Transport statistics snapshot.
        TransportStatistics statistics;

        constexpr void reset() noexcept
        {
            statistics.reset();
        }
    };

    //==============================================================================
    // Generic Event Payload
    //==============================================================================

    struct EventPayload
    {
        PacketEventData packet;
        ErrorEventData error;
        LinkEventData link;
        QueueEventData queue;
        StatisticsEventData statistics;

        constexpr void reset() noexcept
        {
            packet.reset();
            error.reset();
            link.reset();
            queue.reset();
            statistics.reset();
        }
    };

    //==============================================================================
    // Transport Event
    //==============================================================================

    struct TransportEvent
    {
        /// Event header.
        EventHeader header;

        /// Event payload.
        EventPayload payload;

        constexpr void reset() noexcept
        {
            header.reset();
            payload.reset();
        }

        [[nodiscard]]
        constexpr bool valid() const noexcept
        {
            return header.type != TransportEventType::Unknown;
        }
    };

    //==============================================================================
    // Factory Helpers
    //==============================================================================

    [[nodiscard]]
    constexpr TransportEvent MakeEvent(
        TransportEventType type,
        TransportType transport,
        EventSeverity severity = EventSeverity::Info) noexcept
    {
        TransportEvent event;

        event.header.type = type;
        event.header.transport = transport;
        event.header.severity = severity;

        return event;
    }

    //==============================================================================
    // Helper Functions
    //==============================================================================

    [[nodiscard]]
    constexpr bool IsErrorEvent(
        TransportEventType type) noexcept
    {
        switch (type)
        {
        case TransportEventType::Timeout:
        case TransportEventType::Error:
        case TransportEventType::PacketCorrupted:
            return true;

        default:
            return false;
        }
    }

    [[nodiscard]]
    constexpr bool IsPacketEvent(
        TransportEventType type) noexcept
    {
        switch (type)
        {
        case TransportEventType::PacketReceived:
        case TransportEventType::PacketTransmitted:
        case TransportEventType::PacketDropped:
        case TransportEventType::PacketCorrupted:
            return true;

        default:
            return false;
        }
    }

    [[nodiscard]]
    constexpr bool IsLifecycleEvent(
        TransportEventType type) noexcept
    {
        switch (type)
        {
        case TransportEventType::Initialized:
        case TransportEventType::Started:
        case TransportEventType::Stopped:
        case TransportEventType::Connected:
        case TransportEventType::Disconnected:
        case TransportEventType::Sleeping:
        case TransportEventType::WokeUp:
            return true;

        default:
            return false;
        }
    }

    [[nodiscard]]
    constexpr bool IsQueueEvent(
        TransportEventType type) noexcept
    {
        switch (type)
        {
        case TransportEventType::ReceiveQueueFull:
        case TransportEventType::TransmitQueueFull:
            return true;

        default:
            return false;
        }
    }

    [[nodiscard]]
    constexpr bool IsLinkEvent(
        TransportEventType type) noexcept
    {
        switch (type)
        {
        case TransportEventType::SignalChanged:
        case TransportEventType::LinkQualityChanged:
            return true;

        default:
            return false;
        }
    }

    //==============================================================================
    // String Helpers
    //==============================================================================

    [[nodiscard]]
    constexpr const char *ToString(
        TransportEventType type) noexcept
    {
        switch (type)
        {
        case TransportEventType::Initialized:
            return "Initialized";
        case TransportEventType::Started:
            return "Started";
        case TransportEventType::Stopped:
            return "Stopped";
        case TransportEventType::Connected:
            return "Connected";
        case TransportEventType::Disconnected:
            return "Disconnected";
        case TransportEventType::Sleeping:
            return "Sleeping";
        case TransportEventType::WokeUp:
            return "WokeUp";

        case TransportEventType::PacketReceived:
            return "PacketReceived";
        case TransportEventType::PacketTransmitted:
            return "PacketTransmitted";
        case TransportEventType::PacketDropped:
            return "PacketDropped";
        case TransportEventType::PacketCorrupted:
            return "PacketCorrupted";

        case TransportEventType::ReceiveQueueFull:
            return "ReceiveQueueFull";
        case TransportEventType::TransmitQueueFull:
            return "TransmitQueueFull";

        case TransportEventType::SignalChanged:
            return "SignalChanged";
        case TransportEventType::LinkQualityChanged:
            return "LinkQualityChanged";

        case TransportEventType::Timeout:
            return "Timeout";
        case TransportEventType::Retry:
            return "Retry";
        case TransportEventType::Error:
            return "Error";

        default:
            return "Unknown";
        }
    }

    [[nodiscard]]
    constexpr const char *ToString(
        EventSeverity severity) noexcept
    {
        switch (severity)
        {
        case EventSeverity::Info:
            return "Info";
        case EventSeverity::Warning:
            return "Warning";
        case EventSeverity::Error:
            return "Error";
        case EventSeverity::Critical:
            return "Critical";
        default:
            return "Unknown";
        }
    }

    //==============================================================================
    // Compile-Time Validation
    //==============================================================================

    static_assert(
        std::is_trivially_copyable_v<EventHeader>,
        "EventHeader must be trivially copyable.");

    static_assert(
        std::is_trivially_copyable_v<PacketEventData>,
        "PacketEventData must be trivially copyable.");

    static_assert(
        std::is_trivially_copyable_v<ErrorEventData>,
        "ErrorEventData must be trivially copyable.");

    static_assert(
        std::is_trivially_copyable_v<LinkEventData>,
        "LinkEventData must be trivially copyable.");

    static_assert(
        std::is_trivially_copyable_v<QueueEventData>,
        "QueueEventData must be trivially copyable.");

    static_assert(
        std::is_trivially_copyable_v<TransportEvent>,
        "TransportEvent must be trivially copyable.");

    //==============================================================================
    // Version
    //==============================================================================

    inline constexpr std::uint32_t TransportEventsVersion = 1;

    //==============================================================================
    // Namespace
    //==============================================================================

} // namespace LoRaMesh