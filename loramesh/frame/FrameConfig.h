/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : FrameConfig.h
 *  Description : Compile-time frame protocol configuration.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{
namespace Frame
{

//==============================================================================
// Frame Version
//==============================================================================

constexpr std::uint8_t ProtocolVersion = 1;

//==============================================================================
// Frame Size Limits
//==============================================================================

/// Minimum valid frame size.
/// SOF + Length + Version + Type + Flags + CRC16
constexpr std::size_t MinFrameSize = 10;

/// Maximum encoded frame size.
constexpr std::size_t MaxFrameSize = 512;

/// Maximum payload carried inside a frame.
constexpr std::size_t MaxPayloadSize = 480;

//==============================================================================
// Header
//==============================================================================

constexpr std::size_t SOFSize        = 2;
constexpr std::size_t LengthSize     = 2;
constexpr std::size_t VersionSize    = 1;
constexpr std::size_t TypeSize       = 1;
constexpr std::size_t FlagsSize      = 1;
constexpr std::size_t CRC16Size      = 2;

constexpr std::size_t HeaderSize =
    SOFSize +
    LengthSize +
    VersionSize +
    TypeSize +
    FlagsSize;

//==============================================================================
// Features
//==============================================================================

constexpr bool EnableCRC          = true;

constexpr bool EnableEncryption   = true;

constexpr bool EnableCompression  = false;

constexpr bool EnableFragmentation = true;

//==============================================================================
// Buffers
//==============================================================================

constexpr std::size_t DefaultRXBufferSize = 1024;

constexpr std::size_t DefaultTXBufferSize = 1024;

//==============================================================================
// Validation
//==============================================================================

static_assert(MaxFrameSize > HeaderSize,
              "Invalid MaxFrameSize");

static_assert(MaxPayloadSize <
              (MaxFrameSize - HeaderSize - CRC16Size),
              "Invalid MaxPayloadSize");

} // namespace Frame
} // namespace LoRaMesh