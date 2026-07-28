/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : TransportManager.h
 *  Description : Transport manager interface.
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

#include "../utils/Result.h"
#include "ITransport.h"
#include "TransportObserver.h"
#include "TransportStatistics.h"

namespace LoRaMesh
{

    template <std::size_t MaxTransports = 4,
              std::size_t MaxObservers = 8>
    class TransportManager
    {
    public:
        constexpr TransportManager() noexcept = default;

        ~TransportManager() = default;

        TransportManager(const TransportManager &) = delete;
        TransportManager &operator=(const TransportManager &) = delete;

        //==========================================================================
        // Capacity
        //==========================================================================

        [[nodiscard]]
        constexpr std::size_t capacity() const noexcept
        {
            return MaxTransports;
        }

        [[nodiscard]]
        constexpr std::size_t size() const noexcept
        {
            return m_transportCount;
        }

        [[nodiscard]]
        constexpr bool empty() const noexcept
        {
            return m_transportCount == 0;
        }

        [[nodiscard]]
        constexpr bool full() const noexcept
        {
            return m_transportCount >= MaxTransports;
        }

        //==========================================================================
        // Observer Access
        //==========================================================================

        [[nodiscard]]
        ObserverRegistry<MaxObservers> &observers() noexcept
        {
            return m_observers;
        }

        [[nodiscard]]
        const ObserverRegistry<MaxObservers> &observers() const noexcept
        {
            return m_observers;
        }

    protected:
        std::array<ITransport *, MaxTransports> m_transports{};

        std::size_t m_transportCount = 0;

        ObserverRegistry<MaxObservers> m_observers;

        TransportStatistics m_statistics;
    };

} // namespace LoRaMesh

//==============================================================================
// Transport Registration
//==============================================================================

struct TransportEntry
{
    ITransport *transport = nullptr;

    TransportType type = TransportType::Unknown;

    bool enabled = true;

    bool primary = false;

    constexpr void reset() noexcept
    {
        transport = nullptr;
        type = TransportType::Unknown;
        enabled = true;
        primary = false;
    }

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return transport != nullptr;
    }
};

//==============================================================================
// Transport Management
//==============================================================================

public:
[[nodiscard]]
Result<void> addTransport(
    ITransport &transport,
    bool primary = false) noexcept
{
    if (full())
    {
        return ErrorCode::BufferFull;
    }

    if (contains(transport))
    {
        return ErrorCode::AlreadyExists;
    }

    TransportEntry entry;
    entry.transport = &transport;
    entry.type = transport.type();
    entry.enabled = true;
    entry.primary = primary;

    if (primary)
    {
        for (std::size_t i = 0; i < m_transportCount; ++i)
        {
            m_entries[i].primary = false;
        }
    }

    m_entries[m_transportCount++] = entry;

    return {};
}

[[nodiscard]]
Result<void> removeTransport(
    ITransport &transport) noexcept
{
    for (std::size_t i = 0; i < m_transportCount; ++i)
    {
        if (m_entries[i].transport == &transport)
        {
            for (std::size_t j = i;
                 j + 1 < m_transportCount;
                 ++j)
            {
                m_entries[j] = m_entries[j + 1];
            }

            --m_transportCount;
            m_entries[m_transportCount].reset();

            return {};
        }
    }

    return ErrorCode::NotFound;
}

[[nodiscard]]
bool contains(
    const ITransport &transport) const noexcept
{
    for (std::size_t i = 0; i < m_transportCount; ++i)
    {
        if (m_entries[i].transport == &transport)
        {
            return true;
        }
    }

    return false;
}

//==============================================================================
// Lookup
//==============================================================================

[[nodiscard]]
ITransport *primaryTransport() noexcept
{
    for (std::size_t i = 0; i < m_transportCount; ++i)
    {
        if (m_entries[i].primary)
        {
            return m_entries[i].transport;
        }
    }

    return nullptr;
}

[[nodiscard]]
ITransport *findTransport(
    TransportType type) noexcept
{
    for (std::size_t i = 0; i < m_transportCount; ++i)
    {
        if (m_entries[i].type == type)
        {
            return m_entries[i].transport;
        }
    }

    return nullptr;
}

//==============================================================================
// Manager State
//==============================================================================

enum class TransportManagerState : std::uint8_t
{
    Uninitialized = 0,
    Initialized,
    Running,
    Stopped
};

//==============================================================================
// Lifecycle
//==============================================================================

public:
[[nodiscard]]
TransportManagerState state() const noexcept
{
    return m_state;
}

[[nodiscard]]
bool initialized() const noexcept
{
    return m_state != TransportManagerState::Uninitialized;
}

[[nodiscard]]
bool running() const noexcept
{
    return m_state == TransportManagerState::Running;
}

[[nodiscard]]
Result<void> initialize() noexcept
{
    if (initialized())
    {
        return ErrorCode::AlreadyInitialized;
    }

    for (std::size_t i = 0; i < m_transportCount; ++i)
    {
        auto *transport = m_entries[i].transport;

        if (transport == nullptr)
        {
            continue;
        }

        auto result = transport->initialize();

        if (!result)
        {
            return result.error();
        }
    }

    m_state = TransportManagerState::Initialized;

    return {};
}

[[nodiscard]]
Result<void> start() noexcept
{
    if (!initialized())
    {
        return ErrorCode::NotInitialized;
    }

    if (running())
    {
        return ErrorCode::AlreadyRunning;
    }

    for (std::size_t i = 0; i < m_transportCount; ++i)
    {
        auto *transport = m_entries[i].transport;

        if (transport == nullptr || !m_entries[i].enabled)
        {
            continue;
        }

        auto result = transport->start();

        if (!result)
        {
            return result.error();
        }
    }

    m_state = TransportManagerState::Running;

    return {};
}

