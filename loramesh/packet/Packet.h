/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : Packet.h
 *  Description : Fixed-size packet container.
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <algorithm>
#include <cstddef>
#include <cstdint>

#include "../utils/Compiler.h"
#include "../utils/Error.h"
#include "../utils/Result.h"

namespace LoRaMesh
{

/**
 * @brief Fixed-size packet container.
 *
 * Packet owns a contiguous byte buffer.
 *
 * Features
 * --------
 * • No heap allocation
 * • Fixed capacity
 * • Constant-time size()
 * • STL compatible iterators
 * • Safe append operations
 * • Zero-copy data access
 *
 * Packet contains only storage.
 *
 * Serialization is handled by PacketWriter.
 *
 * Parsing is handled by PacketReader.
 *
 * CRC is handled by CRC16/CRC32.
 *
 * Networking is handled by NetworkPacket.
 *
 * @tparam Capacity Maximum packet size.
 */
template<std::size_t Capacity>
class Packet
{
public:

    using value_type      = uint8_t;
    using size_type       = std::size_t;

    using iterator        = uint8_t*;
    using const_iterator  = const uint8_t*;

    static constexpr size_type MaxCapacity = Capacity;

    //----------------------------------------------------------------------
    // Constructors
    //----------------------------------------------------------------------

    constexpr Packet() noexcept
        :
        m_size(0)
    {
    }

