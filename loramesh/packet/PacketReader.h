/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : PacketReader.h
 *  Description : Binary packet deserializer.
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>

#include "Packet.h"
#include "PacketView.h"

#include "../utils/Error.h"
#include "../utils/Result.h"

namespace LoRaMesh
{

template<typename T>
struct SerializationTraits;

/**
 * @brief Sequential binary packet reader.
 *
 * PacketReader provides safe sequential extraction of
 * binary values from a PacketView.
 *
 * Features
 * --------
 * • Zero-copy
 * • Bounds checked
 * • No heap allocation
 * • No exceptions
 * • Endian aware
 * • SerializationTraits support
 *
 * Example
 * -------
 *
 * PacketView view(packet);
 *
 * PacketReader reader(view);
 *
 * auto id = reader.read<uint16_t>();
 *
 * auto temp = reader.read<float>();
 *
 */
class PacketReader
{
public:

    using size_type = std::size_t;

    //----------------------------------------------------------------------
    // Constructors
    //----------------------------------------------------------------------

    constexpr PacketReader() noexcept
        :
        m_view(),
        m_position(0)
    {
    }

    explicit PacketReader(
        const PacketView& view) noexcept
        :
        m_view(view),
        m_position(0)
    {
    }

    template<std::size_t Capacity>
    explicit PacketReader(
        const Packet<Capacity>& packet) noexcept
        :
        m_view(packet),
        m_position(0)
    {
    }

    //----------------------------------------------------------------------
    // Status
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr size_type size() const noexcept
    {
        return m_view.size();
    }

    [[nodiscard]]
    constexpr size_type position() const noexcept
    {
        return m_position;
    }

    [[nodiscard]]
    constexpr size_type remaining() const noexcept
    {
        return size() - m_position;
    }

    [[nodiscard]]
    constexpr bool empty() const noexcept
    {
        return remaining() == 0;
    }

    [[nodiscard]]
    constexpr bool eof() const noexcept
    {
        return m_position >= size();
    }

    //----------------------------------------------------------------------
    // Reset
    //----------------------------------------------------------------------

    void reset() noexcept
    {
        m_position = 0;
    }

    //----------------------------------------------------------------------
    // Position
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<void> seek(
        size_type position) noexcept
    {
        if (position > size())
        {
            return ErrorCode::InvalidArgument;
        }

        m_position = position;

        return {};
    }

    [[nodiscard]]
    Result<void> skip(
        size_type count) noexcept
    {
        return seek(
            m_position + count);
    }

    //----------------------------------------------------------------------
    // View
    //----------------------------------------------------------------------

    [[nodiscard]]
    const PacketView& view() const noexcept
    {
        return m_view;
    }

    //----------------------------------------------------------------------
    // Raw Read
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<void> readBytes(
        void* destination,
        size_type length) noexcept
    {
        if (destination == nullptr)
        {
            return ErrorCode::InvalidArgument;
        }

        if (remaining() < length)
        {
            return ErrorCode::BufferUnderflow;
        }

        std::memcpy(
            destination,
            m_view.data() + m_position,
            length);

        m_position += length;

        return {};
    }

    //----------------------------------------------------------------------
    // Generic POD Read
    //----------------------------------------------------------------------

    template<typename T>
    [[nodiscard]]
    Result<T> read() noexcept
    {
        static_assert(
            std::is_trivially_copyable<T>::value,
            "Type must be trivially copyable.");

        T value{};

        auto result =
            readBytes(
                &value,
                sizeof(T));

        if (!result)
        {
            return result.error();
        }

        return value;
    }

    //----------------------------------------------------------------------
    // Byte Read
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<uint8_t> readByte() noexcept
    {
        auto value = read<uint8_t>();

        if (!value)
        {
            return value.error();
        }

        return value.value();
    }

    //----------------------------------------------------------------------
    // Peek
    //----------------------------------------------------------------------

    template<typename T>
    [[nodiscard]]
    Result<T> peek() noexcept
    {
        const auto savedPosition = m_position;

        auto result = read<T>();

        m_position = savedPosition;

        return result;
    }

        //----------------------------------------------------------------------
    // Little Endian Read
    //----------------------------------------------------------------------

