/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : PacketWriter.h
 *  Description : Binary packet serializer.
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <cstring>
#include <type_traits>

#include "Packet.h"
#include "PacketView.h"

#include "../utils/Error.h"
#include "../utils/Result.h"

namespace LoRaMesh
{

/**
 * @brief Binary packet serializer.
 *
 * PacketWriter serializes primitive values into a Packet.
 *
 * Features
 * --------
 * • Zero allocation
 * • Chainable API
 * • Supports all integer types
 * • Floating point support
 * • Raw byte writes
 * • String writes
 * • User-defined serialization
 *
 * Example:
 *
 * Packet<255> packet;
 *
 * PacketWriter writer(packet);
 *
 * writer
 *     .write<uint8_t>(0x55)
 *     .write<uint16_t>(100)
 *     .write<float>(25.3f);
 *
 */
template<std::size_t Capacity>
class PacketWriter
{
public:

    using PacketType = Packet<Capacity>;
    using size_type  = typename PacketType::size_type;

    //----------------------------------------------------------------------
    // Constructor
    //----------------------------------------------------------------------

    explicit PacketWriter(PacketType& packet) noexcept
        :
        m_packet(packet)
    {
    }

    //----------------------------------------------------------------------
    // Status
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr size_type size() const noexcept
    {
        return m_packet.size();
    }

    [[nodiscard]]
    constexpr size_type remaining() const noexcept
    {
        return m_packet.remaining();
    }

    [[nodiscard]]
    constexpr bool empty() const noexcept
    {
        return m_packet.empty();
    }

    [[nodiscard]]
    constexpr bool full() const noexcept
    {
        return m_packet.full();
    }

    //----------------------------------------------------------------------
    // Reset
    //----------------------------------------------------------------------

    void clear() noexcept
    {
        m_packet.clear();
    }

    //----------------------------------------------------------------------
    // Raw Write
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<void> writeBytes(
        const void* data,
        size_type length) noexcept
    {
        return m_packet.append(
            data,
            length);
    }

    [[nodiscard]]
    Result<void> writeByte(
        uint8_t value) noexcept
    {
        return m_packet.pushBack(
            value);
    }

    //----------------------------------------------------------------------
    // Generic POD Write
    //----------------------------------------------------------------------

    template<typename T>
    [[nodiscard]]
    Result<void> write(
        const T& value) noexcept
    {
        static_assert(
            std::is_trivially_copyable<T>::value,
            "Type must be trivially copyable.");

        return writeBytes(
            &value,
            sizeof(T));
    }

    //----------------------------------------------------------------------
    // Array Write
    //----------------------------------------------------------------------

    template<typename T,
             std::size_t N>
    [[nodiscard]]
    Result<void> write(
        const std::array<T, N>& value) noexcept
    {
        return writeBytes(
            value.data(),
            sizeof(T) * N);
    }

    //----------------------------------------------------------------------
    // PacketView Write
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<void> write(
        const PacketView& view) noexcept
    {
        return writeBytes(
            view.data(),
            view.size());
    }

    //----------------------------------------------------------------------
    // Packet Write
    //----------------------------------------------------------------------

    template<std::size_t OtherCapacity>
    [[nodiscard]]
    Result<void> write(
        const Packet<OtherCapacity>& packet) noexcept
    {
        return writeBytes(
            packet.data(),
            packet.size());
    }

        //----------------------------------------------------------------------
    // Little Endian Write
    //----------------------------------------------------------------------

    template<typename T>
    [[nodiscard]]
    Result<void> writeLE(T value) noexcept
    {
        static_assert(std::is_integral<T>::value || std::is_enum<T>::value,
                      "writeLE() supports only integral and enum types.");

        for (size_type i = 0; i < sizeof(T); ++i)
        {
            auto result = m_packet.pushBack(
                static_cast<uint8_t>(
                    (static_cast<std::make_unsigned_t<T>>(value) >> (8U * i)) & 0xFFU));

            if (!result)
            {
                return result;
            }
        }

        return {};
    }

    //----------------------------------------------------------------------
    // Big Endian Write
    //----------------------------------------------------------------------

