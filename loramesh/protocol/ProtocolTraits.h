/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : ProtocolTraits.h
 *  Description : Compile-time protocol traits.
 *
 ******************************************************************************/

#pragma once

#include <type_traits>

#include "AckHeader.h"
#include "FragmentHeader.h"
#include "OTAHeader.h"
#include "PacketHeader.h"
#include "ProtocolTypes.h"
#include "RouteHeader.h"

namespace LoRaMesh
{

//==============================================================================
/// @brief Primary template.
//==============================================================================
template<typename T>
struct ProtocolTraits
{
    static constexpr bool Supported = false;
};

//==============================================================================
/// @brief PacketHeader Traits.
//==============================================================================
template<>
struct ProtocolTraits<PacketHeader>
{
    static constexpr bool Supported = true;

    static constexpr PacketType Type = PacketType::Unknown;

    static constexpr std::size_t SerializedSize =
        PacketHeader::SerializedSize;
};

//==============================================================================
/// @brief AckHeader Traits.
//==============================================================================
template<>
struct ProtocolTraits<AckHeader>
{
    static constexpr bool Supported = true;

    static constexpr PacketType Type = PacketType::DataAck;

    static constexpr std::size_t SerializedSize =
        AckHeader::SerializedSize;
};

//==============================================================================
/// @brief RouteHeader Traits.
//==============================================================================
template<>
struct ProtocolTraits<RouteHeader>
{
    static constexpr bool Supported = true;

    static constexpr PacketType Type = PacketType::RouteRequest;

    static constexpr std::size_t SerializedSize =
        RouteHeader::SerializedSize;
};

//==============================================================================
/// @brief FragmentHeader Traits.
//==============================================================================
template<>
struct ProtocolTraits<FragmentHeader>
{
    static constexpr bool Supported = true;

    static constexpr PacketType Type = PacketType::Data;

    static constexpr std::size_t SerializedSize =
        FragmentHeader::SerializedSize;
};

//==============================================================================
/// @brief OTAHeader Traits.
//==============================================================================
template<>
struct ProtocolTraits<OTAHeader>
{
    static constexpr bool Supported = true;

    static constexpr PacketType Type = PacketType::OTAStart;

    static constexpr std::size_t SerializedSize =
        OTAHeader::SerializedSize;
};

//==============================================================================
/// @brief Helper variable.
//==============================================================================
template<typename T>
inline constexpr bool IsProtocolHeader =
    ProtocolTraits<T>::Supported;

//==============================================================================
/// @brief Serialized size helper.
//==============================================================================
template<typename T>
inline constexpr std::size_t ProtocolHeaderSize =
    ProtocolTraits<T>::SerializedSize;

} // namespace LoRaMesh