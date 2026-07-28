/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : ProtocolValidator.h
 *  Description : Protocol header validation.
 *
 ******************************************************************************/

#pragma once

#include "Base/Result.h"
#include "Base/Error.h"

#include "ProtocolConstants.h"
#include "PacketHeader.h"
#include "AckHeader.h"
#include "RouteHeader.h"
#include "FragmentHeader.h"
#include "OTAHeader.h"

namespace LoRaMesh
{

class ProtocolValidator
{
public:

    //==========================================================================
    // Packet Header
    //==========================================================================

    [[nodiscard]]
    static Result<void> validate(const PacketHeader& h) noexcept
    {
        if (h.version != ProtocolVersion)
            return ErrorCode::UnsupportedVersion;

        if (h.payloadLength > MaxPayloadSize)
            return ErrorCode::InvalidLength;

        if (h.ttl == 0 || h.ttl > MaxHopCount)
            return ErrorCode::InvalidValue;

        if (h.source == InvalidAddress)
            return ErrorCode::InvalidAddress;

        return Result<void>::success();
    }

    //==========================================================================
    // ACK Header
    //==========================================================================

    [[nodiscard]]
    static Result<void> validate(const AckHeader& h) noexcept
    {
        if (h.status > 1)
            return ErrorCode::InvalidValue;

        return Result<void>::success();
    }

    //==========================================================================
    // Route Header
    //==========================================================================

    [[nodiscard]]
    static Result<void> validate(const RouteHeader& h) noexcept
    {
        if (h.maxHops == 0)
            return ErrorCode::InvalidValue;

        if (h.hopCount > h.maxHops)
            return ErrorCode::InvalidValue;

        return Result<void>::success();
    }

    //==========================================================================
    // Fragment Header
    //==========================================================================

    [[nodiscard]]
    static Result<void> validate(const FragmentHeader& h) noexcept
    {
        if (h.totalFragments == 0)
            return ErrorCode::InvalidValue;

        if (h.fragmentIndex >= h.totalFragments)
            return ErrorCode::InvalidValue;

        if (h.fragmentSize == 0)
            return ErrorCode::InvalidLength;

        return Result<void>::success();
    }

    //==========================================================================
    // OTA Header
    //==========================================================================

    [[nodiscard]]
    static Result<void> validate(const OTAHeader& h) noexcept
    {
        if (h.imageSize == 0)
            return ErrorCode::InvalidLength;

        if (h.chunkSize == 0)
            return ErrorCode::InvalidLength;

        if (h.totalChunks == 0)
            return ErrorCode::InvalidLength;

        return Result<void>::success();
    }

    //==========================================================================
    // Generic Validation
    //==========================================================================

    template<typename Header>
    [[nodiscard]]
    static Result<void> validateHeader(const Header& h) noexcept
    {
        return validate(h);
    }
};

} // namespace LoRaMesh