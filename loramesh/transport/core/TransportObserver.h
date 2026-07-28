/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : TransportObserver.h
 *  Description : Transport event observer interface.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "TransportEvents.h"

namespace LoRaMesh
{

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
// Observer Filter
//==============================================================================

struct ObserverFilter
{
    /// Receive all events.
    bool receiveAll = true;

    /// Transport filter.
    TransportType transport = TransportType::Unknown;

    /// Event severity filter.
    EventSeverity severity = EventSeverity::Info;

    constexpr void reset() noexcept
    {
        receiveAll = true;
        transport = TransportType::Unknown;
        severity = EventSeverity::Info;
    }

    [[nodiscard]]
    constexpr bool accepts(
        const TransportEvent& event) const noexcept
    {
        if (receiveAll)
            return true;

        if (transport != TransportType::Unknown &&
            transport != event.header.transport)
            return false;

        return
            static_cast<std::uint8_t>(event.header.severity) >=
            static_cast<std::uint8_t>(severity);
    }
};

//==============================================================================
// Transport Observer
//==============================================================================

class ITransportObserver
{
public:

    virtual ~ITransportObserver() = default;

    /// Event callback.
    virtual void onTransportEvent(
        const TransportEvent& event) noexcept = 0;

    /// Observer priority.
    [[nodiscard]]
    virtual ObserverPriority priority() const noexcept
    {
        return ObserverPriority::Normal;
    }

    /// Event filter.
    [[nodiscard]]
    virtual ObserverFilter filter() const noexcept
    {
        return {};
    }

    /// Observer name.
    [[nodiscard]]
    virtual const char* name() const noexcept
    {
        return "Observer";
    }

    /// Observer enabled.
    [[nodiscard]]
    virtual bool enabled() const noexcept
    {
        return true;
    }
};

} // namespace LoRaMesh

//==============================================================================
// Observer Registration
//==============================================================================

struct ObserverRegistration
{
    ITransportObserver* observer = nullptr;

    ObserverPriority priority =
        ObserverPriority::Normal;

    bool enabled = true;

    constexpr void reset() noexcept
    {
        observer = nullptr;
        priority = ObserverPriority::Normal;
        enabled = true;
    }

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return observer != nullptr;
    }
};

//==============================================================================
// Observer Registry
//==============================================================================

template<std::size_t MaxObservers>
class ObserverRegistry
{
public:

    constexpr ObserverRegistry() noexcept = default;

    [[nodiscard]]
    constexpr std::size_t capacity() const noexcept
    {
        return MaxObservers;
    }

    [[nodiscard]]
    constexpr std::size_t size() const noexcept
    {
        return m_count;
    }

    [[nodiscard]]
    constexpr bool empty() const noexcept
    {
        return m_count == 0;
    }

    [[nodiscard]]
    constexpr bool full() const noexcept
    {
        return m_count >= MaxObservers;
    }

    constexpr void clear() noexcept
    {
        for (auto& entry : m_entries)
        {
            entry.reset();
        }

        m_count = 0;
    }

    [[nodiscard]]
    bool contains(
        const ITransportObserver* observer) const noexcept
    {
        if (observer == nullptr)
            return false;

        for (std::size_t i = 0; i < m_count; ++i)
        {
            if (m_entries[i].observer == observer)
                return true;
        }

        return false;
    }

protected:

    ObserverRegistration m_entries[MaxObservers]{};

    std::size_t m_count = 0;
};

//==============================================================================
// Observer Management
//==============================================================================

public:

    [[nodiscard]]
    bool addObserver(
        ITransportObserver& observer,
        ObserverPriority priority = ObserverPriority::Normal) noexcept
    {
        if (full() || contains(&observer))
        {
            return false;
        }

        ObserverRegistration registration;
        registration.observer = &observer;
        registration.priority = priority;
        registration.enabled = true;

        std::size_t index = m_count;

        while (index > 0 &&
               static_cast<std::uint8_t>(m_entries[index - 1].priority) <
               static_cast<std::uint8_t>(priority))
        {
            m_entries[index] = m_entries[index - 1];
            --index;
        }

        m_entries[index] = registration;
        ++m_count;

        return true;
    }

    [[nodiscard]]
    bool removeObserver(
        ITransportObserver& observer) noexcept
    {
        for (std::size_t i = 0; i < m_count; ++i)
        {
            if (m_entries[i].observer == &observer)
            {
                for (std::size_t j = i; j + 1 < m_count; ++j)
                {
                    m_entries[j] = m_entries[j + 1];
                }

                --m_count;
                m_entries[m_count].reset();

                return true;
            }
        }

        return false;
    }

    [[nodiscard]]
    ITransportObserver* findObserver(
        const char* name) const noexcept
    {
        if (name == nullptr)
        {
            return nullptr;
        }

        for (std::size_t i = 0; i < m_count; ++i)
        {
            const auto* observer = m_entries[i].observer;

            if (observer != nullptr &&
                std::strcmp(observer->name(), name) == 0)
            {
                return observer;
            }
        }

        return nullptr;
    }

//==============================================================================
// Event Dispatch
//==============================================================================

    void dispatch(
        const TransportEvent& event) noexcept
    {
        for (std::size_t i = 0; i < m_count; ++i)
        {
            auto& entry = m_entries[i];

            if (!entry.enabled)
            {
                continue;
            }

            auto* observer = entry.observer;

            if (observer == nullptr)
            {
                continue;
            }

            if (!observer->enabled())
            {
                continue;
            }

            if (!observer->filter().accepts(event))
            {
                continue;
            }

            observer->onTransportEvent(event);
        }
    }

    //==============================================================================
// Iteration Support
//==============================================================================

public:

    [[nodiscard]]
    constexpr const ObserverRegistration&
    operator[](std::size_t index) const noexcept
    {
        return m_entries[index];
    }

    [[nodiscard]]
    constexpr ObserverRegistration&
    operator[](std::size_t index) noexcept
    {
        return m_entries[index];
    }

//==============================================================================
// Compile-Time Validation
//==============================================================================

static_assert(
    std::is_polymorphic_v<ITransportObserver>,
    "ITransportObserver must be polymorphic.");

static_assert(
    std::has_virtual_destructor_v<ITransportObserver>,
    "ITransportObserver requires a virtual destructor.");

static_assert(
    std::is_trivially_copyable_v<ObserverFilter>,
    "ObserverFilter must be trivially copyable.");

static_assert(
    std::is_trivially_copyable_v<ObserverRegistration>,
    "ObserverRegistration must be trivially copyable.");

//==============================================================================
// Version
//==============================================================================

inline constexpr std::uint32_t TransportObserverVersion = 1;

//==============================================================================
// Namespace
//==============================================================================

} // namespace LoRaMesh