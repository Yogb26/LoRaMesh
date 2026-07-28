/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : ChannelTypes.h
 * Description : Common channel types and enumerations.
 *
 * SPDX-License-Identifier: MIT
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

#include <loramesh/base/Flags.h>
#include <loramesh/base/Types.h>

namespace LoRaMesh
{

/**
 * @brief Current operational state of a byte channel.
 */
enum class ChannelState : std::uint8_t
{
    Closed = 0,
    Opening,
    Open,
    Closing,
    Error
};

/**
 * @brief Supported data flow direction.
 */
enum class ChannelDirection : std::uint8_t
{
    ReadOnly = 0,
    WriteOnly,
    ReadWrite
};

/**
 * @brief Optional channel capabilities.
 *
 * Multiple capabilities may be combined using Flags<ChannelCapability>.
 */
enum class ChannelCapability : std::uint16_t
{
    None    = 0,

    Read    = 1u << 0,

    Write   = 1u << 1,

    Peek    = 1u << 2,

    Flush   = 1u << 3,

    Timeout = 1u << 4,

    DMA     = 1u << 5
};

using ChannelCapabilities = Flags<ChannelCapability>;

} // namespace LoRaMesh