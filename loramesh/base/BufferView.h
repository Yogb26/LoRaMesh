/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : BufferView.h
 * Description : Mutable and immutable buffer views.
 *
 ******************************************************************************/

#pragma once

#include "ByteSpan.h"

namespace LoRaMesh
{

class BufferView
{
public:

    constexpr BufferView() noexcept = default;

    constexpr explicit BufferView(ByteSpan buffer) noexcept
        : m_buffer(buffer)
    {
    }

    constexpr BufferView(Byte* data, Size size) noexcept
        : m_buffer(data, size)
    {
    }

    [[nodiscard]]
    constexpr Byte* data() const noexcept
    {
        return m_buffer.data();
    }

    [[nodiscard]]
    constexpr Size size() const noexcept
    {
        return m_buffer.size();
    }

    [[nodiscard]]
    constexpr Size sizeBytes() const noexcept
    {
        return m_buffer.sizeBytes();
    }

    [[nodiscard]]
    constexpr bool empty() const noexcept
    {
        return m_buffer.empty();
    }

    [[nodiscard]]
    constexpr Byte& operator[](Size index) const noexcept
    {
        return m_buffer[index];
    }

    [[nodiscard]]
    constexpr ByteSpan span() const noexcept
    {
        return m_buffer;
    }

private:

    ByteSpan m_buffer;
};

//==============================================================================

class ConstBufferView
{
public:

    constexpr ConstBufferView() noexcept = default;

    constexpr explicit ConstBufferView(ConstByteSpan buffer) noexcept
        : m_buffer(buffer)
    {
    }

    constexpr ConstBufferView(const Byte* data, Size size) noexcept
        : m_buffer(data, size)
    {
    }

    [[nodiscard]]
    constexpr const Byte* data() const noexcept
    {
        return m_buffer.data();
    }

    [[nodiscard]]
    constexpr Size size() const noexcept
    {
        return m_buffer.size();
    }

    [[nodiscard]]
    constexpr Size sizeBytes() const noexcept
    {
        return m_buffer.sizeBytes();
    }

    [[nodiscard]]
    constexpr bool empty() const noexcept
    {
        return m_buffer.empty();
    }

    [[nodiscard]]
    constexpr const Byte& operator[](Size index) const noexcept
    {
        return m_buffer[index];
    }

    [[nodiscard]]
    constexpr ConstByteSpan span() const noexcept
    {
        return m_buffer;
    }

    constexpr void clear() noexcept
    {
        fill(0);
    }

    constexpr void fill(Byte value) noexcept
    {
        m_buffer.fill(value);
    }

    constexpr Size copyFrom(ConstByteSpan src) noexcept
    {
        return src.copyTo(m_buffer);
    }

    constexpr Size copyTo(ByteSpan dst) const noexcept
    {
        return m_buffer.copyTo(dst);
    }

    [[nodiscard]]
    constexpr BufferView subView(
        Size offset,
        Size count) const noexcept
    {
        return BufferView(
            m_buffer.subspan(offset, count));
    }

    [[nodiscard]]
    constexpr Byte& front() noexcept
    {
        return m_buffer.front();
    }

    [[nodiscard]]
    constexpr Byte& back() noexcept
    {
        return m_buffer.back();
    }

    constexpr void reset() noexcept
    {
        m_buffer = {};
    }

private:

    ConstByteSpan m_buffer;
};

} // namespace LoRaMesh