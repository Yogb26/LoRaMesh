/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : FrameEncoder.cpp
 *  Description : Transport frame encoder.
 *
 ******************************************************************************/

#include "FrameEncoder.h"

#include "../error/Error.h"

#include <cstring>

namespace LoRaMesh
{
    namespace Frame
    {

        //==============================================================================
        // Encode
        //==============================================================================

        Result<void> FrameEncoder::encode(
            const std::uint8_t *payload,
            std::size_t payloadSize,
            FrameType type,
            std::uint8_t flags,
            Frame &frame) noexcept
        {
            if (payload == nullptr)
            {
                return Error::InvalidArgument;
            }

            if (payloadSize > MaxPayloadSize)
            {
                return Error::BufferOverflow;
            }

            auto result = buildHeader(frame, payloadSize, type, flags);
            if (!result)
            {
                return result;
            }

            result = appendPayload(frame, payload, payloadSize);
            if (!result)
            {
                return result;
            }

            result = appendCRC(frame);
            if (!result)
            {
                return result;
            }

            return {};
        }

        //==============================================================================
        // Build Header
        //==============================================================================

        Result<void> FrameEncoder::buildHeader(
            Frame &frame,
            std::size_t payloadSize,
            FrameType type,
            std::uint8_t flags) noexcept
        {
            frame.header.startOfFrame = Frame::SOF;

            frame.header.version = ProtocolVersion;

            frame.header.type = type;

            frame.header.flags = flags;

            frame.header.length =
                static_cast<std::uint16_t>(
                    HeaderSize +
                    payloadSize +
                    CRC16Size);

            frame.payloadSize = payloadSize;

            return {};
        }

        //==============================================================================
        // Append Payload
        //==============================================================================

        Result<void> FrameEncoder::appendPayload(
            Frame &frame,
            const std::uint8_t *payload,
            std::size_t payloadSize) noexcept
        {
            if (payloadSize > frame.payload.capacity())
            {
                return Error::BufferOverflow;
            }

            std::memcpy(
                frame.payload.data(),
                payload,
                payloadSize);

            frame.payload.resize(payloadSize);

            return {};
        }

        //==============================================================================
        // Append CRC
        //==============================================================================

        Result<void> FrameEncoder::appendCRC(
            Frame &frame) noexcept
        {
#if FRAME_ENABLE_CRC

            frame.crc =
                CRC::crc16(
                    frame.payload.data(),
                    frame.payload.size());

#else

            frame.crc = 0;

#endif

            return {};
        }

    } // namespace Frame
} // namespace LoRaMesh