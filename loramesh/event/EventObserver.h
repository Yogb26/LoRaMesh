/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : EventObserver.h
 * Description : Generic event observer.
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <type_traits>

#include "../utils/Result.h"
#include "Event.h"

namespace LoRaMesh
{

    //==============================================================================
    // Event Result
    //==============================================================================

    enum class EventResult : std::uint8_t
    {
        Continue = 0,

        Stop
    };

    //==============================================================================
    // Observer Priority
    //==============================================================================

    enum class ObserverPriority : std::uint8_t
    {
        Lowest = 0,

        Low,

        Normal,

        High,

        Highest
    };

    //==============================================================================
    // Event Filter
    //==============================================================================

    struct EventFilter
    {
        EventDomain domain = EventDomain::Application;

        EventSeverity minimumSeverity =
            EventSeverity::Trace;

        bool enabled = true;

        [[nodiscard]]
        constexpr bool matches(
            const Event &event) const noexcept
        {
            if (!enabled)
            {
                return false;
            }

            if (domain != event.header.id.domain)
            {
                return false;
            }

            return static_cast<std::uint8_t>(
                       event.header.severity) >= static_cast<std::uint8_t>(minimumSeverity);
        }
    };

    //==============================================================================
    // Observer Interface
    //==============================================================================

    class IEventObserver
    {
    public:
        virtual ~IEventObserver() = default;

        [[nodiscard]]
        virtual EventResult
        onEvent(
            const Event &event) noexcept = 0;

        [[nodiscard]]
        virtual const char *
        name() const noexcept = 0;
    };

    //==============================================================================
    // Registration
    //==============================================================================

    struct ObserverRegistration
    {
        IEventObserver *observer = nullptr;

        ObserverPriority priority =
            ObserverPriority::Normal;

        EventFilter filter{};

        [[nodiscard]]
        constexpr bool valid() const noexcept
        {
            return observer != nullptr;
        }
    };

    template <std::size_t MaxObservers = 16>
    class EventObserverRegistry
    {
    public:
        constexpr EventObserverRegistry() noexcept = default;

        [[nodiscard]]
        constexpr std::size_t size() const noexcept
        {
            return m_size;
        }

        [[nodiscard]]
        constexpr std::size_t capacity() const noexcept
        {
            return MaxObservers;
        }

        [[nodiscard]]
        constexpr bool empty() const noexcept
        {
            return m_size == 0;
        }

        [[nodiscard]]
        constexpr bool full() const noexcept
        {
            return m_size >= MaxObservers;
        }

    private:
        std::array<
            ObserverRegistration,
            MaxObservers>
            m_entries{};

        std::size_t m_size = 0;
    };