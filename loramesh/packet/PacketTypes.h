/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : PacketTypes.h
 *  Description : Common packet definitions.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{

//==============================================================================
// Protocol Information
//==============================================================================

inline constexpr uint8_t ProtocolVersion = 1;

inline constexpr uint16_t BroadcastAddress = 0xFFFF;

inline constexpr uint16_t InvalidAddress = 0x0000;

inline constexpr uint16_t GatewayAddress = 0x0001;

inline constexpr uint8_t DefaultTTL = 8;

inline constexpr uint8_t MaxHopCount = 15;

inline constexpr std::size_t MaxPayloadSize = 220;

inline constexpr std::size_t MaxPacketSize = 255;

//==============================================================================
// Packet Type
//==============================================================================

enum class PacketType : uint8_t
{
    Unknown             = 0,

    // Mesh Management
    Beacon              = 1,
    Hello               = 2,
    JoinRequest         = 3,
    JoinResponse        = 4,
    Leave               = 5,

    // Routing
    RouteRequest        = 10,
    RouteResponse       = 11,
    RouteUpdate         = 12,

    // User Data
    Data                = 20,
    DataAck             = 21,

    // OTA
    OTAStart            = 30,
    OTAChunk            = 31,
    OTAEnd              = 32,
    OTAAck              = 33,

    // Configuration
    ConfigRequest       = 40,
    ConfigResponse      = 41,

    // Gateway
    GatewayData         = 50,

    // Diagnostic
    Ping                = 60,
    Pong                = 61,
    Statistics          = 62,

    Reserved            = 255
};

//==============================================================================
// Packet Priority
//==============================================================================

enum class PacketPriority : uint8_t
{
    Low         = 0,

    Normal      = 1,

    High        = 2,

    Critical    = 3
};

//==============================================================================
// Packet Flags
//==============================================================================

enum class PacketFlags : uint8_t
{
    None            = 0x00,

    AckRequired     = 0x01,

    Ack             = 0x02,

    Broadcast       = 0x04,

    Encrypted       = 0x08,

    Fragmented      = 0x10,

    Compressed      = 0x20,

    Reserved1       = 0x40,

    Reserved2       = 0x80
};

//==============================================================================
// Packet Flag Operators
//==============================================================================

constexpr PacketFlags operator|(
    PacketFlags lhs,
    PacketFlags rhs) noexcept
{
    return static_cast<PacketFlags>(
        static_cast<uint8_t>(lhs) |
        static_cast<uint8_t>(rhs));
}

constexpr PacketFlags operator&(
    PacketFlags lhs,
    PacketFlags rhs) noexcept
{
    return static_cast<PacketFlags>(
        static_cast<uint8_t>(lhs) &
        static_cast<uint8_t>(rhs));
}

constexpr PacketFlags operator^(
    PacketFlags lhs,
    PacketFlags rhs) noexcept
{
    return static_cast<PacketFlags>(
        static_cast<uint8_t>(lhs) ^
        static_cast<uint8_t>(rhs));
}

constexpr PacketFlags operator~(
    PacketFlags value) noexcept
{
    return static_cast<PacketFlags>(
        ~static_cast<uint8_t>(value));
}

inline PacketFlags& operator|=(
    PacketFlags& lhs,
    PacketFlags rhs) noexcept
{
    lhs = lhs | rhs;
    return lhs;
}

inline PacketFlags& operator&=(
    PacketFlags& lhs,
    PacketFlags rhs) noexcept
{
    lhs = lhs & rhs;
    return lhs;
}

[[nodiscard]]
constexpr bool HasFlag(
    PacketFlags flags,
    PacketFlags flag) noexcept
{
    return (flags & flag) != PacketFlags::None;
}

//==============================================================================
// Common Packet Header
//==============================================================================

struct PacketHeader
{
    uint8_t         version;
    PacketType      type;
    PacketFlags     flags;
    PacketPriority  priority;

    uint16_t        source;
    uint16_t        destination;

    uint16_t        sequence;

    uint8_t         ttl;

    uint8_t         payloadLength;
};

//==============================================================================
// ACK Header
//==============================================================================

struct AckHeader
{
    uint16_t sequence;

    uint8_t  success;
};

//==============================================================================
// Fragment Header
//==============================================================================

struct FragmentHeader
{
    uint16_t messageId;

    uint8_t fragmentIndex;

    uint8_t fragmentCount;
};

//==============================================================================
// Route Header
//==============================================================================

struct RouteHeader
{
    uint16_t nextHop;

    uint16_t previousHop;

    uint8_t hopCount;
};

//==============================================================================
// Network Statistics
//==============================================================================

struct PacketStatistics
{
    uint32_t transmitted;

    uint32_t received;

    uint32_t retransmitted;

    uint32_t crcErrors;

    uint32_t dropped;
};

//==============================================================================
// Static Validation
//==============================================================================

static_assert(
    sizeof(PacketHeader) == 12,
    "Unexpected PacketHeader size.");

static_assert(
    sizeof(AckHeader) == 3,
    "Unexpected AckHeader size.");

static_assert(
    sizeof(FragmentHeader) == 4,
    "Unexpected FragmentHeader size.");

static_assert(
    sizeof(RouteHeader) == 5,
    "Unexpected RouteHeader size.");

    //==============================================================================
// Address Helpers
//==============================================================================

[[nodiscard]]
constexpr bool IsBroadcastAddress(
    uint16_t address) noexcept
{
    return address == BroadcastAddress;
}

[[nodiscard]]
constexpr bool IsValidAddress(
    uint16_t address) noexcept
{
    return address != InvalidAddress;
}

[[nodiscard]]
constexpr bool IsGatewayAddress(
    uint16_t address) noexcept
{
    return address == GatewayAddress;
}

//==============================================================================
// Packet Classification
//==============================================================================

[[nodiscard]]
constexpr bool IsDataPacket(
    PacketType type) noexcept
{
    return
        type == PacketType::Data ||
        type == PacketType::DataAck;
}

[[nodiscard]]
constexpr bool IsRoutingPacket(
    PacketType type) noexcept
{
    return
        type == PacketType::RouteRequest ||
        type == PacketType::RouteResponse ||
        type == PacketType::RouteUpdate;
}

[[nodiscard]]
constexpr bool IsOTAPacket(
    PacketType type) noexcept
{
    return
        type == PacketType::OTAStart ||
        type == PacketType::OTAChunk ||
        type == PacketType::OTAEnd ||
        type == PacketType::OTAAck;
}

[[nodiscard]]
constexpr bool IsConfigurationPacket(
    PacketType type) noexcept
{
    return
        type == PacketType::ConfigRequest ||
        type == PacketType::ConfigResponse;
}

[[nodiscard]]
constexpr bool IsDiagnosticPacket(
    PacketType type) noexcept
{
    return
        type == PacketType::Ping ||
        type == PacketType::Pong ||
        type == PacketType::Statistics;
}

//==============================================================================
// Default Header Factory
//==============================================================================

[[nodiscard]]
constexpr PacketHeader MakeHeader(
    PacketType type,
    uint16_t source,
    uint16_t destination,
    uint16_t sequence) noexcept
{
    return
    {
        ProtocolVersion,
        type,
        PacketFlags::None,
        PacketPriority::Normal,
        source,
        destination,
        sequence,
        DefaultTTL,
        0
    };
}

//==============================================================================
// Protocol Limits
//==============================================================================

inline constexpr uint16_t InvalidSequence = 0;

inline constexpr uint16_t FirstSequence = 1;

inline constexpr uint16_t MaxSequence = 0xFFFF;

inline constexpr uint8_t MaxFragments = 255;

//==============================================================================
// Utility Functions
//==============================================================================

[[nodiscard]]
constexpr bool RequiresAck(
    PacketFlags flags) noexcept
{
    return HasFlag(
        flags,
        PacketFlags::AckRequired);
}

[[nodiscard]]
constexpr bool IsFragmented(
    PacketFlags flags) noexcept
{
    return HasFlag(
        flags,
        PacketFlags::Fragmented);
}

[[nodiscard]]
constexpr bool IsEncrypted(
    PacketFlags flags) noexcept
{
    return HasFlag(
        flags,
        PacketFlags::Encrypted);
}

[[nodiscard]]
constexpr bool IsBroadcast(
    PacketFlags flags) noexcept
{
    return HasFlag(
        flags,
        PacketFlags::Broadcast);
}

[[nodiscard]]
constexpr bool IsCompressed(
    PacketFlags flags) noexcept
{
    return HasFlag(
        flags,
        PacketFlags::Compressed);
}

//==============================================================================
// Compile-Time Validation
//==============================================================================

static_assert(
    ProtocolVersion > 0,
    "Protocol version must be non-zero.");

static_assert(
    MaxPacketSize <= 255,
    "Packet size exceeds supported limit.");

static_assert(
    MaxPayloadSize < MaxPacketSize,
    "Payload size must be smaller than packet size.");

static_assert(
    DefaultTTL > 0,
    "TTL must be greater than zero.");

} // namespace LoRaMesh