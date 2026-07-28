/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : TransportTypes.h
 *  Description : Common transport data types.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>

namespace LoRaMesh
{

//==============================================================================
// Transport Type
//==============================================================================

enum class TransportType : std::uint8_t
{
    Unknown = 0,

    UART,

    E22,

    BLE,

    TCP,

    UDP,

    WiFi,

    CAN,

    SPI,

    I2C,

    Custom
};

//==============================================================================
// Duplex Mode
//==============================================================================

enum class DuplexMode : std::uint8_t
{
    Unknown = 0,

    Half,

    Full
};

//==============================================================================
// Addressing Mode
//==============================================================================

enum class AddressingMode : std::uint8_t
{
    None = 0,

    PointToPoint,

    Broadcast,

    Multicast,

    Mesh
};

//==============================================================================
// Link Status
//==============================================================================

enum class LinkStatus : std::uint8_t
{
    Down = 0,

    Connecting,

    Up,

    Busy,

    Sleeping,

    Error
};

//==============================================================================
// Signal Quality
//==============================================================================

struct SignalQuality
{
    std::int16_t rssi = 0;

    std::int16_t snr = 0;

    std::uint8_t lqi = 0;

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return
            (rssi != 0) ||
            (snr != 0) ||
            (lqi != 0);
    }

    constexpr void clear() noexcept
    {
        rssi = 0;
        snr = 0;
        lqi = 0;
    }
};

//==============================================================================
// Transport Address
//==============================================================================

struct TransportAddress
{
    std::uint32_t value = 0;

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return value != 0;
    }

    constexpr void clear() noexcept
    {
        value = 0;
    }

    friend constexpr bool operator==(
        const TransportAddress& lhs,
        const TransportAddress& rhs) noexcept
    {
        return lhs.value == rhs.value;
    }

    friend constexpr bool operator!=(
        const TransportAddress& lhs,
        const TransportAddress& rhs) noexcept
    {
        return !(lhs == rhs);
    }
};

//==============================================================================
// Packet Metadata
//==============================================================================

struct PacketMetadata
{
    /// Remote endpoint address.
    TransportAddress address;
struct ReceiveInfo
    /// Packet payload size.
    std::size_t payloadSize = 0;

    /// Timestamp in milliseconds.
    std::uint64_t timestamp = 0;

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return
            address.valid() &&
            (payloadSize > 0);
    }

    constexpr void clear() noexcept
    {
        address.clear();
        payloadSize = 0;
        timestamp = 0;
    }
};

//==============================================================================
// Transmit Information
//==============================================================================

struct TransmitInfo : public PacketMetadata
{
    /// Number of transmission attempts.
    std::uint8_t retries = 0;

    /// True if ACK was requested.
    bool acknowledgementRequested = false;

    /// True if ACK was received.
    bool acknowledgementReceived = false;

    constexpr void clear() noexcept
    {
        PacketMetadata::clear();

        retries = 0;
        acknowledgementRequested = false;
        acknowledgementReceived = false;
    }
};

//==============================================================================
// Receive Information
//==============================================================================

struct ReceiveInfo : public PacketMetadata
{
    /// Signal quality (if supported).
    SignalQuality signal;

    /// Packet CRC verified.
    bool crcValid = false;

    /// Duplicate packet detected.
    bool duplicate = false;

    constexpr void clear() noexcept
    {
        PacketMetadata::clear();

        signal.clear();

        crcValid = false;
        duplicate = false;
    }
};

//==============================================================================
// Transport Limits
//==============================================================================

struct TransportLimits
{
    std::size_t maximumPacketSize = 0;

    std::size_t maximumPayloadSize = 0;

    std::size_t receiveQueueSize = 0;

    std::size_t transmitQueueSize = 0;

    constexpr void clear() noexcept
    {
        maximumPacketSize = 0;
        maximumPayloadSize = 0;
        receiveQueueSize = 0;
        transmitQueueSize = 0;
    }
};

//==============================================================================
// Transport Constants
//==============================================================================

inline constexpr std::int16_t InvalidRSSI =
    std::numeric_limits<std::int16_t>::min();

inline constexpr std::int16_t InvalidSNR =
    std::numeric_limits<std::int16_t>::min();

inline constexpr std::uint32_t InvalidAddress = 0U;

inline constexpr std::uint32_t BroadcastAddress =
    0xFFFFFFFFUL;

