#pragma once

#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{

//==============================================================================
// Protocol Information
//==============================================================================

inline constexpr uint8_t ProtocolVersion = 1;

//==============================================================================
// Address Constants
//==============================================================================

inline constexpr uint16_t InvalidAddress   = 0x0000;
inline constexpr uint16_t GatewayAddress   = 0x0001;
inline constexpr uint16_t BroadcastAddress = 0xFFFF;

//==============================================================================
// Packet Limits
//==============================================================================

inline constexpr std::size_t MaxPacketSize  = 255;
inline constexpr std::size_t MaxPayloadSize = 220;

inline constexpr uint8_t DefaultTTL  = 8;
inline constexpr uint8_t MaxHopCount = 15;

inline constexpr uint16_t FirstSequence   = 1;
inline constexpr uint16_t InvalidSequence = 0;
inline constexpr uint16_t MaxSequence     = 0xFFFF;

inline constexpr uint8_t MaxFragments = 255;

//==============================================================================
// Timing
//==============================================================================

inline constexpr uint32_t DefaultAckTimeoutMs = 1000;

inline constexpr uint8_t DefaultRetryCount = 3;

} // namespace LoRaMesh