    template<typename T>
    [[nodiscard]]
    Result<T> readLE() noexcept
    {
        static_assert(
            std::is_integral<T>::value ||
            std::is_enum<T>::value,
            "readLE() supports only integral and enum types.");

        using UnsignedT = std::make_unsigned_t<T>;

        if (remaining() < sizeof(T))
        {
            return ErrorCode::BufferUnderflow;
        }

        UnsignedT value = 0;

        for (size_type i = 0; i < sizeof(T); ++i)
        {
            value |=
                static_cast<UnsignedT>(
                    static_cast<UnsignedT>(
                        m_view[m_position++])
                    << (8U * i));
        }

        return static_cast<T>(value);
    }

    //----------------------------------------------------------------------
    // Big Endian Read
    //----------------------------------------------------------------------

    template<typename T>
    [[nodiscard]]
    Result<T> readBE() noexcept
    {
        static_assert(
            std::is_integral<T>::value ||
            std::is_enum<T>::value,
            "readBE() supports only integral and enum types.");

        using UnsignedT = std::make_unsigned_t<T>;

        if (remaining() < sizeof(T))
        {
            return ErrorCode::BufferUnderflow;
        }

        UnsignedT value = 0;

        for (size_type i = 0; i < sizeof(T); ++i)
        {
            value <<= 8;

            value |= static_cast<UnsignedT>(
                m_view[m_position++]);
        }

        return static_cast<T>(value);
    }

    //----------------------------------------------------------------------
    // Boolean
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<bool> readBool() noexcept
    {
        auto value = readByte();

        if (!value)
        {
            return value.error();
        }

        return value.value() != 0;
    }

    //----------------------------------------------------------------------
    // Character
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<char> readChar() noexcept
    {
        auto value = readByte();

        if (!value)
        {
            return value.error();
        }

        return static_cast<char>(
            value.value());
    }

    //----------------------------------------------------------------------
    // Enum
    //----------------------------------------------------------------------

    template<typename Enum>
    [[nodiscard]]
    Result<Enum> readEnum() noexcept
    {
        static_assert(
            std::is_enum<Enum>::value,
            "Type must be enum.");

        using Underlying =
            typename std::underlying_type<Enum>::type;

        auto value =
            readLE<Underlying>();

        if (!value)
        {
            return value.error();
        }

        return static_cast<Enum>(
            value.value());
    }

    //----------------------------------------------------------------------
    // Float
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<float> readFloat() noexcept
    {
        static_assert(
            sizeof(float) == 4,
            "Unexpected float size.");

        return read<float>();
    }

    //----------------------------------------------------------------------
    // Double
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<double> readDouble() noexcept
    {
        static_assert(
            sizeof(double) == 8,
            "Unexpected double size.");

        return read<double>();
    }

    //----------------------------------------------------------------------
    // Fixed Array
    //----------------------------------------------------------------------

    template<typename T,
             std::size_t N>
    [[nodiscard]]
    Result<std::array<T, N>> readArray() noexcept
    {
        std::array<T, N> value{};

        auto result =
            readBytes(
                value.data(),
                sizeof(T) * N);

        if (!result)
        {
            return result.error();
        }

        return value;
    }

    //----------------------------------------------------------------------
    // PacketView
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<PacketView> readView(
        size_type length) noexcept
    {
        if (remaining() < length)
        {
            return ErrorCode::BufferUnderflow;
        }

        PacketView view(
            m_view.data() + m_position,
            length);

        m_position += length;

        return view;
    }

        //----------------------------------------------------------------------
    // String Read
    //----------------------------------------------------------------------

    /**
     * @brief Read a fixed-length string as a PacketView.
     *
     * No memory is allocated or copied.
     */
    [[nodiscard]]
    Result<PacketView> readString(
        size_type length) noexcept
    {
        return readView(length);
    }

    /**
     * @brief Read a null-terminated C string.
     *
     * Returns a PacketView that excludes the terminating '\0'.
     */
    [[nodiscard]]
    Result<PacketView> readCString() noexcept
    {
        const size_type start = m_position;

        while (m_position < size())
        {
            if (m_view[m_position] == '\0')
            {
                PacketView result(
                    m_view.data() + start,
                    m_position - start);

                ++m_position;   // consume '\0'

                return result;
            }

            ++m_position;
        }

        return ErrorCode::BufferUnderflow;
    }

