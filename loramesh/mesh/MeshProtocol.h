/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : MeshProtocol.h
 *  Description : Mesh network protocol definitions.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "../error/Result.h"
#include "../serialization/Deserializer.h"
#include "../serialization/Serializer.h"

#include "MeshPacket.h"

namespace LoRaMesh
{

//==============================================================================
// Protocol Constants
//==============================================================================

namespace MeshProtocol
{

inline constexpr std::uint8_t Version = 1;

inline constexpr std::uint16_t Magic = 0x4D48;      // "MH"

inline constexpr std::size_t HeaderSize = 16;

inline constexpr std::size_t MaximumPayloadSize = MaxMeshPayloadSize;

} // namespace MeshProtocol

//==============================================================================
// Mesh Header
//==============================================================================

struct MeshHeader
{
    std::uint16_t magic = MeshProtocol::Magic;

    std::uint8_t version = MeshProtocol::Version;

    PacketType type = PacketType::Data;

    DeliveryMode delivery = DeliveryMode::Unicast;

    MeshAddress source;

    MeshAddress destination;

    std::uint16_t sequence = 0;

    std::uint8_t ttl = 8;

    std::uint8_t hopCount = 0;

    std::uint8_t flags = 0;

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return
            magic == MeshProtocol::Magic &&
            version == MeshProtocol::Version &&
            source.valid() &&
            destination.valid() &&
            ttl > 0;
    }
};

//==============================================================================
// Protocol
//==============================================================================

class MeshProtocolCodec
{
public:

    MeshProtocolCodec() = delete;

    //----------------------------------------------------------------------
    // Packet Serialization
    //----------------------------------------------------------------------

    static Result<void> serialize(
        const MeshPacket& packet,
        Serializer& serializer) noexcept;

    static Result<MeshPacket> deserialize(
        Deserializer& deserializer) noexcept;

    //----------------------------------------------------------------------
    // Header Serialization
    //----------------------------------------------------------------------

    static Result<void> serializeHeader(
        const MeshHeader& header,
        Serializer& serializer) noexcept;

    static Result<MeshHeader> deserializeHeader(
        Deserializer& deserializer) noexcept;
};

} // namespace LoRaMesh