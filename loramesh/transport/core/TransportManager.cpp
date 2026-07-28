/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : TransportManager.cpp
 *  Description : Transport manager implementation.
 *
 ******************************************************************************/

#include "TransportManager.h"

namespace LoRaMesh
{

//==============================================================================
// Constructor / Destructor
//==============================================================================

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
TransportManager<MaxTransports, MaxObservers>::TransportManager() noexcept
    : m_transportCount(0),
      m_state(TransportManagerState::Uninitialized)
{
}

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
TransportManager<MaxTransports, MaxObservers>::~TransportManager() = default;

//==============================================================================
// Internal Helpers
//==============================================================================

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
void TransportManager<MaxTransports, MaxObservers>::clearEntries() noexcept
{
    for (auto& entry : m_entries)
    {
        entry.reset();
    }

    m_transportCount = 0;
}

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
void TransportManager<MaxTransports, MaxObservers>::clearStatistics() noexcept
{
    m_statistics.reset();
}

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
void TransportManager<MaxTransports, MaxObservers>::clearObservers() noexcept
{
    m_observers.clear();
}

} // namespace LoRaMesh

//==============================================================================
// Lifecycle
//==============================================================================

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
Result<void>
TransportManager<MaxTransports, MaxObservers>::initialize() noexcept
{
    if (m_state != TransportManagerState::Uninitialized)
    {
        return Error::alreadyInitialized(ErrorDomain::Transport);
    }

    std::size_t initializedCount = 0;

    for (std::size_t i = 0; i < m_transportCount; ++i)
    {
        auto& entry = m_entries[i];

        if (!entry.enabled || entry.transport == nullptr)
        {
            continue;
        }

        auto result =
            entry.transport->initialize(entry.transport->configuration());

        if (!result)
        {
            while (initializedCount > 0)
            {
                --initializedCount;

                auto* transport =
                    m_entries[initializedCount].transport;

                if (transport != nullptr)
                {
                    (void)transport->reset();
                }
            }

            m_state = TransportManagerState::Uninitialized;
            return result.error();
        }

        ++initializedCount;
    }

    m_state = TransportManagerState::Initialized;
    return {};
}

//------------------------------------------------------------------------------

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
Result<void>
TransportManager<MaxTransports, MaxObservers>::start() noexcept
{
    if (m_state != TransportManagerState::Initialized)
    {
        return Error::invalidState(ErrorDomain::Transport);
    }

    std::size_t startedCount = 0;

    for (std::size_t i = 0; i < m_transportCount; ++i)
    {
        auto& entry = m_entries[i];

        if (!entry.enabled || entry.transport == nullptr)
        {
            continue;
        }

        auto result = entry.transport->start();

        if (!result)
        {
            while (startedCount > 0)
            {
                --startedCount;

                auto* transport =
                    m_entries[startedCount].transport;

                if (transport != nullptr)
                {
                    (void)transport->stop();
                }
            }

            m_state = TransportManagerState::Initialized;
            return result.error();
        }

        ++startedCount;

        notifyStarted(entry.type);
    }

    m_state = TransportManagerState::Running;

    return {};
}

//------------------------------------------------------------------------------

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
Result<void>
TransportManager<MaxTransports, MaxObservers>::stop() noexcept
{
    if (m_state != TransportManagerState::Running)
    {
        return Error::invalidState(ErrorDomain::Transport);
    }

    Error lastError = Error::ok();

    for (std::size_t i = 0; i < m_transportCount; ++i)
    {
        auto& entry = m_entries[i];

        if (!entry.enabled || entry.transport == nullptr)
        {
            continue;
        }

        auto result = entry.transport->stop();

        if (!result)
        {
            lastError = result.error();
        }

        notifyStopped(entry.type);
    }

    m_state = TransportManagerState::Stopped;

    if (!lastError)
    {
        return lastError;
    }

    return {};
}

//------------------------------------------------------------------------------

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
void
TransportManager<MaxTransports, MaxObservers>::reset() noexcept
{
    for (std::size_t i = 0; i < m_transportCount; ++i)
    {
        auto& entry = m_entries[i];

        if (entry.transport != nullptr)
        {
            (void)entry.transport->reset();
        }
    }

    clearEntries();
    clearObservers();
    clearStatistics();

    m_state = TransportManagerState::Uninitialized;
}

//==============================================================================
// Runtime
//==============================================================================

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
void
TransportManager<MaxTransports, MaxObservers>::poll() noexcept
{
    if (m_state != TransportManagerState::Running)
    {
        return;
    }

    for (std::size_t i = 0; i < m_transportCount; ++i)
    {
        auto& entry = m_entries[i];

        if (!entry.enabled || entry.transport == nullptr)
        {
            continue;
        }

        entry.transport->poll();
    }
}

//------------------------------------------------------------------------------

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
void
TransportManager<MaxTransports, MaxObservers>::flushAll() noexcept
{
    for (std::size_t i = 0; i < m_transportCount; ++i)
    {
        auto& entry = m_entries[i];

        if (!entry.enabled || entry.transport == nullptr)
        {
            continue;
        }

        entry.transport->flush();
    }
}

//------------------------------------------------------------------------------

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
std::size_t
TransportManager<MaxTransports, MaxObservers>::available() const noexcept
{
    std::size_t total = 0;

    for (std::size_t i = 0; i < m_transportCount; ++i)
    {
        const auto& entry = m_entries[i];

        if (!entry.enabled || entry.transport == nullptr)
        {
            continue;
        }

        total += entry.transport->available();
    }

    return total;
}

