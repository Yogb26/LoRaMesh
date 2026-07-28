/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : EventQueue.h
 * Description : Fixed-capacity event queue.
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "../utils/Result.h"
#include "Event.h"

namespace LoRaMesh
{

//==============================================================================
// Configuration
//==============================================================================

inline constexpr std::size_t DefaultEventPayloadSize = 64;

//==============================================================================
// Event Envelope
//==============================================================================

template<std::size_t PayloadSize = DefaultEventPayloadSize>
struct EventEnvelope
{
    EventHeader header{};

    std::array<std::uint8_t, PayloadSize> payload{};

    std::size_t payloadSize = 0;

    [[nodiscard]]
    Event event() const noexcept
    {
        Event e;

        e.header = header;

        e.payload =
            payloadSize ? payload.data() : nullptr;

        e.payloadSize = payloadSize;

        return e;
    }
};


template<
    std::size_t Capacity = 32,
    std::size_t PayloadSize = DefaultEventPayloadSize>
class EventQueue
{
public:

    constexpr EventQueue() noexcept = default;

    [[nodiscard]]
    constexpr bool empty() const noexcept
    {
        return m_count == 0;
    }

    [[nodiscard]]
    constexpr bool full() const noexcept
    {
        return m_count >= Capacity;
    }

    [[nodiscard]]
    constexpr std::size_t size() const noexcept
    {
        return m_count;
    }

    [[nodiscard]]
    constexpr std::size_t capacity() const noexcept
    {
        return Capacity;
    }


        [[nodiscard]]
    Result<void>
    push(const Event& event) noexcept
    {
        if(full())
        {
            return ErrorCode::BufferFull;
        }

        if(event.payloadSize > PayloadSize)
        {
            return ErrorCode::BufferOverflow;
        }

        auto& slot = m_queue[m_tail];

        slot.header = event.header;

        slot.payloadSize = event.payloadSize;

        if(event.payloadSize)
        {
            std::memcpy(
                slot.payload.data(),
                event.payload,
                event.payloadSize);
        }

        m_tail = (m_tail + 1) % Capacity;

        ++m_count;

        return {};
    }


        [[nodiscard]]
    Result<EventEnvelope<PayloadSize>>
    pop() noexcept
    {
        if(empty())
        {
            return ErrorCode::QueueEmpty;
        }

        auto result = m_queue[m_head];

        m_head = (m_head + 1) % Capacity;

        --m_count;

        return result;
    }


        void clear() noexcept
    {
        m_head = 0;

        m_tail = 0;

        m_count = 0;
    }

private:

    std::array<
        EventEnvelope<PayloadSize>,
        Capacity> m_queue{};

    std::size_t m_head = 0;

    std::size_t m_tail = 0;

    std::size_t m_count = 0;
};

} // namespace LoRaMesh