/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : PacketView.h
 *  Description : Non-owning immutable packet view.
 *
 ******************************************************************************/

#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "../utils/Error.h"
#include "../utils/Result.h"

namespace LoRaMesh
{

template<std::size_t Capacity>
class Packet;

/**
 * @brief Immutable non-owning packet view.
 *
 * PacketView never allocates memory.
 * PacketView never owns memory.
 *
 * The lifetime of the underlying buffer must exceed
 * the lifetime of PacketView.
 *
 * Typical usage:
 *
 * Packet<255> packet;
 *
 * PacketView view(packet);
 *
 * PacketReader reader(view);
 */
class PacketView
{
public:

    using value_type = uint8_t;
    using size_type = std::size_t;

    using iterator = const uint8_t*;
    using const_iterator = const uint8_t*;

    //----------------------------------------------------------------------
    // Constructors
    //----------------------------------------------------------------------

    constexpr PacketView() noexcept
        :
        m_data(nullptr),
        m_size(0)
    {
    }

    constexpr PacketView(
        const void* data,
        size_type length) noexcept
        :
        m_data(static_cast<const uint8_t*>(data)),
        m_size(length)
    {
    }

    template<std::size_t Capacity>
    PacketView(const Packet<Capacity>& packet) noexcept
        :
        m_data(packet.data()),
        m_size(packet.size())
    {
    }

    template<std::size_t N>
    constexpr PacketView(
        const uint8_t (&buffer)[N]) noexcept
        :
        m_data(buffer),
        m_size(N)
    {
    }

    template<std::size_t N>
    constexpr PacketView(
        const std::array<uint8_t, N>& buffer) noexcept
        :
        m_data(buffer.data()),
        m_size(buffer.size())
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
        return m_size == 0;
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
    // Iterator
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

    [[nodiscard]]
    constexpr const_iterator cbegin() const noexcept
    {
        return begin();
    }

    [[nodiscard]]
    constexpr const_iterator cend() const noexcept
    {
        return end();
    }

    //----------------------------------------------------------------------
    // Element Access
    //----------------------------------------------------------------------

    [[nodiscard]]
    const uint8_t& operator[](
        size_type index) const noexcept
    {
        return m_data[index];
    }

    [[nodiscard]]
    Result<uint8_t> at(
        size_type index) const noexcept
    {
        if (index >= m_size)
        {
            return ErrorCode::BufferOverflow;
        }

        return m_data[index];
    }

    [[nodiscard]]
    const uint8_t& front() const noexcept
    {
        return m_data[0];
    }

    [[nodiscard]]
    const uint8_t& back() const noexcept
    {
        return m_data[m_size - 1];
    }

        //----------------------------------------------------------------------
    // View Operations
    //----------------------------------------------------------------------

    /**
     * @brief Create a sub-view without copying.
     */
    [[nodiscard]]
    Result<PacketView> subView(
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

        return PacketView(
            m_data + offset,
            length);
    }

    /**
     * @brief Create a view from offset to end.
     */
    [[nodiscard]]
    Result<PacketView> subView(
        size_type offset) const noexcept
    {
        if (offset > m_size)
        {
            return ErrorCode::InvalidArgument;
        }

        return PacketView(
            m_data + offset,
            m_size - offset);
    }

    //----------------------------------------------------------------------
    // Comparison
    //----------------------------------------------------------------------

    [[nodiscard]]
    bool equals(
        const PacketView& other) const noexcept
    {
        return (*this == other);
    }

    [[nodiscard]]
    int compare(
        const PacketView& other) const noexcept
    {
        const size_type count =
            std::min(m_size, other.m_size);

        const int result =
            std::memcmp(
                m_data,
                other.m_data,
                count);

        if (result != 0)
        {
            return result;
        }

        if (m_size < other.m_size)
        {
            return -1;
        }

        if (m_size > other.m_size)
        {
            return 1;
        }

        return 0;
    }

    //----------------------------------------------------------------------
    // Prefix
    //----------------------------------------------------------------------

    [[nodiscard]]
    bool startsWith(
        const void* buffer,
        size_type length) const noexcept
    {
        if (length > m_size)
        {
            return false;
        }

        return std::memcmp(
            m_data,
            buffer,
            length) == 0;
    }