    //----------------------------------------------------------------------
    // Remaining Data
    //----------------------------------------------------------------------

    /**
     * @brief Returns remaining unread bytes.
     */
    [[nodiscard]]
    Result<PacketView> readRemaining() noexcept
    {
        return readView(
            remaining());
    }

    //----------------------------------------------------------------------
    // SerializationTraits
    //----------------------------------------------------------------------

    template<typename T>
    [[nodiscard]]
    Result<T> readObject() noexcept
    {
        return SerializationTraits<T>::deserialize(
            *this);
    }

    //----------------------------------------------------------------------
    // Reader State
    //----------------------------------------------------------------------

    /**
     * @brief Returns true if count bytes are available.
     */
    [[nodiscard]]
    constexpr bool canRead(
        size_type count = 1U) const noexcept
    {
        return remaining() >= count;
    }

    /**
     * @brief Returns true if all bytes have been consumed.
     */
    [[nodiscard]]
    constexpr bool isComplete() const noexcept
    {
        return remaining() == 0;
    }

    /**
     * @brief Move reader back to beginning.
     */
    void rewind() noexcept
    {
        m_position = 0;
    }

    /**
     * @brief Advance without reading.
     */
    [[nodiscard]]
    Result<void> advance(
        size_type count) noexcept
    {
        return skip(count);
    }

    //----------------------------------------------------------------------
    // Stream Operators
    //----------------------------------------------------------------------

    template<typename T>
    PacketReader& operator>>(T& value)
    {
        auto result = read<T>();

        if (result)
        {
            value = result.value();
        }

        return *this;
    }

    template<typename Enum>
    PacketReader& readEnumTo(Enum& value)
    {
        auto result = readEnum<Enum>();

        if (result)
        {
            value = result.value();
        }

        return *this;
    }

    //----------------------------------------------------------------------
    // PacketView Access
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<PacketView> peekView(
        size_type length) const noexcept
    {
        if (remaining() < length)
        {
            return ErrorCode::BufferUnderflow;
        }

        return PacketView(
            m_view.data() + m_position,
            length);
    }

        //----------------------------------------------------------------------
    // Packet Access
    //----------------------------------------------------------------------

    /**
     * @brief Returns underlying packet view.
     */
    [[nodiscard]]
    constexpr const PacketView& packet() const noexcept
    {
        return m_view;
    }

    /**
     * @brief Returns current read pointer.
     */
    [[nodiscard]]
    constexpr const uint8_t* current() const noexcept
    {
        return m_view.data() + m_position;
    }

    /**
     * @brief Returns true if reader is positioned at beginning.
     */
    [[nodiscard]]
    constexpr bool atBeginning() const noexcept
    {
        return m_position == 0;
    }

    /**
     * @brief Returns current offset.
     */
    [[nodiscard]]
    constexpr size_type offset() const noexcept
    {
        return m_position;
    }

    /**
     * @brief Swap readers.
     */
    void swap(PacketReader& other) noexcept
    {
        using std::swap;

        swap(m_view, other.m_view);
        swap(m_position, other.m_position);
    }

    friend void swap(PacketReader& lhs,
                     PacketReader& rhs) noexcept
    {
        lhs.swap(rhs);
    }

private:

    //----------------------------------------------------------------------
    // Data Members
    //----------------------------------------------------------------------

    PacketView m_view;

    size_type m_position;

}; // class PacketReader

/******************************************************************************
 *
 * Convenience Aliases
 *
 ******************************************************************************/

using DefaultPacketReader = PacketReader;
using PacketDeserializer  = PacketReader;

/******************************************************************************
 *
 * Compile-Time Validation
 *
 ******************************************************************************/

static_assert(
    std::is_standard_layout<PacketReader>::value,
    "PacketReader must use standard layout.");

static_assert(
    std::is_trivially_destructible<PacketReader>::value,
    "PacketReader must be trivially destructible.");

static_assert(
    std::is_nothrow_move_constructible<PacketReader>::value,
    "PacketReader must be noexcept movable.");

static_assert(
    sizeof(PacketReader) ==
        sizeof(PacketView) + sizeof(std::size_t),
    "Unexpected PacketReader size.");

} // namespace LoRaMesh