/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : TransportQueue.h
 *  Description : Generic fixed-capacity FIFO queue.
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

#include "../utils/Result.h"

namespace LoRaMesh
{

    /**
     * @brief Fixed-capacity FIFO queue.
     *
     * @tparam T Item type.
     * @tparam Capacity Maximum queue capacity.
     */
    template <typename T, std::size_t Capacity>
    class TransportQueue
    {
    public:
        constexpr TransportQueue() noexcept = default;

        //----------------------------------------------------------------------
        // Capacity
        //----------------------------------------------------------------------

        [[nodiscard]]
        constexpr std::size_t capacity() const noexcept
        {
            return Capacity;
        }

        [[nodiscard]]
        constexpr std::size_t size() const noexcept
        {
            return m_size;
        }

        [[nodiscard]]
        constexpr bool empty() const noexcept
        {
            return m_size == 0;
        }

        [[nodiscard]]
        constexpr bool full() const noexcept
        {
            return m_size == Capacity;
        }

        //----------------------------------------------------------------------
        // Queue Operations
        //----------------------------------------------------------------------

        [[nodiscard]]
        Result<void> push(const T &value) noexcept
        {
            if (full())
            {
                return ErrorCode::BufferFull;
            }

            m_buffer[m_tail] = value;

            m_tail = (m_tail + 1U) % Capacity;

            ++m_size;

            return {};
        }

        [[nodiscard]]
        Result<void> pop(T &value) noexcept
        {
            if (empty())
            {
                return ErrorCode::BufferEmpty;
            }

            value = m_buffer[m_head];

            m_head = (m_head + 1U) % Capacity;

            --m_size;

            return {};
        }

        [[nodiscard]]
        T *front() noexcept
        {
            if (empty())
            {
                return nullptr;
            }

            return &m_buffer[m_head];
        }

        [[nodiscard]]
        const T *front() const noexcept
        {
            if (empty())
            {
                return nullptr;
            }

            return &m_buffer[m_head];
        }

        [[nodiscard]]
        T *back() noexcept
        {
            if (empty())
            {
                return nullptr;
            }

            std::size_t index =
                (m_tail == 0U) ? Capacity - 1U : m_tail - 1U;

            return &m_buffer[index];
        }

        [[nodiscard]]
        const T *back() const noexcept
        {
            if (empty())
            {
                return nullptr;
            }

            std::size_t index =
                (m_tail == 0U) ? Capacity - 1U : m_tail - 1U;

            return &m_buffer[index];
        }

        //----------------------------------------------------------------------
        // Management
        //----------------------------------------------------------------------

        void clear() noexcept
        {
            m_head = 0;
            m_tail = 0;
            m_size = 0;
        }

    private:
        std::array<T, Capacity> m_buffer{};

        std::size_t m_head = 0;

        std::size_t m_tail = 0;

        std::size_t m_size = 0;
    };

} // namespace LoRaMesh