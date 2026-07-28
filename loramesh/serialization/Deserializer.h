/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : Deserializer.h
 *  Description : High-level object deserializer.
 *
 ******************************************************************************/

#pragma once

#include <type_traits>

#include "../packet/Packet.h"
#include "../packet/PacketReader.h"
#include "SerializationTraits.h"

namespace LoRaMesh
{

/**
 * @brief High-level object deserializer.
 *
 * Reads strongly typed objects from a packet using
 * SerializationTraits.
 *
 * @tparam Capacity Packet capacity.
 */
template<std::size_t Capacity = 255>
class Deserializer
{
public:

    using PacketType = Packet<Capacity>;

    using ReaderType = PacketReader;

    using size_type = typename PacketType::size_type;

    //----------------------------------------------------------------------
    // Constructors
    //----------------------------------------------------------------------

    explicit Deserializer(
        const PacketType& packet)
        :
        m_reader(packet)
    {
    }

    explicit Deserializer(
        const PacketView& view)
        :
        m_reader(view)
    {
    }

    explicit Deserializer(
        ReaderType& reader)
        :
        m_reader(reader)
    {
    }

    Deserializer(const Deserializer&) = delete;

    Deserializer& operator=(
        const Deserializer&) = delete;

    Deserializer(
        Deserializer&&) noexcept = default;

    Deserializer& operator=(
        Deserializer&&) noexcept = default;

    ~Deserializer() = default;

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
    // Reader Information
    //----------------------------------------------------------------------

    [[nodiscard]]
    size_type position() const noexcept
    {
        return m_reader.position();
    }

    [[nodiscard]]
    size_type remaining() const noexcept
    {
        return m_reader.remaining();
    }

    [[nodiscard]]
    bool eof() const noexcept
    {
        return m_reader.eof();
    }

    [[nodiscard]]
    bool empty() const noexcept
    {
        return m_reader.empty();
    }

        //----------------------------------------------------------------------
    // Object Deserialization
    //----------------------------------------------------------------------

    template<typename T>
    Deserializer& read(
        T& value)
    {
        if (failed())
        {
            return *this;
        }

        auto result =
            SerializationTraits<T>::deserialize(
                m_reader);

        if (!result)
        {
            m_error = result.error();
            return *this;
        }

        value = std::move(result.value());

        return *this;
    }

    template<typename T>
    Deserializer& readObject(
        T& value)
    {
        return read(value);
    }

    //----------------------------------------------------------------------
    // Array Deserialization
    //----------------------------------------------------------------------

    template<typename T>
    Deserializer& readArray(
        T* data,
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
            read(data[i]);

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
    Deserializer& readRange(
        Iterator first,
        Iterator last)
    {
        if (failed())
        {
            return *this;
        }

        while (first != last)
        {
            read(*first);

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

    Deserializer& readString(
        char* buffer,
        std::size_t bufferSize)
    {
        if (failed())
        {
            return *this;
        }

        auto result =
            m_reader.readCString(
                buffer,
                bufferSize);

        if (!result)
        {
            m_error = result.error();
        }

        return *this;
    }

    //----------------------------------------------------------------------
    // Packet
    //----------------------------------------------------------------------

    Deserializer& readPacket(
        PacketType& packet)
    {
        if (failed())
        {
            return *this;
        }

        packet.clear();

        const auto bytes =
            m_reader.remaining();

        if (bytes > packet.capacity())
        {
            m_error = Error::bufferOverflow(ErrorDomain::Serialization);
            return *this;
        }

        auto result =
            m_reader.readBytes(
                packet.data(),
                bytes);

        if (!result)
        {
            m_error = result.error();
            return *this;
        }

        packet.resize(bytes);

        return *this;
    }

    //----------------------------------------------------------------------
    // Raw Bytes
    //----------------------------------------------------------------------

    Deserializer& readBytes(
        void* data,
        std::size_t length)
    {
        if (failed())
        {
            return *this;
        }

        auto result =
            m_reader.readBytes(
                static_cast<uint8_t*>(data),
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
    Deserializer& operator>>(
        T& value)
    {
        return read(value);
    }

    //----------------------------------------------------------------------
    // State Management
    //----------------------------------------------------------------------

    void reset() noexcept
    {
        m_reader.reset();
        m_error = Error::ok();
    }

    void rewind() noexcept
    {
        m_reader.rewind();
        m_error = Error::ok();
    }

    //----------------------------------------------------------------------
    // Navigation
    //----------------------------------------------------------------------

    template<typename T>
    Result<T> peek()
    {
        if (failed())
        {
            return Result<T>(m_error);
        }

        return m_reader.template peek<T>();
    }

    Deserializer& skip(
        std::size_t bytes)
    {
        if (failed())
        {
            return *this;
        }

        auto result = m_reader.skip(bytes);

        if (!result)
        {
            m_error = result.error();
        }

        return *this;
    }

    [[nodiscard]]
    bool canRead(
        std::size_t bytes) const noexcept
    {
        return m_reader.canRead(bytes);
    }

    //----------------------------------------------------------------------
    // Reader Access
    //----------------------------------------------------------------------

    [[nodiscard]]
    ReaderType& reader() noexcept
    {
        return m_reader;
    }

    [[nodiscard]]
    const ReaderType& reader() const noexcept
    {
        return m_reader;
    }

    //----------------------------------------------------------------------
    // Packet View
    //----------------------------------------------------------------------

    [[nodiscard]]
    PacketView packetView() const noexcept
    {
        return m_reader.packet();
    }

    [[nodiscard]]
    PacketView remainingView() const noexcept
    {
        return m_reader.peekView(
            m_reader.remaining());
    }

    //----------------------------------------------------------------------
    // Position Information
    //----------------------------------------------------------------------

    [[nodiscard]]
    size_type size() const noexcept
    {
        return m_reader.size();
    }

    [[nodiscard]]
    bool complete() const noexcept
    {
        return m_reader.isComplete();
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
    // Friend Functions
    //----------------------------------------------------------------------

    template<std::size_t C>
    friend void swap(
        Deserializer<C>& lhs,
        Deserializer<C>& rhs) noexcept;

    //----------------------------------------------------------------------
    // Data Members
    //----------------------------------------------------------------------

    ReaderType& m_reader;

    Error m_error { Error::ok() };

}; // class Deserializer

//==============================================================================
// Convenience Aliases
//==============================================================================

using DefaultDeserializer = Deserializer<255>;

//==============================================================================
// Non-member swap
//==============================================================================

template<std::size_t Capacity>
inline void swap(
    Deserializer<Capacity>& lhs,
    Deserializer<Capacity>& rhs) noexcept
{
    using std::swap;

    swap(lhs.m_error, rhs.m_error);
}

//==============================================================================
// Compile-Time Validation
//==============================================================================

static_assert(
    std::is_move_constructible_v<
        Deserializer<255>>,
    "Deserializer must be move constructible.");

static_assert(
    !std::is_copy_constructible_v<
        Deserializer<255>>,
    "Deserializer must not be copy constructible.");

static_assert(
    std::is_nothrow_destructible_v<
        Deserializer<255>>,
    "Deserializer destructor must not throw.");

static_assert(
    std::is_same_v<
        typename Deserializer<255>::PacketType,
        Packet<255>>,
    "Unexpected PacketType.");

static_assert(
    std::is_same_v<
        typename Deserializer<255>::ReaderType,
        PacketReader>,
    "Unexpected ReaderType.");

} // namespace LoRaMesh