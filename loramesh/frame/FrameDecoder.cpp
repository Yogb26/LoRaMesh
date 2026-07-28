/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : FrameDecoder.cpp
 *  Description : Transport frame decoder.
 *
 ******************************************************************************/

#include "FrameDecoder.h"

#include "../error/Error.h"

#include <cstring>

namespace LoRaMesh
{
    namespace Frame
    {

        //==============================================================================
        // Decode
        //==============================================================================

        Result<void> FrameDecoder::decode(
            const std::uint8_t *data,
            std::size_t length,
            Frame &frame) noexcept
        {
            if (data == nullptr)
            {
                return Error::InvalidArgument;
            }

            auto result = validate(data, length);
            if (!result)
            {
                return result;
            }

            result = parseHeader(data, length, frame);
            if (!result)
            {
                return result;
            }

            result = extractPayload(data, frame);
            if (!result)
            {
                return result;
            }

            result = verifyCRC(frame);
            if (!result)
            {
                return result;
            }

            return {};
        }

        //==============================================================================
        // Validate
        //==============================================================================

        Result<void> FrameDecoder::validate(
            const std::uint8_t *data,
            std::size_t length) noexcept
        {
            if (data == nullptr)
            {
                return Error::InvalidArgument;
            }

            if (!isValidLength(length))
            {
                return Error::InvalidLength;
            }

            return {};
        }

        //==============================================================================
        // Parse Header
        //==============================================================================

        Result<void> FrameDecoder::parseHeader(
            const std::uint8_t *data,
            std::size_t,
            Frame &frame) noexcept
        {
            std::memcpy(
                &frame.header,
                data,
                sizeof(frame.header));

            if (!isValidSOF(frame.header.startOfFrame))
            {
                return Error::InvalidFrame;
            }

            if (!isValidVersion(frame.header.version))
            {
                return Error::UnsupportedVersion;
            }

            return {};
        }

        //==============================================================================
        // Extract Payload
        //==============================================================================

        Result<void> FrameDecoder::extractPayload(
            const std::uint8_t *data,
            Frame &frame) noexcept
        {
            const std::size_t offset = HeaderSize;

            const std::size_t payloadSize =
                frame.header.length -
                HeaderSize -
                CRC16Size;

            if (payloadSize > MaxPayloadSize)
            {
                return Error::BufferOverflow;
            }

            std::memcpy(
                frame.payload.data(),
                data + offset,
                payloadSize);

            frame.payload.resize(payloadSize);

            frame.payloadSize = payloadSize;

            const std::size_t crcOffset = offset + payloadSize;

            if (crcOffset + CRC16Size > frame.header.length)
            {
                return Error::InvalidLength;
            }

            std::memcpy(
                &frame.crc,
                data + crcOffset,
                CRC16Size);

            return {};
        }

        //==============================================================================
        // Verify CRC
        //==============================================================================

        Result<void> FrameDecoder::verifyCRC(
            const Frame &frame) noexcept
        {
#if FRAME_ENABLE_CRC

            const auto crc =
                CRC::crc16(
                    frame.payload.data(),
                    frame.payload.size());

            if (crc != frame.crc)
            {
                return Error::CRCError;
            }

#endif

            return {};
        }

        //==============================================================================
        // Helpers
        //==============================================================================

        bool FrameDecoder::isValidLength(
            std::size_t length) const noexcept
        {
            return (length >= MinFrameSize) &&
                   (length <= MaxFrameSize);
        }

        bool FrameDecoder::isValidVersion(
            std::uint8_t version) const noexcept
        {
            return version == ProtocolVersion;
        }

        bool FrameDecoder::isValidSOF(
            std::uint16_t sof) const noexcept
        {
            return sof == Frame::SOF;
        }

    } // namespace Frame
} // namespace LoRaMesh