    Packet(const uint8_t* data,
           size_type length)
    {
        assign(data, length);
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
    constexpr size_type capacity() const noexcept
    {
        return Capacity;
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

    [[nodiscard]]
    constexpr size_type remaining() const noexcept
    {
        return Capacity - m_size;
    }

    //----------------------------------------------------------------------
    // Data Access
    //----------------------------------------------------------------------

    [[nodiscard]]
    uint8_t* data() noexcept
    {
        return m_buffer.data();
    }

    [[nodiscard]]
    const uint8_t* data() const noexcept
    {
        return m_buffer.data();
    }

    [[nodiscard]]
    uint8_t& operator[](size_type index) noexcept
    {
        return m_buffer[index];
    }

    [[nodiscard]]
    const uint8_t& operator[](size_type index) const noexcept
    {
        return m_buffer[index];
    }

    //----------------------------------------------------------------------
    // Iterators
    //----------------------------------------------------------------------

    iterator begin() noexcept
    {
        return m_buffer.data();
    }

    iterator end() noexcept
    {
        return m_buffer.data() + m_size;
    }

    const_iterator begin() const noexcept
    {
        return m_buffer.data();
    }

    const_iterator end() const noexcept
    {
        return m_buffer.data() + m_size;
    }

    const_iterator cbegin() const noexcept
    {
        return begin();
    }

    const_iterator cend() const noexcept
    {
        return end();
    }

    //----------------------------------------------------------------------
    // Modifiers
    //----------------------------------------------------------------------

    void clear() noexcept
    {
        m_size = 0;
    }

        /**
     * @brief Resize packet.
     *
     * Newly created bytes are not initialized.
     *
     * @param newSize New packet size.
     *
     * @return Success or BufferOverflow.
     */
    [[nodiscard]]
    Result<void> resize(size_type newSize) noexcept
    {
        if (newSize > Capacity)
        {
            return ErrorCode::BufferOverflow;
        }

        m_size = newSize;
        return {};
    }

    /**
     * @brief Assign data to packet.
     *
     * Existing contents are replaced.
     */
    [[nodiscard]]
    Result<void> assign(const uint8_t* data,
                        size_type length) noexcept
    {
        if (length > Capacity)
        {
            return ErrorCode::BufferOverflow;
        }

        if (length > 0U && data == nullptr)
        {
            return ErrorCode::InvalidArgument;
        }

        std::copy_n(data, length, m_buffer.data());

        m_size = length;

        return {};
    }

    /**
     * @brief Fill packet with constant value.
     */
    void fill(uint8_t value) noexcept
    {
        std::fill_n(m_buffer.begin(), m_size, value);
    }

    /**
     * @brief Reserve packet space.
     *
     * For fixed-capacity packets this only validates
     * that the requested capacity is available.
     */
    [[nodiscard]]
    constexpr Result<void> reserve(size_type requested) noexcept
    {
        if (requested > Capacity)
        {
            return ErrorCode::BufferOverflow;
        }

        return {};
    }

    /**
     * @brief Append one byte.
     */
    [[nodiscard]]
    Result<void> pushBack(uint8_t value) noexcept
    {
        if (m_size >= Capacity)
        {
            return ErrorCode::BufferOverflow;
        }

        m_buffer[m_size++] = value;

        return {};
    }

    /**
     * @brief Remove last byte.
     */
    [[nodiscard]]
    Result<void> popBack() noexcept
    {
        if (m_size == 0)
        {
            return ErrorCode::BufferUnderflow;
        }

        --m_size;

        return {};
    }

    /**
     * @brief Append raw buffer.
     */
    [[nodiscard]]
    Result<void> append(const void* data,
                        size_type length) noexcept
    {
        if (length == 0U)
        {
            return {};
        }

        if (data == nullptr)
        {
            return ErrorCode::InvalidArgument;
        }

        if ((m_size + length) > Capacity)
        {
            return ErrorCode::BufferOverflow;
        }

        std::copy_n(
            static_cast<const uint8_t*>(data),
            length,
            m_buffer.data() + m_size);

        m_size += length;

        return {};
    }

    /**
     * @brief Append another packet.
     */
    template<std::size_t OtherCapacity>
    [[nodiscard]]
    Result<void> append(
        const Packet<OtherCapacity>& other) noexcept
    {
        return append(other.data(), other.size());
    }

    /**
     * @brief Append STL container.
     */
    template<typename Container>
    [[nodiscard]]
    Result<void> append(const Container& container) noexcept
    {
        return append(container.data(),
                      container.size());
    }

    /**
     * @brief Copy packet into external buffer.
     */
    [[nodiscard]]
    Result<void> copyTo(void* destination,
                        size_type bufferSize) const noexcept
    {
        if (destination == nullptr)
        {
            return ErrorCode::InvalidArgument;
        }

        if (bufferSize < m_size)
        {
            return ErrorCode::BufferTooSmall;
        }

        std::copy_n(
            m_buffer.data(),
            m_size,
            static_cast<uint8_t*>(destination));

        return {};
    }

    /**
     * @brief Swap packets.
     */
    void swap(Packet& other) noexcept
    {
        using std::swap;

        swap(m_buffer, other.m_buffer);
        swap(m_size, other.m_size);
    }

        //----------------------------------------------------------------------
    // Element Access
    //----------------------------------------------------------------------

    [[nodiscard]]
    uint8_t& front() noexcept
    {
        return m_buffer[0];
    }

    [[nodiscard]]
    const uint8_t& front() const noexcept
    {
        return m_buffer[0];
    }

    [[nodiscard]]
    uint8_t& back() noexcept
    {
        return m_buffer[m_size - 1];
    }

    [[nodiscard]]
    const uint8_t& back() const noexcept
    {
        return m_buffer[m_size - 1];
    }

    //----------------------------------------------------------------------
    // Insert
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<void> insert(size_type position,
                        uint8_t value) noexcept
    {
        if (position > m_size)
        {
            return ErrorCode::InvalidArgument;
        }

        if (m_size >= Capacity)
        {
            return ErrorCode::BufferOverflow;
        }

        std::move_backward(
            m_buffer.begin() + position,
            m_buffer.begin() + m_size,
            m_buffer.begin() + m_size + 1);

        m_buffer[position] = value;

        ++m_size;

        return {};
    }

    //----------------------------------------------------------------------
    // Erase
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<void> erase(size_type position) noexcept
    {
        if (position >= m_size)
        {
            return ErrorCode::InvalidArgument;
        }

        std::move(
            m_buffer.begin() + position + 1,
            m_buffer.begin() + m_size,
            m_buffer.begin() + position);

        --m_size;

        return {};
    }

    //----------------------------------------------------------------------
    // Replace
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<void> replace(size_type position,
                         uint8_t value) noexcept
    {
        if (position >= m_size)
        {
            return ErrorCode::InvalidArgument;
        }

        m_buffer[position] = value;

        return {};
    }

    //----------------------------------------------------------------------
    // Search
    //----------------------------------------------------------------------

    [[nodiscard]]
    bool contains(uint8_t value) const noexcept
    {
        return std::find(begin(), end(), value) != end();
    }

    [[nodiscard]]
    int find(uint8_t value) const noexcept
    {
        auto it = std::find(begin(), end(), value);

        if (it == end())
        {
            return -1;
        }

        return static_cast<int>(
            std::distance(begin(), it));
    }

    //----------------------------------------------------------------------
    // Compare
    //----------------------------------------------------------------------

    [[nodiscard]]
    bool equals(const Packet& other) const noexcept
    {
        return (*this == other);
    }

    [[nodiscard]]
    int compare(const Packet& other) const noexcept
    {
        const auto result =
            std::memcmp(data(),
                        other.data(),
                        std::min(m_size, other.m_size));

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
    bool startsWith(const void* buffer,
                    size_type length) const noexcept
    {
        if (length > m_size)
        {
            return false;
        }

        return std::memcmp(
            data(),
            buffer,
            length) == 0;
    }

    //----------------------------------------------------------------------
    // Suffix
    //----------------------------------------------------------------------

    [[nodiscard]]
    bool endsWith(const void* buffer,
                  size_type length) const noexcept
    {
        if (length > m_size)
        {
            return false;
        }

        return std::memcmp(
            data() + m_size - length,
            buffer,
            length) == 0;
    }

    //----------------------------------------------------------------------
    // Reverse
    //----------------------------------------------------------------------

    void reverse() noexcept
    {
        std::reverse(begin(), end());
    }

    //----------------------------------------------------------------------
    // Comparison Operators
    //----------------------------------------------------------------------

    [[nodiscard]]
    bool operator==(const Packet& other) const noexcept
    {
        return compare(other) == 0;
    }

    [[nodiscard]]
    bool operator!=(const Packet& other) const noexcept
    {
        return compare(other) != 0;
    }

    [[nodiscard]]
    bool operator<(const Packet& other) const noexcept
    {
        return compare(other) < 0;
    }

    [[nodiscard]]
    bool operator<=(const Packet& other) const noexcept
    {
        return compare(other) <= 0;
    }

    [[nodiscard]]
    bool operator>(const Packet& other) const noexcept
    {
        return compare(other) > 0;
    }

    [[nodiscard]]
    bool operator>=(const Packet& other) const noexcept
    {
        return compare(other) >= 0;
    }

        //----------------------------------------------------------------------
    // Utilities
    //----------------------------------------------------------------------

    /**
     * @brief Truncate packet.
     *
     * If newSize is larger than current size,
     * nothing happens.
     */
    void truncate(size_type newSize) noexcept
    {
        if (newSize < m_size)
        {
            m_size = newSize;
        }
    }

    /**
     * @brief Returns true if packet has exactly the specified size.
     */
    [[nodiscard]]
    constexpr bool hasSize(size_type length) const noexcept
    {
        return m_size == length;
    }

    /**
     * @brief Zero entire packet buffer.
     *
     * Capacity remains unchanged.
     * Packet becomes empty.
     */
    void reset() noexcept
    {
        std::fill(
            m_buffer.begin(),
            m_buffer.end(),
            uint8_t{0});

        m_size = 0;
    }

    /**
     * @brief Returns maximum packet capacity.
     */
    [[nodiscard]]
    static constexpr size_type maxSize() noexcept
    {
        return Capacity;
    }

    /**
     * @brief Exchanges contents.
     */
    friend void swap(Packet& lhs,
                     Packet& rhs) noexcept
    {
        lhs.swap(rhs);
    }

private:

    //----------------------------------------------------------------------
    // Data Members
    //----------------------------------------------------------------------

    std::array<uint8_t, Capacity> m_buffer{};

    size_type m_size{0};

};

/******************************************************************************
 *
 * Packet Aliases
 *
 ******************************************************************************/

/**
 * @brief Default SDK packet.
 *
 * This size is suitable for most LoRa applications.
 *
 * Actual payload limitations are determined by
 * the transport implementation.
 */
using DefaultPacket = Packet<255>;

/**
 * @brief Small packet.
 */
using SmallPacket = Packet<64>;

/**
 * @brief Medium packet.
 */
using MediumPacket = Packet<128>;

/**
 * @brief Large packet.
 */
using LargePacket = Packet<512>;

/******************************************************************************
 *
 * Compile-Time Validation
 *
 ******************************************************************************/

static_assert(
    std::is_standard_layout<DefaultPacket>::value,
    "Packet must use standard layout.");

static_assert(
    std::is_nothrow_move_constructible<DefaultPacket>::value,
    "Packet must be movable.");

static_assert(
    std::is_nothrow_move_assignable<DefaultPacket>::value,
    "Packet must be move assignable.");

static_assert(
    std::is_copy_constructible<DefaultPacket>::value,
    "Packet must be copy constructible.");

static_assert(
    std::is_copy_assignable<DefaultPacket>::value,
    "Packet must be copy assignable.");

static_assert(
    sizeof(Packet<255>) >= 255,
    "Packet size validation failed.");

} // namespace LoRaMesh