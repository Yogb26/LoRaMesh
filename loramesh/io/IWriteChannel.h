/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : IWriteChannel.h
 * Description : Abstract byte output channel.
 *
 * SPDX-License-Identifier: MIT
 *
 ******************************************************************************/

#pragma once

#include <loramesh/base/Result.h>
#include <loramesh/base/Span.h>
#include <loramesh/base/Types.h>

namespace LoRaMesh
{

/**
 * @brief Abstract byte output interface.
 *
 * A write channel provides sequential byte output.
 *
 * Implementations include:
 *  - UART
 *  - TCP Socket
 *  - BLE
 *  - USB CDC
 *  - MockByteChannel
 */
class IWriteChannel
{
public:

    virtual ~IWriteChannel() = default;

    /**
     * @brief Write bytes.
     *
     * Writes up to data.size() bytes.
     *
     * The returned value is the actual number of bytes written.
     *
     * Partial writes are NOT considered an error.
     */
    [[nodiscard]]
    virtual Result<Size>
    write(ConstByteSpan data) noexcept = 0;

    /**
     * @brief Write a single byte.
     */
    [[nodiscard]]
    virtual Result<void>
    writeByte(Byte value) noexcept = 0;

    /**
     * @brief Flush pending output.
     *
     * Blocks until all queued bytes are transmitted.
     */
    [[nodiscard]]
    virtual Result<void>
    flush() noexcept = 0;

    /**
     * @brief Returns true if writing is currently possible.
     */
    [[nodiscard]]
    virtual bool
    isWritable() const noexcept = 0;
};

} // namespace LoRaMesh