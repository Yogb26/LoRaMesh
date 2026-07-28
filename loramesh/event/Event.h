/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : Event.h
 * Description : Generic event object.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "EventTypes.h"

namespace LoRaMesh
{

    using EventType = std::uint16_t;

    //==============================================================================
    // Event Identifier
    //==============================================================================

    struct EventId
    {
        EventDomain domain = EventDomain::Application;

        EventType type = 0;

        [[nodiscard]]
        constexpr bool
        operator==(const EventId &) const noexcept = default;
    };

    //==============================================================================
    // Event Header
    //==============================================================================

    struct EventHeader
    {
        EventId id{};

        EventSeverity severity =
            EventSeverity::Info;

        EventPriority priority =
            EventPriority::Normal;

        EventFlags flags =
            EventFlags::None;

        std::uint32_t timestamp = 0;

        std::uint32_t sequence = 0;

        std::uint16_t source = 0;

        std::uint16_t reserved = 0;
    };

    //==============================================================================
    // Generic Event
    //==============================================================================

    struct Event
    {
        EventHeader header{};

        const void *payload = nullptr;

        std::size_t payloadSize = 0;

        [[nodiscard]]
        constexpr bool
        hasPayload() const noexcept
        {
            return payload != nullptr &&
                   payloadSize != 0;
        }

        template <typename T>
        [[nodiscard]]
        constexpr const T *
        payloadAs() const noexcept
        {
            if (payloadSize != sizeof(T))
            {
                return nullptr;
            }

            return static_cast<const T *>(payload);
        }
    };

} // namespace LoRaMesh