[[nodiscard]]
Result<void> stop() noexcept
{
    if (!running())
    {
        return ErrorCode::InvalidState;
    }

    for (std::size_t i = 0; i < m_transportCount; ++i)
    {
        auto *transport = m_entries[i].transport;

        if (transport == nullptr)
        {
            continue;
        }

        auto result = transport->stop();

        if (!result)
        {
            return result.error();
        }
    }

    m_state = TransportManagerState::Stopped;

    return {};
}

void reset() noexcept
{
    m_transportCount = 0;

    for (auto &entry : m_entries)
    {
        entry.reset();
    }

    m_observers.clear();

    m_state = TransportManagerState::Uninitialized;
}

protected:
TransportManagerState m_state =
    TransportManagerState::Uninitialized;

//==============================================================================
// Routing
//==============================================================================

enum class RoutingPolicy : std::uint8_t
{
    Primary,
    Specific,
    Broadcast,
    BestAvailable
};

//==============================================================================
// Packet Routing
//==============================================================================

public:
[[nodiscard]]
Result<void> send(
    const PacketView &packet,
    RoutingPolicy policy =
        RoutingPolicy::Primary,
    TransportType transport =
        TransportType::Unknown) noexcept
{
    switch (policy)
    {
    case RoutingPolicy::Primary:
    {
        auto *tx = primaryTransport();

        if (tx == nullptr)
        {
            return ErrorCode::NotFound;
        }

        return tx->send(packet);
    }

    case RoutingPolicy::Specific:
    {
        auto *tx = findTransport(transport);

        if (tx == nullptr)
        {
            return ErrorCode::NotFound;
        }

        return tx->send(packet);
    }

    case RoutingPolicy::Broadcast:
    {
        bool delivered = false;

        for (std::size_t i = 0;
             i < m_transportCount;
             ++i)
        {
            auto *tx = m_entries[i].transport;

            if (tx == nullptr ||
                !m_entries[i].enabled)
            {
                continue;
            }

            auto result = tx->send(packet);

            if (result)
            {
                delivered = true;
            }
        }

        if (!delivered)
        {
            return ErrorCode::OperationFailed;
        }

        return {};
    }

    case RoutingPolicy::BestAvailable:
    {
        // Placeholder for future routing metrics
        auto *tx = primaryTransport();

        if (tx == nullptr)
        {
            return ErrorCode::NotFound;
        }

        return tx->send(packet);
    }
    }

    return ErrorCode::InvalidArgument;
}

//==============================================================================
// Transport Control
//==============================================================================

public:
[[nodiscard]]
Result<void> enableTransport(
    TransportType type) noexcept
{
    auto *transport = findTransport(type);

    if (transport == nullptr)
    {
        return ErrorCode::NotFound;
    }

    for (std::size_t i = 0; i < m_transportCount; ++i)
    {
        if (m_entries[i].transport == transport)
        {
            m_entries[i].enabled = true;
            return {};
        }
    }

    return ErrorCode::NotFound;
}

[[nodiscard]]
Result<void> disableTransport(
    TransportType type) noexcept
{
    auto *transport = findTransport(type);

    if (transport == nullptr)
    {
        return ErrorCode::NotFound;
    }

    for (std::size_t i = 0; i < m_transportCount; ++i)
    {
        if (m_entries[i].transport == transport)
        {
            m_entries[i].enabled = false;
            return {};
        }
    }

    return ErrorCode::NotFound;
}

//==============================================================================
// Event Dispatch
//==============================================================================

public:
void notify(const TransportEvent &event) noexcept
{
    m_observers.dispatch(event);
}

//==============================================================================
// Statistics
//==============================================================================

[[nodiscard]]
TransportStatistics aggregateStatistics() const noexcept
{
    TransportStatistics total{};

    for (std::size_t i = 0; i < m_transportCount; ++i)
    {
        const auto *transport = m_entries[i].transport;

        if (transport == nullptr)
        {
            continue;
        }

        const auto stats = transport->statistics();

        total.packet.txPackets += stats.packet.txPackets;
        total.packet.rxPackets += stats.packet.rxPackets;

        total.packet.txBytes += stats.packet.txBytes;
        total.packet.rxBytes += stats.packet.rxBytes;

        total.error.txErrors += stats.error.txErrors;
        total.error.rxErrors += stats.error.rxErrors;

        total.retry.totalRetries += stats.retry.totalRetries;

        total.link.connectCount += stats.link.connectCount;
        total.link.disconnectCount += stats.link.disconnectCount;
    }

    return total;
}

//==============================================================================
// Iteration
//==============================================================================

[[nodiscard]]
const TransportEntry &
operator[](std::size_t index) const noexcept
{
    return m_entries[index];
}

[[nodiscard]]
TransportEntry &
operator[](std::size_t index) noexcept
{
    return m_entries[index];
}

//==============================================================================
// Validation
//==============================================================================

static_assert(MaxTransports > 0,
              "MaxTransports must be greater than zero.");

static_assert(MaxObservers > 0,
              "MaxObservers must be greater than zero.");

static_assert(
    std::is_polymorphic_v<ITransport>,
    "ITransport must be polymorphic.");

static_assert(
    std::has_virtual_destructor_v<ITransport>,
    "ITransport requires a virtual destructor.");

inline constexpr std::uint32_t
    TransportManagerVersion = 1;
}
; // class TransportManager

} // namespace LoRaMesh