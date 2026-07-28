/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : TransportBuffer.h
 *  Description : Generic fixed-size transport buffer.
 *
 ******************************************************************************/

#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>

#include "../utils/Result.h"

namespace LoRaMesh
{

    /**
     * @brief Fixed-size transport buffer.
     *
     * @tparam Capacity Buffer capacity in bytes.
     */
    template <std::size_t Capacity>
    class TransportBuffer
    {
    public:
        constexpr TransportBuffer() noexcept = default;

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
        // Data Access
        //----------------------------------------------------------------------

        [[nodiscard]]
        std::uint8_t *data() noexcept
        {
            return m_buffer.data();
        }

        [[nodiscard]]
        const std::uint8_t *data() const noexcept
        {
            return m_buffer.data();
        }

        //----------------------------------------------------------------------
        // Operations
        //----------------------------------------------------------------------

        void clear() noexcept
        {
            m_size = 0;
        }

        [[nodiscard]]
        Result<void> resize(std::size_t size) noexcept
        {
            if (size > Capacity)
            {
                return ErrorCode::BufferOverflow;
            }

            m_size = size;

            return {};
        }

        [[nodiscard]]
        Result<void> assign(
            const std::uint8_t *data,
            std::size_t length) noexcept
        {
            if (length > Capacity)
            {
                return ErrorCode::BufferOverflow;
            }

            std::copy_n(data, length, m_buffer.begin());

            m_size = length;

            return {};
        }

        [[nodiscard]]
        Result<void> append(
            const std::uint8_t *data,
            std::size_t length) noexcept
        {
            if ((m_size + length) > Capacity)
            {
                return ErrorCode::BufferOverflow;
            }

            std::copy_n(
                data,
                length,
                m_buffer.begin() + m_size);

            m_size += length;

            return {};
        }

        [[nodiscard]]
        std::uint8_t &operator[](
            std::size_t index) noexcept
        {
            return m_buffer[index];
        }

        [[nodiscard]]
        const std::uint8_t &operator[](
            std::size_t index) const noexcept
        {
            return m_buffer[index];
        }

    private:
        std::array<std::uint8_t, Capacity> m_buffer{};

        std::size_t m_size = 0;
    };

} // namespace LoRaMesh