inline constexpr std::uint8_t UnlimitedRetries =
    0xFF;

//==============================================================================
// Helper Functions
//==============================================================================

[[nodiscard]]
constexpr bool IsValidAddress(
    const TransportAddress& address) noexcept
{
    return address.value != InvalidAddress;
}

[[nodiscard]]
constexpr bool IsBroadcastAddress(
    const TransportAddress& address) noexcept
{
    return address.value == BroadcastAddress;
}

[[nodiscard]]
constexpr bool HasSignal(
    const SignalQuality& signal) noexcept
{
    return
        signal.rssi != InvalidRSSI ||
        signal.snr  != InvalidSNR  ||
        signal.lqi  != 0;
}

[[nodiscard]]
constexpr bool IsConnected(
    LinkStatus status) noexcept
{
    return
        status == LinkStatus::Up ||
        status == LinkStatus::Busy;
}

[[nodiscard]]
constexpr bool IsOperational(
    LinkStatus status) noexcept
{
    return
        status != LinkStatus::Down &&
        status != LinkStatus::Error;
}

//==============================================================================
// Convenience Functions
//==============================================================================

[[nodiscard]]
constexpr const char* ToString(
    TransportType type) noexcept
{
    switch (type)
    {
        case TransportType::UART:   return "UART";
        case TransportType::E22:    return "E22";
        case TransportType::BLE:    return "BLE";
        case TransportType::TCP:    return "TCP";
        case TransportType::UDP:    return "UDP";
        case TransportType::WiFi:   return "WiFi";
        case TransportType::CAN:    return "CAN";
        case TransportType::SPI:    return "SPI";
        case TransportType::I2C:    return "I2C";
        case TransportType::Custom: return "Custom";
        default:                    return "Unknown";
    }
}

[[nodiscard]]
constexpr const char* ToString(
    DuplexMode mode) noexcept
{
    switch (mode)
    {
        case DuplexMode::Half: return "Half";
        case DuplexMode::Full: return "Full";
        default:               return "Unknown";
    }
}

[[nodiscard]]
constexpr const char* ToString(
    LinkStatus status) noexcept
{
    switch (status)
    {
        case LinkStatus::Down:       return "Down";
        case LinkStatus::Connecting: return "Connecting";
        case LinkStatus::Up:         return "Up";
        case LinkStatus::Busy:       return "Busy";
        case LinkStatus::Sleeping:   return "Sleeping";
        case LinkStatus::Error:      return "Error";
        default:                     return "Unknown";
    }
}

//==============================================================================
// Compile-Time Validation
//==============================================================================

static_assert(
    std::is_trivially_copyable_v<SignalQuality>,
    "SignalQuality must be trivially copyable.");

static_assert(
    std::is_trivially_copyable_v<TransportAddress>,
    "TransportAddress must be trivially copyable.");

static_assert(
    std::is_trivially_copyable_v<PacketMetadata>,
    "PacketMetadata must be trivially copyable.");

static_assert(
    std::is_trivially_copyable_v<TransmitInfo>,
    "TransmitInfo must be trivially copyable.");

static_assert(
    std::is_trivially_copyable_v<ReceiveInfo>,
    "ReceiveInfo must be trivially copyable.");

static_assert(
    std::is_trivially_copyable_v<TransportLimits>,
    "TransportLimits must be trivially copyable.");

static_assert(
    sizeof(TransportAddress) == sizeof(std::uint32_t),
    "Unexpected TransportAddress size.");

static_assert(
    sizeof(LinkStatus) == sizeof(std::uint8_t),
    "Unexpected LinkStatus size.");

static_assert(
    sizeof(DuplexMode) == sizeof(std::uint8_t),
    "Unexpected DuplexMode size.");

static_assert(
    sizeof(AddressingMode) == sizeof(std::uint8_t),
    "Unexpected AddressingMode size.");

static_assert(
    sizeof(TransportType) == sizeof(std::uint8_t),
    "Unexpected TransportType size.");

static_assert(
    BroadcastAddress != InvalidAddress,
    "BroadcastAddress must differ from InvalidAddress.");

static_assert(
    UnlimitedRetries > 0,
    "UnlimitedRetries must be non-zero.");

//==============================================================================
// Helper Aliases
//==============================================================================

using TxInfo = TransmitInfo;
using RxInfo = ReceiveInfo;

//==============================================================================
// Namespace
//==============================================================================

} // namespace LoRaMesh