    [[nodiscard]]
    bool startsWith(
        const PacketView& other) const noexcept
    {
        return startsWith(
            other.data(),
            other.size());
    }

    //----------------------------------------------------------------------
    // Suffix
    //----------------------------------------------------------------------

    [[nodiscard]]
    bool endsWith(
        const void* buffer,
        size_type length) const noexcept
    {
        if (length > m_size)
        {
            return false;
        }

        return std::memcmp(
            m_data + m_size - length,
            buffer,
            length) == 0;
    }

    [[nodiscard]]
    bool endsWith(
        const PacketView& other) const noexcept
    {
        return endsWith(
            other.data(),
            other.size());
    }

    //----------------------------------------------------------------------
    // Search
    //----------------------------------------------------------------------

    [[nodiscard]]
    bool contains(
        uint8_t value) const noexcept
    {
        return std::find(
            begin(),
            end(),
            value) != end();
    }

    [[nodiscard]]
    int find(
        uint8_t value) const noexcept
    {
        auto it =
            std::find(
                begin(),
                end(),
                value);

        if (it == end())
        {
            return -1;
        }

        return static_cast<int>(
            std::distance(
                begin(),
                it));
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

        std::memcpy(
            destination,
            m_data,
            m_size);

        return {};
    }

    //----------------------------------------------------------------------
    // Operators
    //----------------------------------------------------------------------

    [[nodiscard]]
    bool operator==(
        const PacketView& other) const noexcept
    {
        return compare(other) == 0;
    }

    [[nodiscard]]
    bool operator!=(
        const PacketView& other) const noexcept
    {
        return compare(other) != 0;
    }

    [[nodiscard]]
    bool operator<(
        const PacketView& other) const noexcept
    {
        return compare(other) < 0;
    }

    [[nodiscard]]
    bool operator<=(
        const PacketView& other) const noexcept
    {
        return compare(other) <= 0;
    }

    [[nodiscard]]
    bool operator>(
        const PacketView& other) const noexcept
    {
        return compare(other) > 0;
    }

    [[nodiscard]]
    bool operator>=(
        const PacketView& other) const noexcept
    {
        return compare(other) >= 0;
    }

        //----------------------------------------------------------------------
    // View Manipulation
    //----------------------------------------------------------------------

    /**
     * @brief Remove bytes from the beginning of the view.
     *
     * No memory is copied.
     */
    [[nodiscard]]
    Result<void> removePrefix(size_type count) noexcept
    {
        if (count > m_size)
        {
            return ErrorCode::BufferOverflow;
        }

        m_data += count;
        m_size -= count;

        return {};
    }

    /**
     * @brief Remove bytes from the end of the view.
     *
     * No memory is copied.
     */
    [[nodiscard]]
    Result<void> removeSuffix(size_type count) noexcept
    {
        if (count > m_size)
        {
            return ErrorCode::BufferOverflow;
        }

        m_size -= count;

        return {};
    }

    /**
     * @brief Reset view to empty.
     */
    void clear() noexcept
    {
        m_data = nullptr;
        m_size = 0;
    }

    /**
     * @brief Alias for clear().
     */
    void reset() noexcept
    {
        clear();
    }

    /**
     * @brief Returns true if the view references valid memory.
     */
    [[nodiscard]]
    constexpr bool isValid() const noexcept
    {
        return (m_data != nullptr) || (m_size == 0);
    }

    /**
     * @brief Swap two packet views.
     */
    void swap(PacketView& other) noexcept
    {
        using std::swap;

        swap(m_data, other.m_data);
        swap(m_size, other.m_size);
    }

    friend void swap(PacketView& lhs,
                     PacketView& rhs) noexcept
    {
        lhs.swap(rhs);
    }

private:

    //----------------------------------------------------------------------
    // Data Members
    //----------------------------------------------------------------------

    const uint8_t* m_data;

    size_type m_size;

};

/******************************************************************************
 *
 * Compile-Time Validation
 *
 ******************************************************************************/

static_assert(
    std::is_standard_layout<PacketView>::value,
    "PacketView must be standard layout.");

static_assert(
    sizeof(PacketView) ==
        sizeof(void*) + sizeof(std::size_t),
    "PacketView should only contain pointer and size.");

static_assert(
    std::is_trivially_copyable<PacketView>::value,
    "PacketView should be trivially copyable.");

} // namespace LoRaMesh