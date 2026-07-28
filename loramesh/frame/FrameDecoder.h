/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : FrameDecoder.h
 *  Description : Decodes and validates transport frames.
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
// Frame Decoder
//==============================================================================

class FrameDecoder
{
public:

    FrameDecoder() = default;

    ~FrameDecoder() = default;

    /**
     * @brief Decode raw frame bytes.
     *
     * @param data Raw frame buffer.
     * @param length Buffer length.
     * @param frame Output decoded frame.
     *
     * @return Result<void>
     */
    Result<void> decode(
        const std::uint8_t* data,
        std::size_t length,
        Frame& frame) noexcept;

    /**
     * @brief Validate frame without extracting payload.
     */
    [[nodiscard]]
    Result<void> validate(
        const std::uint8_t* data,
        std::size_t length) noexcept;

private:

    //----------------------------------------------------------------------
    // Internal Helpers
    //----------------------------------------------------------------------

    Result<void> parseHeader(
        const std::uint8_t* data,
        std::size_t length,
        Frame& frame) noexcept;

    Result<void> extractPayload(
        const std::uint8_t* data,
        Frame& frame) noexcept;

    Result<void> verifyCRC(
        const Frame& frame) noexcept;

    [[nodiscard]]
    bool isValidLength(
        std::size_t length) const noexcept;

    [[nodiscard]]
    bool isValidVersion(
        std::uint8_t version) const noexcept;

    [[nodiscard]]
    bool isValidSOF(
        std::uint16_t sof) const noexcept;
};

} // namespace Frame
} // namespace LoRaMesh