//==============================================================================
// Status Helpers
//==============================================================================

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
bool
TransportManager<MaxTransports, MaxObservers>::ready() const noexcept
{
    if (m_state != TransportManagerState::Running)
    {
        return false;
    }

    for (std::size_t i = 0; i < m_transportCount; ++i)
    {
        const auto& entry = m_entries[i];

        if (!entry.enabled || entry.transport == nullptr)
        {
            continue;
        }

        if (!entry.transport->ready())
        {
            return false;
        }
    }

    return true;
}

//------------------------------------------------------------------------------

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
bool
TransportManager<MaxTransports, MaxObservers>::connected() const noexcept
{
    for (std::size_t i = 0; i < m_transportCount; ++i)
    {
        const auto& entry = m_entries[i];

        if (!entry.enabled || entry.transport == nullptr)
        {
            continue;
        }

        if (entry.transport->connected())
        {
            return true;
        }
    }

    return false;
}

//------------------------------------------------------------------------------

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
bool
TransportManager<MaxTransports, MaxObservers>::hasAvailableData() const noexcept
{
    for (std::size_t i = 0; i < m_transportCount; ++i)
    {
        const auto& entry = m_entries[i];

        if (!entry.enabled || entry.transport == nullptr)
        {
            continue;
        }

        if (entry.transport->available() != 0)
        {
            return true;
        }
    }

    return false;
}

//==============================================================================
// Observer Notification
//==============================================================================

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
void
TransportManager<MaxTransports, MaxObservers>::notify(
    const TransportEvent& event) noexcept
{
    if (!event.valid())
    {
        return;
    }

    auto& registry = m_observers;

    for (std::size_t i = 0; i < registry.size(); ++i)
    {
        const auto& registration = registry.entry(i);

        if (!registration.valid())
        {
            continue;
        }

        if (!registration.enabled)
        {
            continue;
        }

        auto* observer = registration.observer;

        if (observer == nullptr)
        {
            continue;
        }

        if (!observer->enabled())
        {
            continue;
        }

        const auto filter = observer->filter();

        if (!filter.accepts(event))
        {
            continue;
        }

        observer->onTransportEvent(event);
    }
}

//==============================================================================
// Event Helpers
//==============================================================================

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
void
TransportManager<MaxTransports, MaxObservers>::notifyStarted(
    TransportType type) noexcept
{
    notify(MakeEvent(
        TransportEventType::Started,
        type));
}

//------------------------------------------------------------------------------

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
void
TransportManager<MaxTransports, MaxObservers>::notifyStopped(
    TransportType type) noexcept
{
    notify(MakeEvent(
        TransportEventType::Stopped,
        type));
}

//------------------------------------------------------------------------------

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
void
TransportManager<MaxTransports, MaxObservers>::notifyConnected(
    TransportType type) noexcept
{
    notify(MakeEvent(
        TransportEventType::Connected,
        type));
}

//------------------------------------------------------------------------------

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
void
TransportManager<MaxTransports, MaxObservers>::notifyDisconnected(
    TransportType type) noexcept
{
    notify(MakeEvent(
        TransportEventType::Disconnected,
        type));
}

//------------------------------------------------------------------------------

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
void
TransportManager<MaxTransports, MaxObservers>::notifyError(
    TransportType type,
    const Error& error) noexcept
{
    auto event = MakeEvent(
        TransportEventType::Error,
        type,
        EventSeverity::Error);

    event.payload.error.error = error.code();

    notify(event);
}

//==============================================================================
// Statistics
//==============================================================================

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
TransportStatistics
TransportManager<MaxTransports, MaxObservers>::statistics() const noexcept
{
    TransportStatistics total{};

    for (std::size_t i = 0; i < m_transportCount; ++i)
    {
        const auto& entry = m_entries[i];

        if (!entry.enabled || entry.transport == nullptr)
        {
            continue;
        }

        const auto stats = entry.transport->statistics();

        total.txPackets      += stats.txPackets;
        total.rxPackets      += stats.rxPackets;

        total.txBytes        += stats.txBytes;
        total.rxBytes        += stats.rxBytes;

        total.txErrors       += stats.txErrors;
        total.rxErrors       += stats.rxErrors;

        total.droppedPackets += stats.droppedPackets;
        total.retries        += stats.retries;

        total.crcErrors      += stats.crcErrors;
        total.timeoutErrors  += stats.timeoutErrors;

        total.connectCount   += stats.connectCount;
        total.disconnectCount+= stats.disconnectCount;
    }

    return total;
}

//------------------------------------------------------------------------------
// Convenience Accessors
//------------------------------------------------------------------------------

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
std::uint64_t
TransportManager<MaxTransports, MaxObservers>::txPackets() const noexcept
{
    return statistics().txPackets;
}

//------------------------------------------------------------------------------

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
std::uint64_t
TransportManager<MaxTransports, MaxObservers>::rxPackets() const noexcept
{
    return statistics().rxPackets;
}

//------------------------------------------------------------------------------

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
std::uint64_t
TransportManager<MaxTransports, MaxObservers>::txBytes() const noexcept
{
    return statistics().txBytes;
}

//------------------------------------------------------------------------------

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
std::uint64_t
TransportManager<MaxTransports, MaxObservers>::rxBytes() const noexcept
{
    return statistics().rxBytes;
}

//------------------------------------------------------------------------------

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
std::uint64_t
TransportManager<MaxTransports, MaxObservers>::errorCount() const noexcept
{
    const auto stats = statistics();
    return stats.txErrors + stats.rxErrors;
}

//------------------------------------------------------------------------------

template<std::size_t MaxTransports,
         std::size_t MaxObservers>
void
TransportManager<MaxTransports, MaxObservers>::resetStatistics() noexcept
{
    for (std::size_t i = 0; i < m_transportCount; ++i)
    {
        auto& entry = m_entries[i];

        if (!entry.enabled || entry.transport == nullptr)
        {
            continue;
        }

        entry.transport->resetStatistics();
    }
}