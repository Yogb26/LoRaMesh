/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : FrameEncoder.h
 *  Description : Encodes payload into transport frame.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "FrameTypes.h"
#include "FrameConfig.h"
#include "FrameCRC.h"

#include "../error/Result.h"

namespace LoRaMesh
{
    namespace Frame
    {

        //==============================================================================
        // Frame Encoder
        //==============================================================================

        class FrameEncoder
        {
        public:
            FrameEncoder() = default;

            ~FrameEncoder() = default;

            //----------------------------------------------------------------------
            // Encode
            //----------------------------------------------------------------------

            /**
             * @brief Encode payload into transport frame.
             *
             * @param payload      Payload buffer.
             * @param payloadSize  Payload length.
             * @param type         Frame type.
             * @param flags        Frame flags.
             * @param frame        Output frame.
             *
             * @return Result<void>
             */
            Result<void> encode(
                const std::uint8_t *payload,
                std::size_t payloadSize,
                FrameType type,
                std::uint8_t flags,
                Frame &frame) noexcept;

            //----------------------------------------------------------------------
            // Utilities
            //----------------------------------------------------------------------

            [[nodiscard]]
            constexpr std::size_t maxPayloadSize() const noexcept
            {
                return MaxPayloadSize;
            }

            [[nodiscard]]
            constexpr std::size_t maxFrameSize() const noexcept
            {
                return MaxFrameSize;
            }

        private:
            //----------------------------------------------------------------------
            // Helpers
            //----------------------------------------------------------------------

            Result<void> buildHeader(
                Frame &frame,
                std::size_t payloadSize,
                FrameType type,
                std::uint8_t flags) noexcept;

            Result<void> appendPayload(
                Frame &frame,
                const std::uint8_t *payload,
                std::size_t payloadSize) noexcept;

            Result<void> appendCRC(
                Frame &frame) noexcept;
        };

    } // namespace Frame
} // namespace LoRaMesh