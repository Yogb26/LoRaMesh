/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : MeshPacket.h
 *  Description : Mesh network packet definition.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "../base/FixedVector.h"
#include "MeshAddress.h"
#include "MeshTypes.h"

namespace LoRaMesh
{

//==============================================================================
// Packet Constants
//==============================================================================

inline constexpr std::size_t MaxMeshPayloadSize = 220;

//==============================================================================
// Mesh Packet
//==============================================================================

struct MeshPacket
{
    //--------------------------------------------------------------------------
    // Header
    //--------------------------------------------------------------------------

    PacketType type { PacketType::Data };

    DeliveryMode delivery { DeliveryMode::Unicast };

    MeshAddress source;

    MeshAddress destination;

    MeshAddress previousHop;

    MeshAddress nextHop;

    std::uint16_t sequence = 0;

    std::uint8_t ttl = 8;

    std::uint8_t hopCount = 0;

    //--------------------------------------------------------------------------
    // Payload
    //--------------------------------------------------------------------------

    FixedVector<std::uint8_t, MaxMeshPayloadSize> payload;

    //--------------------------------------------------------------------------
    // Flags
    //--------------------------------------------------------------------------

    bool acknowledgementRequested = false;

    bool encrypted = false;

    bool compressed = false;

    bool duplicate = false;

    //--------------------------------------------------------------------------
    // Validation
    //--------------------------------------------------------------------------

    [[nodiscard]]
    bool valid() const noexcept
    {
        return
            source.valid() &&
            destination.valid() &&
            ttl > 0 &&
            hopCount <= ttl &&
            payload.size() <= payload.capacity();
    }

    //--------------------------------------------------------------------------
    // Utilities
    //--------------------------------------------------------------------------

    void clear() noexcept
    {
        type = PacketType::Data;
        delivery = DeliveryMode::Unicast;

        source = MeshAddress();
        destination = MeshAddress();
        previousHop = MeshAddress();
        nextHop = MeshAddress();

        sequence = 0;
        ttl = 8;
        hopCount = 0;

        acknowledgementRequested = false;
        encrypted = false;
        compressed = false;
        duplicate = false;

        payload.clear();
    }

    [[nodiscard]]
    std::size_t payloadSize() const noexcept
    {
        return payload.size();
    }

    [[nodiscard]]
    bool empty() const noexcept
    {
        return payload.empty();
    }
};

} // namespace LoRaMesh