/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : FrameBuffer.h
 *  Description : Fixed-size circular frame buffer.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace LoRaMesh
{
namespace Frame
{

template <std::size_t Size>
class FrameBuffer
{
public:

    constexpr FrameBuffer() noexcept = default;

    //----------------------------------------------------------------------
    // Buffer Management
    //----------------------------------------------------------------------

    void clear() noexcept
    {
        m_head = 0;
        m_tail = 0;
        m_count = 0;
    }

    [[nodiscard]]
    constexpr bool empty() const noexcept
    {
        return m_count == 0;
    }

    [[nodiscard]]
    constexpr bool full() const noexcept
    {
        return m_count == Size;
    }

    [[nodiscard]]
    constexpr std::size_t size() const noexcept
    {
        return m_count;
    }

    [[nodiscard]]
    constexpr std::size_t capacity() const noexcept
    {
        return Size;
    }

    [[nodiscard]]
    constexpr std::size_t available() const noexcept
    {
        return Size - m_count;
    }

    //----------------------------------------------------------------------
    // Write
    //----------------------------------------------------------------------

    bool push(std::uint8_t value) noexcept
    {
        if (full())
            return false;

        m_buffer[m_tail] = value;
        m_tail = (m_tail + 1) % Size;
        ++m_count;

        return true;
    }

    bool write(const std::uint8_t* data,
               std::size_t length) noexcept
    {
        if (length > available())
            return false;

        for (std::size_t i = 0; i < length; ++i)
        {
            push(data[i]);
        }

        return true;
    }

    //----------------------------------------------------------------------
    // Read
    //----------------------------------------------------------------------

    bool pop(std::uint8_t& value) noexcept
    {
        if (empty())
            return false;

        value = m_buffer[m_head];

        m_head = (m_head + 1) % Size;

        --m_count;

        return true;
    }

    bool read(std::uint8_t* data,
              std::size_t length) noexcept
    {
        if (length > m_count)
            return false;

        for (std::size_t i = 0; i < length; ++i)
        {
            pop(data[i]);
        }

        return true;
    }

    //----------------------------------------------------------------------
    // Peek
    //----------------------------------------------------------------------

    [[nodiscard]]
    bool peek(std::size_t index,
              std::uint8_t& value) const noexcept
    {
        if (index >= m_count)
            return false;

        value = m_buffer[(m_head + index) % Size];

        return true;
    }

private:

    std::uint8_t m_buffer[Size]{};

    std::size_t m_head = 0;

    std::size_t m_tail = 0;

    std::size_t m_count = 0;
};

} // namespace Frame
} // namespace LoRaMesh