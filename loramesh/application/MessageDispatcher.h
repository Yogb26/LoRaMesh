/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : MessageDispatcher.h
 *  Description : Application message dispatcher.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "../base/FixedQueue.h"
#include "../base/FixedVector.h"
#include "../error/Error.h"
#include "../error/Result.h"

namespace LoRaMesh
{

//==============================================================================
// Message Types
//==============================================================================

using MessageId = std::uint16_t;

constexpr MessageId InvalidMessageId = 0;

//==============================================================================
// Message
//==============================================================================

struct Message
{
    MessageId id = InvalidMessageId;

    std::uint16_t source = 0;

    std::uint16_t destination = 0;

    const void* payload = nullptr;

    std::uint16_t length = 0;

    std::uint32_t timestamp = 0;

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return id != InvalidMessageId;
    }
};

//==============================================================================
// IMessageHandler
//==============================================================================

class IMessageHandler
{
public:

    virtual ~IMessageHandler() = default;

    virtual void handleMessage(
        const Message& message) noexcept = 0;
};

//==============================================================================
// Dispatcher Entry
//==============================================================================

struct DispatcherEntry
{
    MessageId id = InvalidMessageId;

    IMessageHandler* handler = nullptr;

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return handler != nullptr &&
               id != InvalidMessageId;
    }
};

//==============================================================================
// MessageDispatcher
//==============================================================================

template<
    std::size_t MaxHandlers,
    std::size_t QueueSize>
class MessageDispatcher
{
public:

    using HandlerList =
        FixedVector<DispatcherEntry, MaxHandlers>;

    using MessageQueue =
        FixedQueue<Message, QueueSize>;

    //----------------------------------------------------------------------
    // Registration
    //----------------------------------------------------------------------

    Result<void> subscribe(
        MessageId id,
        IMessageHandler& handler) noexcept;

    Result<void> unsubscribe(
        MessageId id,
        IMessageHandler& handler) noexcept;

    //----------------------------------------------------------------------
    // Publishing
    //----------------------------------------------------------------------

    Result<void> publish(
        const Message& message) noexcept;

    //----------------------------------------------------------------------
    // Runtime
    //----------------------------------------------------------------------

    void process() noexcept;

    //----------------------------------------------------------------------
    // Status
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr std::size_t subscriberCount() const noexcept
    {
        return m_handlers.size();
    }

    [[nodiscard]]
    constexpr std::size_t queuedMessages() const noexcept
    {
        return m_queue.size();
    }

private:

    HandlerList m_handlers;

    MessageQueue m_queue;
};

template<std::size_t MaxHandlers, std::size_t QueueSize>
Result<void> MessageDispatcher<MaxHandlers, QueueSize>::subscribe(
    MessageId id,
    IMessageHandler& handler) noexcept
{
    if (id == InvalidMessageId)
    {
        return Error::InvalidArgument;
    }

    for (const auto& entry : m_handlers)
    {
        if (entry.id == id && entry.handler == &handler)
        {
            return Error::AlreadyExists;
        }
    }

    DispatcherEntry entry{};
    entry.id = id;
    entry.handler = &handler;

    if (!m_handlers.push_back(entry))
    {
        return Error::QueueFull;
    }

    return {};
}

template<std::size_t MaxHandlers, std::size_t QueueSize>
Result<void> MessageDispatcher<MaxHandlers, QueueSize>::unsubscribe(
    MessageId id,
    IMessageHandler& handler) noexcept
{
    for (std::size_t i = 0; i < m_handlers.size(); ++i)
    {
        if (m_handlers[i].id == id &&
            m_handlers[i].handler == &handler)
        {
            m_handlers.erase(i);
            return {};
        }
    }

    return Error::NotFound;
}

template<std::size_t MaxHandlers, std::size_t QueueSize>
Result<void> MessageDispatcher<MaxHandlers, QueueSize>::publish(
    const Message& message) noexcept
{
    if (!message.valid())
    {
        return Error::InvalidArgument;
    }

    if (!m_queue.push(message))
    {
        return Error::QueueFull;
    }

    return {};
}

template<std::size_t MaxHandlers, std::size_t QueueSize>
void MessageDispatcher<MaxHandlers, QueueSize>::process() noexcept
{
    Message message{};

    while (m_queue.pop(message))
    {
        for (const auto& entry : m_handlers)
        {
            if (entry.valid() && entry.id == message.id)
            {
                entry.handler->handleMessage(message);
            }
        }
    }
}

} // namespace LoRaMesh