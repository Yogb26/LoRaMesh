/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : FrameView.h
 * Description : Non-owning immutable frame view.
 *
 * Copyright (c) 2026
 *
 ******************************************************************************/

#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <loramesh/base/Error.h>
#include <loramesh/base/Result.h>

namespace LoRaMesh
{

template<std::size_t Capacity>
class Frame;

/**
 * @brief Immutable non-owning frame view.
 *
 * FrameView never allocates memory.
 * FrameView never owns memory.
 *
 * The lifetime of the underlying buffer must exceed
 * the lifetime of FrameView.
 */
class FrameView
{
public:

    using value_type     = uint8_t;
    using size_type      = std::size_t;

    using iterator       = const uint8_t*;
    using const_iterator = const uint8_t*;

    //----------------------------------------------------------------------
    // Constructors
    //----------------------------------------------------------------------

    constexpr FrameView() noexcept
        : m_data(nullptr)
        , m_size(0)
    {
    }

    constexpr FrameView(
        const void* data,
        size_type length) noexcept
        : m_data(static_cast<const uint8_t*>(data))
        , m_size(length)
    {
    }

    template<std::size_t Capacity>
    FrameView(const Frame<Capacity>& frame) noexcept
        : m_data(frame.data())
        , m_size(frame.size())
    {
    }

    //----------------------------------------------------------------------
    // Capacity
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr size_type size() const noexcept
    {
        return m_size;
    }

    [[nodiscard]]
    constexpr bool empty() const noexcept
    {
        return m_size == 0U;
    }

    //----------------------------------------------------------------------
    // Data
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr const uint8_t* data() const noexcept
    {
        return m_data;
    }

    //----------------------------------------------------------------------
    // Iterators
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr const_iterator begin() const noexcept
    {
        return m_data;
    }

    [[nodiscard]]
    constexpr const_iterator end() const noexcept
    {
        return m_data + m_size;
    }

    //----------------------------------------------------------------------
    // Element Access
    //----------------------------------------------------------------------

    [[nodiscard]]
    const uint8_t& operator[](size_type index) const noexcept
    {
        return m_data[index];
    }

    [[nodiscard]]
    Result<uint8_t> at(size_type index) const noexcept
    {
        if (index >= m_size)
        {
            return ErrorCode::BufferOverflow;
        }

        return m_data[index];
    }

    //----------------------------------------------------------------------
    // View Operations
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<FrameView> subView(
        size_type offset,
        size_type length) const noexcept
    {
        if (offset > m_size)
        {
            return ErrorCode::InvalidArgument;
        }

        if ((offset + length) > m_size)
        {
            return ErrorCode::BufferOverflow;
        }

        return FrameView(
            m_data + offset,
            length);
    }

    [[nodiscard]]
    Result<FrameView> subView(
        size_type offset) const noexcept
    {
        if (offset > m_size)
        {
            return ErrorCode::InvalidArgument;
        }

        return FrameView(
            m_data + offset,
            m_size - offset);
    }

    //----------------------------------------------------------------------
    // Copy
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<void> copyTo(
        void* destination,
        size_type destinationSize) const noexcept
    {
        if (destination == nullptr)
        {
            return ErrorCode::InvalidArgument;
        }

        if (destinationSize < m_size)
        {
            return ErrorCode::BufferTooSmall;
        }

        std::memcpy(destination, m_data, m_size);

        return {};
    }

    //----------------------------------------------------------------------
    // Utilities
    //----------------------------------------------------------------------

    void clear() noexcept
    {
        m_data = nullptr;
        m_size = 0;
    }

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return (m_data != nullptr) || (m_size == 0U);
    }

private:

    const uint8_t* m_data;
    size_type      m_size;
};

} // namespace LoRaMesh