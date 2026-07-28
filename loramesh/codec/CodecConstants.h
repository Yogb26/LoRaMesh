/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : CodecConstants.h
 * Description : Wire protocol constants.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{

//==============================================================================
// Frame Delimiter
//==============================================================================

/// Start Of Frame
inline constexpr uint8_t CodecSOF = 0x7EU;

//==============================================================================
// Header Layout
//==============================================================================

/// SOF (1) + Length (2)
inline constexpr std::size_t HeaderSize = 3U;

/// CRC16 size
inline constexpr std::size_t CRCSize = 2U;

/// Length field size
inline constexpr std::size_t LengthFieldSize = 2U;

//==============================================================================
// Limits
//==============================================================================

/// Maximum payload carried by encoder.
/// Should match Packet capacity.
inline constexpr std::size_t MaxPayloadSize = 255U;

/// Maximum encoded frame size.
inline constexpr std::size_t MaxEncodedPacketSize =
    HeaderSize +
    MaxPayloadSize +
    CRCSize;

//==============================================================================
// Protocol
//==============================================================================

inline constexpr uint8_t CodecVersion = 1U;

} // namespace LoRaMesh