    template<typename T>
    [[nodiscard]]
    Result<void> writeBE(T value) noexcept
    {
        static_assert(std::is_integral<T>::value || std::is_enum<T>::value,
                      "writeBE() supports only integral and enum types.");

        using UnsignedT = std::make_unsigned_t<T>;

        UnsignedT temp = static_cast<UnsignedT>(value);

        for (int i = sizeof(T) - 1; i >= 0; --i)
        {
            auto result = m_packet.pushBack(
                static_cast<uint8_t>(
                    (temp >> (8U * i)) & 0xFFU));

            if (!result)
            {
                return result;
            }
        }

        return {};
    }

    //----------------------------------------------------------------------
    // Floating Point Write
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<void> writeFloat(float value) noexcept
    {
        static_assert(sizeof(float) == 4,
                      "Unexpected float size.");

        return writeBytes(
            &value,
            sizeof(float));
    }

    [[nodiscard]]
    Result<void> writeDouble(double value) noexcept
    {
        static_assert(sizeof(double) == 8,
                      "Unexpected double size.");

        return writeBytes(
            &value,
            sizeof(double));
    }

    //----------------------------------------------------------------------
    // Boolean Write
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<void> writeBool(bool value) noexcept
    {
        return writeByte(
            value ? uint8_t{1} : uint8_t{0});
    }

    //----------------------------------------------------------------------
    // Character Write
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<void> writeChar(char value) noexcept
    {
        return writeByte(
            static_cast<uint8_t>(value));
    }

    //----------------------------------------------------------------------
    // Enum Write
    //----------------------------------------------------------------------

    template<typename Enum>
    [[nodiscard]]
    Result<void> writeEnum(Enum value) noexcept
    {
        static_assert(std::is_enum<Enum>::value,
                      "Type must be an enum.");

        using Underlying =
            typename std::underlying_type<Enum>::type;

        return writeLE(
            static_cast<Underlying>(value));
    }

    //----------------------------------------------------------------------
    // Fixed-Length String
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<void> writeString(
        const char* text,
        size_type length) noexcept
    {
        if (text == nullptr)
        {
            return ErrorCode::InvalidArgument;
        }

        return writeBytes(
            text,
            length);
    }

    //----------------------------------------------------------------------
    // Null-Terminated String
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<void> writeCString(
        const char* text) noexcept
    {
        if (text == nullptr)
        {
            return ErrorCode::InvalidArgument;
        }

        return writeBytes(
            text,
            std::strlen(text) + 1);
    }

        //----------------------------------------------------------------------
    // Position
    //----------------------------------------------------------------------

    /**
     * @brief Current write position.
     */
    [[nodiscard]]
    constexpr size_type position() const noexcept
    {
        return m_packet.size();
    }

    //----------------------------------------------------------------------
    // Padding
    //----------------------------------------------------------------------

    /**
     * @brief Write padding bytes.
     */
    [[nodiscard]]
    Result<void> writePadding(
        size_type count,
        uint8_t value = 0x00U) noexcept
    {
        while (count--)
        {
            auto result = m_packet.pushBack(value);

            if (!result)
            {
                return result;
            }
        }

        return {};
    }

    //----------------------------------------------------------------------
    // Alignment
    //----------------------------------------------------------------------

    /**
     * @brief Align write position.
     *
     * Example:
     * align(4)
     */
    [[nodiscard]]
    Result<void> align(
        size_type alignment,
        uint8_t padding = 0x00U) noexcept
    {
        if (alignment == 0U)
        {
            return ErrorCode::InvalidArgument;
        }

        const size_type remainder =
            position() % alignment;

        if (remainder == 0U)
        {
            return {};
        }

        return writePadding(
            alignment - remainder,
            padding);
    }

    //----------------------------------------------------------------------
    // Skip
    //----------------------------------------------------------------------

    /**
     * @brief Reserve bytes in packet.
     */
    [[nodiscard]]
    Result<void> skip(
        size_type count) noexcept
    {
        return writePadding(count, 0U);
    }

    //----------------------------------------------------------------------
    // Fill
    //----------------------------------------------------------------------

    /**
     * @brief Fill packet with repeated value.
     */
    [[nodiscard]]
    Result<void> writeFill(
        uint8_t value,
        size_type count) noexcept
    {
        return writePadding(
            count,
            value);
    }

