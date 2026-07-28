/******************************************************************************
 * LoRaMeshSDK - BridgeTypes.h
 ******************************************************************************/

#pragma once

#include "../base/FixedQueue.h"

#include <array>
#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{

inline constexpr std::size_t BridgeMaxPayload = 240U;

enum class BridgeHop : std::uint8_t
{
    Unknown = 0,
    BLE,
    TCP,
    E22,
    ESPNow
};

struct BridgePacket
{
    BridgeHop source = BridgeHop::Unknown;
    BridgeHop destination = BridgeHop::Unknown;
    std::array<std::uint8_t, BridgeMaxPayload> payload{};
    std::size_t length = 0U;
};

using BridgeQueue = FixedQueue<BridgePacket, 8U>;

} // namespace LoRaMesh
