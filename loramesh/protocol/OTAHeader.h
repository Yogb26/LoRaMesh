/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : OTAHeader.h
 *  Description : OTA/Image transfer header.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{

/**
 * @brief OTA/Image transfer header.
 *
 * This header describes an image that will be transferred over
 * multiple packets.
 *
 * Serialized Size : 17 Bytes
 *
 * Byte Layout
 * -------------------------------------------------------------------------
 * Byte 0-3   : Image Version
 * Byte 4-7   : Image Size (Bytes)
 * Byte 8-11  : Image CRC32
 * Byte 12-13 : Chunk Size
 * Byte 14-15 : Total Chunks
 * Byte 16    : Image Type
 */
struct OTAHeader
{
    /**
     * @brief Image version.
     */
    uint32_t version = 1;

    /**
     * @brief Total image size in bytes.
     */
    uint32_t imageSize = 0;

    /**
     * @brief CRC32 of the complete image.
     */
    uint32_t imageCRC = 0;

    /**
     * @brief Size of each transferred chunk.
     */
    uint16_t chunkSize = 0;

    /**
     * @brief Total number of chunks.
     */
    uint16_t totalChunks = 0;

    /**
     * @brief Image type.
     *
     * 0 = Firmware
     * 1 = Filesystem
     * 2 = Configuration
     * 3 = User Data
     */
    uint8_t imageType = 0;

    //----------------------------------------------------------------------
    // Helpers
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr bool isEmpty() const noexcept
    {
        return imageSize == 0;
    }

    [[nodiscard]]
    constexpr bool hasChunks() const noexcept
    {
        return totalChunks > 0;
    }

    [[nodiscard]]
    constexpr bool isValid() const noexcept
    {
        return
            imageSize > 0 &&
            chunkSize > 0 &&
            totalChunks > 0;
    }

    [[nodiscard]]
    constexpr uint32_t expectedLastChunkSize() const noexcept
    {
        if (chunkSize == 0 || totalChunks == 0)
            return 0;

        const uint32_t used =
            static_cast<uint32_t>(chunkSize) *
            static_cast<uint32_t>(totalChunks - 1);

        return imageSize - used;
    }

    //----------------------------------------------------------------------
    // Reset
    //----------------------------------------------------------------------

    constexpr void reset() noexcept
    {
        *this = {};
    }

    //----------------------------------------------------------------------
    // Constants
    //----------------------------------------------------------------------

    static constexpr std::size_t SerializedSize = 17;
};

} // namespace LoRaMesh