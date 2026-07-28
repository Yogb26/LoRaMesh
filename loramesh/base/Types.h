/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : Types.h
 * Description : Common SDK type definitions.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>
#include <type_traits>

template <typename Enum>
constexpr auto toUnderlying(Enum e) noexcept
{
    return static_cast<std::underlying_type_t<Enum>>(e);
}

namespace LoRaMesh
{

    //==============================================================================
    // Fundamental Types
    //==============================================================================

    using Byte = std::uint8_t;
    using StdByte = std::byte;
    using Size = std::size_t;
    using Index = std::size_t;

    using UInt8 = std::uint8_t;
    using UInt16 = std::uint16_t;
    using UInt32 = std::uint32_t;
    using UInt64 = std::uint64_t;

    using Int8 = std::int8_t;
    using Int16 = std::int16_t;
    using Int32 = std::int32_t;
    using Int64 = std::int64_t;

    using Float32 = float;
    using Float64 = double;

    //==============================================================================
    // Identifiers
    //==============================================================================

    using NodeId = std::uint16_t;
    using PacketId = std::uint32_t;
    using SequenceId = std::uint16_t;
    using Port = std::uint16_t;
    using ChannelId = std::uint8_t;
    using NodeCount = std::uint16_t;
    using HopCount = std::uint8_t;
    using RSSI = std::int16_t;
    using SNR = std::int8_t;
    using Frequency = std::uint32_t;
    using BaudRate = std::uint32_t;
    using DeviceId = std::uint32_t;
    using SessionId = std::uint32_t;
    using TransportId = std::uint8_t;
    using DriverId = std::uint8_t;
    using ConnectionId = std::uint16_t;
    using BufferSize = std::uint16_t;
    using Offset = std::uint16_t;

    //==============================================================================
    // Time
    //==============================================================================

    using Timestamp = std::uint64_t;
    using Tick = uint32_t;

    //==============================================================================
    // Version
    //==============================================================================

    using VersionNumber = std::uint32_t;

    //==============================================================================
    // Invalid Values
    //==============================================================================

    constexpr NodeId InvalidNodeId = 0xFFFF;

    constexpr PacketId InvalidPacketId = 0xFFFFFFFFUL;

    constexpr SequenceId InvalidSequenceId = 0xFFFF;

    constexpr Port InvalidPort = 0xFFFF;

    constexpr ChannelId InvalidChannel = 0xFF;

    constexpr TransportId InvalidTransportId = 0xFF;

    constexpr DriverId InvalidDriverId = 0xFF;

    constexpr ConnectionId InvalidConnectionId = 0xFFFF;

    constexpr DeviceId InvalidDeviceId = 0xFFFFFFFFUL;

    constexpr SessionId InvalidSessionId = 0xFFFFFFFFUL;

    constexpr Size DynamicExtent = static_cast<Size>(-1);

    constexpr Size InvalidIndex = DynamicExtent;

    template <typename T>
    constexpr bool isValid(T value, T invalid) noexcept
    {
        return value != invalid;
    }

} // namespace LoRaMesh