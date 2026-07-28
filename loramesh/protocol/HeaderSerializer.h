
/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : HeaderSerializer.h
 *  Description : SerializationTraits for protocol headers.
 *
 ******************************************************************************/

#pragma once

#include "Serialization/SerializationTraits.h"
#include "Serialization/IReader.h"
#include "Serialization/IWriter.h"

#include "AckHeader.h"
#include "FragmentHeader.h"
#include "OTAHeader.h"
#include "PacketHeader.h"
#include "RouteHeader.h"

namespace LoRaMesh
{

//==============================================================================
// PacketHeader
//==============================================================================

template<>
struct SerializationTraits<PacketHeader>
{
    template<typename Writer>
    static Result<void> serialize(
        Writer& writer,
        const PacketHeader& value) noexcept
    {
        writer.write(value.version);
        writer.writeEnum(value.type);
        writer.writeEnum(value.flags);
        writer.writeEnum(value.priority);

        writer.writeLE(value.source);
        writer.writeLE(value.destination);
        writer.writeLE(value.sequence);

        writer.write(value.ttl);
        writer.write(value.payloadLength);

        return Result<void>::success();
    }

    template<typename Reader>
    static Result<PacketHeader> deserialize(
        Reader& reader) noexcept
    {
        PacketHeader h;

        h.version        = reader.read<uint8_t>()?;
        h.type           = reader.readEnum<PacketType>()?;
        h.flags          = reader.readEnum<PacketFlags>()?;
        h.priority       = reader.readEnum<PacketPriority>()?;

        h.source         = reader.readLE<uint16_t>()?;
        h.destination    = reader.readLE<uint16_t>()?;
        h.sequence       = reader.readLE<uint16_t>()?;

        h.ttl            = reader.read<uint8_t>()?;
        h.payloadLength  = reader.read<uint8_t>()?;

        return h;
    }
};

//==============================================================================
// AckHeader
//==============================================================================

template<>
struct SerializationTraits<AckHeader>
{
    template<typename Writer>
    static Result<void> serialize(
        Writer& writer,
        const AckHeader& value) noexcept
    {
        writer.writeLE(value.sequence);
        writer.write(value.status);

        return Result<void>::success();
    }

    template<typename Reader>
    static Result<AckHeader> deserialize(
        Reader& reader) noexcept
    {
        AckHeader h;

        h.sequence = reader.readLE<uint16_t>()?;
        h.status   = reader.read<uint8_t>()?;

        return h;
    }
};

//==============================================================================
// RouteHeader
//==============================================================================

template<>
struct SerializationTraits<RouteHeader>
{
    template<typename Writer>
    static Result<void> serialize(
        Writer& writer,
        const RouteHeader& value) noexcept
    {
        writer.writeLE(value.origin);
        writer.writeLE(value.target);

        writer.write(value.hopCount);
        writer.write(value.maxHops);

        writer.writeLE(value.metric);

        return Result<void>::success();
    }

    template<typename Reader>
    static Result<RouteHeader> deserialize(
        Reader& reader) noexcept
    {
        RouteHeader h;

        h.origin   = reader.readLE<uint16_t>()?;
        h.target   = reader.readLE<uint16_t>()?;

        h.hopCount = reader.read<uint8_t>()?;
        h.maxHops  = reader.read<uint8_t>()?;

        h.metric   = reader.readLE<uint16_t>()?;

        return h;
    }
};

//==============================================================================
// FragmentHeader
//==============================================================================

template<>
struct SerializationTraits<FragmentHeader>
{
    template<typename Writer>
    static Result<void> serialize(
        Writer& writer,
        const FragmentHeader& value) noexcept
    {
        writer.writeLE(value.messageId);

        writer.write(value.fragmentIndex);
        writer.write(value.totalFragments);

        writer.writeLE(value.fragmentSize);

        return Result<void>::success();
    }

    template<typename Reader>
    static Result<FragmentHeader> deserialize(
        Reader& reader) noexcept
    {
        FragmentHeader h;

        h.messageId      = reader.readLE<uint16_t>()?;
        h.fragmentIndex  = reader.read<uint8_t>()?;
        h.totalFragments = reader.read<uint8_t>()?;
        h.fragmentSize   = reader.readLE<uint16_t>()?;

        return h;
    }
};

//==============================================================================
// OTAHeader
//==============================================================================

template<>
struct SerializationTraits<OTAHeader>
{
    template<typename Writer>
    static Result<void> serialize(
        Writer& writer,
        const OTAHeader& value) noexcept
    {
        writer.writeLE(value.version);
        writer.writeLE(value.imageSize);
        writer.writeLE(value.imageCRC);

        writer.writeLE(value.chunkSize);
        writer.writeLE(value.totalChunks);

        writer.write(value.imageType);

        return Result<void>::success();
    }

    template<typename Reader>
    static Result<OTAHeader> deserialize(
        Reader& reader) noexcept
    {
        OTAHeader h;

        h.version     = reader.readLE<uint32_t>()?;
        h.imageSize   = reader.readLE<uint32_t>()?;
        h.imageCRC    = reader.readLE<uint32_t>()?;

        h.chunkSize   = reader.readLE<uint16_t>()?;
        h.totalChunks = reader.readLE<uint16_t>()?;

        h.imageType   = reader.read<uint8_t>()?;

        return h;
    }
};

} // namespace LoRaMesh