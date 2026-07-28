/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : EventManager.h
 * Description : Generic event manager.
 *
 ******************************************************************************/

#pragma once

#include "EventDispatcher.h"
#include "EventObserver.h"
#include "EventQueue.h"

namespace LoRaMesh
{

template<
    std::size_t MaxObservers = 16,
    std::size_t QueueCapacity = 32,
    std::size_t PayloadSize   = DefaultEventPayloadSize>
class EventManager
{
public:

    constexpr EventManager() noexcept :
        m_dispatcher(m_registry)
    {
    }

    //==========================================================================
    // Components
    //==========================================================================

    [[nodiscard]]
    EventObserverRegistry<MaxObservers>&
    registry() noexcept
    {
        return m_registry;
    }

    [[nodiscard]]
    EventDispatcher<MaxObservers>&
    dispatcher() noexcept
    {
        return m_dispatcher;
    }

    [[nodiscard]]
    EventQueue<QueueCapacity, PayloadSize>&
    queue() noexcept
    {
        return m_queue;
    }

    //==========================================================================
    // Immediate Dispatch
    //==========================================================================

    [[nodiscard]]
    EventResult publish(
        const Event& event) noexcept
    {
        return m_dispatcher.dispatch(event);
    }

    //==========================================================================
    // Deferred Dispatch
    //==========================================================================

    [[nodiscard]]
    Result<void> post(
        const Event& event) noexcept
    {
        return m_queue.push(event);
    }

    [[nodiscard]]
    Result<void> processNext() noexcept
    {
        auto result = m_queue.pop();

        if (!result)
        {
            return result.error();
        }

        m_dispatcher.dispatch(
            result.value().event());

        return {};
    }

    [[nodiscard]]
    std::size_t processAll() noexcept
    {
        std::size_t processed = 0;

        while (!m_queue.empty())
        {
            if (!processNext())
            {
                break;
            }

            ++processed;
        }

        return processed;
    }

    void clear() noexcept
    {
        m_queue.clear();
    }

private:

    EventObserverRegistry<MaxObservers> m_registry;

    EventDispatcher<MaxObservers> m_dispatcher;

    EventQueue<
        QueueCapacity,
        PayloadSize> m_queue;
};

inline constexpr std::uint32_t
EventManagerVersion = 1;

} // namespace LoRaMesh