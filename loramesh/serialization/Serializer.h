/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : Serializer.h
 *  Description : High-level object serializer.
 *
 ******************************************************************************/

#pragma once

#include <type_traits>

#include "../packet/Packet.h"
#include "../packet/PacketWriter.h"
#include "SerializationTraits.h"

namespace LoRaMesh
{

/**
 * @brief High-level serializer.
 *
 * Provides type-safe serialization of arbitrary objects
 * using SerializationTraits.
 *
 * @tparam Capacity Packet capacity.
 */
template<std::size_t Capacity = 255>
class Serializer
{
public:

    using PacketType = Packet<Capacity>;

    using WriterType = PacketWriter<Capacity>;

    using size_type = typename PacketType::size_type;

    //----------------------------------------------------------------------
    // Constructors
    //----------------------------------------------------------------------

    explicit Serializer(
        PacketType& packet)
        :
        m_writer(packet)
    {
    }

    explicit Serializer(
        WriterType& writer)
        :
        m_writer(writer)
    {
    }

    Serializer(const Serializer&) = delete;

    Serializer& operator=(
        const Serializer&) = delete;

    Serializer(
        Serializer&&) noexcept = default;

    Serializer& operator=(
        Serializer&&) noexcept = default;

    ~Serializer() = default;

    //----------------------------------------------------------------------
    // Status
    //----------------------------------------------------------------------

    [[nodiscard]]
    bool good() const noexcept
    {
        return m_error.success();
    }

    [[nodiscard]]
    bool failed() const noexcept
    {
        return !good();
    }

    [[nodiscard]]
    Error error() const noexcept
    {
        return m_error;
    }

    void clearError() noexcept
    {
       m_error = Error::ok();
    }

        //----------------------------------------------------------------------
    // Object Serialization
    //----------------------------------------------------------------------

    template<typename T>
    Serializer& write(
        const T& value)
    {
        if (failed())
        {
            return *this;
        }

        auto result =
            SerializationTraits<T>::serialize(
                m_writer,
                value);

        if (!result)
        {
            m_error = result.error();
        }

        return *this;
    }

    template<typename T>
    Serializer& writeObject(
        const T& value)
    {
        return write(value);
    }

    //----------------------------------------------------------------------
    // Array Serialization
    //----------------------------------------------------------------------

    template<typename T>
    Serializer& writeArray(
        const T* data,
        std::size_t count)
    {
        if (failed())
        {
            return *this;
        }

        if (data == nullptr)
        {
            m_error = Error::invalidArgument(ErrorDomain::Serialization);
            return *this;
        }

        for (std::size_t i = 0; i < count; ++i)
        {
            write(data[i]);

            if (failed())
            {
                break;
            }
        }

        return *this;
    }

    //----------------------------------------------------------------------
    // Iterator Range
    //----------------------------------------------------------------------

    template<typename Iterator>
    Serializer& writeRange(
        Iterator first,
        Iterator last)
    {
        if (failed())
        {
            return *this;
        }

        while (first != last)
        {
            write(*first);

            if (failed())
            {
                break;
            }

            ++first;
        }

        return *this;
    }

    //----------------------------------------------------------------------
    // String
    //----------------------------------------------------------------------

    Serializer& writeString(
        const char* str)
    {
        if (failed())
        {
            return *this;
        }

        auto result =
            m_writer.writeCString(str);

        if (!result)
        {
            m_error = result.error();
        }

        return *this;
    }

    //----------------------------------------------------------------------
    // Packet
    //----------------------------------------------------------------------

    Serializer& writePacket(
        const PacketType& packet)
    {
        if (failed())
        {
            return *this;
        }

        auto result =
            m_writer.writeBytes(
                packet.data(),
                packet.size());

        if (!result)
        {
            m_error = result.error();
        }

        return *this;
    }

    //----------------------------------------------------------------------
    // Raw Bytes
    //----------------------------------------------------------------------

    Serializer& writeBytes(
        const void* data,
        std::size_t length)
    {
        if (failed())
        {
            return *this;
        }

        auto result =
            m_writer.writeBytes(
                static_cast<const uint8_t*>(data),
                length);

        if (!result)
        {
            m_error = result.error();
        }

        return *this;
    }

        //----------------------------------------------------------------------
    // Stream Operators
    //----------------------------------------------------------------------

    template<typename T>
    Serializer& operator<<(
        const T& value)
    {
        return write(value);
    }

    //----------------------------------------------------------------------
    // State Management
    //----------------------------------------------------------------------

    void reset() noexcept
    {
        m_writer.reset();
        m_error = Error::ok();
    }

    void flush() noexcept
    {
        // Reserved for future transports (UART, BLE, TCP, etc.)
        // PacketWriter writes directly into the packet buffer.
    }

    //----------------------------------------------------------------------
    // Position Information
    //----------------------------------------------------------------------

    [[nodiscard]]
    size_type position() const noexcept
    {
        return m_writer.position();
    }

    [[nodiscard]]
    size_type size() const noexcept
    {
        return m_writer.position();
    }

    [[nodiscard]]
    size_type capacity() const noexcept
    {
        return m_writer.packet().capacity();
    }

    [[nodiscard]]
    size_type remaining() const noexcept
    {
        return capacity() - position();
    }

    [[nodiscard]]
    bool empty() const noexcept
    {
        return position() == 0;
    }

    [[nodiscard]]
    bool full() const noexcept
    {
        return remaining() == 0;
    }

    //----------------------------------------------------------------------
    // Packet Access
    //----------------------------------------------------------------------

    [[nodiscard]]
    PacketType& packet() noexcept
    {
        return m_writer.packet();
    }

    [[nodiscard]]
    const PacketType& packet() const noexcept
    {
        return m_writer.packet();
    }

    //----------------------------------------------------------------------
    // Writer Access
    //----------------------------------------------------------------------

    [[nodiscard]]
    WriterType& writer() noexcept
    {
        return m_writer;
    }

    [[nodiscard]]
    const WriterType& writer() const noexcept
    {
        return m_writer;
    }

    //----------------------------------------------------------------------
    // Conversion Operators
    //----------------------------------------------------------------------

    explicit operator bool() const noexcept
    {
        return good();
    }

    bool operator!() const noexcept
    {
        return failed();
    }

    private:

    //----------------------------------------------------------------------
    // Data Members
    //----------------------------------------------------------------------

    WriterType& m_writer;

    Error m_error { Error::ok() };

}; // class Serializer

//==============================================================================
// Convenience Aliases
//==============================================================================

using DefaultSerializer = Serializer<255>;

//==============================================================================
// Non-member swap
//==============================================================================

template<std::size_t Capacity>
inline void swap(
    Serializer<Capacity>& lhs,
    Serializer<Capacity>& rhs) noexcept
{
    using std::swap;

    swap(lhs.m_error, rhs.m_error);
}

//==============================================================================
// Compile-Time Validation
//==============================================================================

static_assert(
    std::is_move_constructible_v<
        Serializer<255>>,
    "Serializer must be move constructible.");

static_assert(
    !std::is_copy_constructible_v<
        Serializer<255>>,
    "Serializer must not be copyable.");

static_assert(
    std::is_nothrow_destructible_v<
        Serializer<255>>,
    "Serializer destructor must not throw.");

static_assert(
    std::is_same_v<
        typename Serializer<255>::PacketType,
        Packet<255>>,
    "Unexpected PacketType.");

static_assert(
    std::is_same_v<
        typename Serializer<255>::WriterType,
        PacketWriter<255>>,
    "Unexpected WriterType.");

} // namespace LoRaMesh