/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : EventDispatcher.h
 * Description : Generic event dispatcher.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>

#include "EventObserver.h"

namespace LoRaMesh
{

template<std::size_t MaxObservers = 16>
class EventDispatcher
{
public:

    explicit constexpr
    EventDispatcher(
        EventObserverRegistry<MaxObservers>& registry) noexcept :
        m_registry(registry)
    {
    }

    [[nodiscard]]
    EventResult dispatch(
        const Event& event) noexcept
    {
        for (std::size_t i = 0;
             i < m_registry.size();
             ++i)
        {
            auto& entry = m_registry[i];

            if (!entry.valid())
            {
                continue;
            }

            if (!entry.filter.matches(event))
            {
                continue;
            }

            auto result =
                entry.observer->onEvent(event);

            if (result == EventResult::Stop)
            {
                return EventResult::Stop;
            }
        }

        return EventResult::Continue;
    }

private:

    EventObserverRegistry<MaxObservers>&
        m_registry;
};

} // namespace LoRaMesh