/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : FrameConstants.h
 * Description : Frame protocol constants.
 *
 * Copyright (c) 2026
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{

//==============================================================================
// Frame Delimiters
//==============================================================================

inline constexpr uint8_t FrameSOF = 0x7EU;

//==============================================================================
// Frame Sizes
//==============================================================================

inline constexpr std::size_t FrameCRCSize        = 2U;
inline constexpr std::size_t FrameLengthSize     = 2U;

//==============================================================================
// Limits
//==============================================================================

inline constexpr std::size_t MaxFramePayloadSize = 255U;
inline constexpr std::size_t MaxFrameSize        =
    1U +                     // SOF
    FrameLengthSize +        // Length
    MaxFramePayloadSize +    // Payload
    FrameCRCSize;            // CRC16

//==============================================================================
// CRC
//==============================================================================

inline constexpr uint16_t InvalidCRC = 0x0000U;

//==============================================================================
// Protocol Version
//==============================================================================

inline constexpr uint8_t FrameVersion = 1U;

} // namespace LoRaMesh