    //----------------------------------------------------------------------
    // Repeated Value
    //----------------------------------------------------------------------

    template<typename T>
    [[nodiscard]]
    Result<void> writeRepeated(
        const T& value,
        size_type count) noexcept
    {
        while (count--)
        {
            auto result = write(value);

            if (!result)
            {
                return result;
            }
        }

        return {};
    }

    //----------------------------------------------------------------------
    // Serialization Traits
    //----------------------------------------------------------------------

    template<typename T>
    [[nodiscard]]
    Result<void> writeObject(
        const T& object) noexcept
    {
        return SerializationTraits<T>::serialize(
            *this,
            object);
    }

    //----------------------------------------------------------------------
    // Fluent Interface
    //----------------------------------------------------------------------

    template<typename T>
    PacketWriter& operator<<(
        const T& value)
    {
        (void)write(value);
        return *this;
    }

    PacketWriter& operator<<(
        const PacketView& view)
    {
        (void)write(view);
        return *this;
    }

    template<std::size_t OtherCapacity>
    PacketWriter& operator<<(
        const Packet<OtherCapacity>& packet)
    {
        (void)write(packet);
        return *this;
    }

    //----------------------------------------------------------------------
    // Packet Access
    //----------------------------------------------------------------------

    [[nodiscard]]
    PacketType& packet() noexcept
    {
        return m_packet;
    }

    [[nodiscard]]
    const PacketType& packet() const noexcept
    {
        return m_packet;
    }

        //----------------------------------------------------------------------
    // Flush
    //----------------------------------------------------------------------

    /**
     * @brief Flush writer.
     *
     * Present for API compatibility with stream-based writers.
     * PacketWriter performs immediate writes, so this is a no-op.
     */
    [[nodiscard]]
    constexpr Result<void> flush() noexcept
    {
        return {};
    }

    //----------------------------------------------------------------------
    // Validation
    //----------------------------------------------------------------------

    /**
     * @brief Returns true if count bytes can still be written.
     */
    [[nodiscard]]
    constexpr bool canWrite(
        size_type count = 1U) const noexcept
    {
        return remaining() >= count;
    }

    /**
     * @brief Returns true if packet is completely full.
     */
    [[nodiscard]]
    constexpr bool isFull() const noexcept
    {
        return m_packet.full();
    }

    /**
     * @brief Returns underlying packet.
     */
    [[nodiscard]]
    constexpr const PacketType& getPacket() const noexcept
    {
        return m_packet;
    }

    [[nodiscard]]
    constexpr PacketType& getPacket() noexcept
    {
        return m_packet;
    }

private:

    //----------------------------------------------------------------------
    // Data Members
    //----------------------------------------------------------------------

    PacketType& m_packet;

}; // class PacketWriter

/******************************************************************************
 *
 * Convenience Aliases
 *
 ******************************************************************************/

using DefaultPacketWriter = PacketWriter<255>;
using SmallPacketWriter   = PacketWriter<64>;
using MediumPacketWriter  = PacketWriter<128>;
using LargePacketWriter   = PacketWriter<512>;

/******************************************************************************
 *
 * SerializationTraits Forward Declaration
 *
 ******************************************************************************/

/**
 * @brief Serialization customization point.
 *
 * Users specialize this template for their own types.
 *
 * Example:
 *
 * template<>
 * struct SerializationTraits<MyHeader>
 * {
 *     static Result<void> serialize(
 *         DefaultPacketWriter& writer,
 *         const MyHeader& value);
 * };
 */
template<typename T>
struct SerializationTraits;

/******************************************************************************
 *
 * Compile-Time Validation
 *
 ******************************************************************************/

static_assert(
    std::is_standard_layout<
        DefaultPacketWriter>::value,
    "PacketWriter must be standard layout.");

static_assert(
    std::is_nothrow_move_constructible<
        DefaultPacketWriter>::value,
    "PacketWriter should be movable.");

static_assert(
    std::is_nothrow_destructible<
        DefaultPacketWriter>::value,
    "PacketWriter should be noexcept destructible.");

} // namespace LoRaMesh