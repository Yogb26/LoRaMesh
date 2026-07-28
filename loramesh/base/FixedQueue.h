/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : FixedQueue.h
 *  Description : Fixed-capacity FIFO queue for embedded systems.
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <cstddef>
#include <utility>

namespace LoRaMesh
{

template<typename T, std::size_t Capacity>
class FixedQueue
{
public:

    using value_type = T;
    using size_type = std::size_t;

    constexpr FixedQueue() noexcept = default;

    [[nodiscard]]
    constexpr size_type size() const noexcept
    {
        return m_count;
    }

    [[nodiscard]]
    constexpr size_type capacity() const noexcept
    {
        return Capacity;
    }

    [[nodiscard]]
    constexpr bool empty() const noexcept
    {
        return m_count == 0U;
    }

    [[nodiscard]]
    constexpr bool full() const noexcept
    {
        return m_count >= Capacity;
    }

    constexpr void clear() noexcept
    {
        m_head = 0U;
        m_tail = 0U;
        m_count = 0U;
    }

    [[nodiscard]]
    constexpr bool push(const T& value) noexcept
    {
        if (full())
        {
            return false;
        }

        m_data[m_tail] = value;
        m_tail = (m_tail + 1U) % Capacity;
        ++m_count;
        return true;
    }

    [[nodiscard]]
    constexpr bool push(T&& value) noexcept
    {
        if (full())
        {
            return false;
        }

        m_data[m_tail] = std::move(value);
        m_tail = (m_tail + 1U) % Capacity;
        ++m_count;
        return true;
    }

    [[nodiscard]]
    constexpr bool pop(T& value) noexcept
    {
        if (empty())
        {
            return false;
        }

        value = std::move(m_data[m_head]);
        m_head = (m_head + 1U) % Capacity;
        --m_count;
        return true;
    }

    [[nodiscard]]
    constexpr const T& front() const noexcept
    {
        return m_data[m_head];
    }

    [[nodiscard]]
    constexpr T& front() noexcept
    {
        return m_data[m_head];
    }

private:

    std::array<T, Capacity> m_data{};
    size_type m_head = 0U;
    size_type m_tail = 0U;
    size_type m_count = 0U;
};

} // namespace LoRaMesh
