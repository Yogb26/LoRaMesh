/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : IReadChannel.h
 * Description : Abstract byte input channel.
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
 * @brief Abstract byte input interface.
 *
 * A read channel provides sequential access to incoming bytes.
 *
 * Implementations include:
 *  - UART
 *  - TCP socket
 *  - BLE stream
 *  - USB CDC
 *  - MockByteChannel
 */
class IReadChannel
{
public:

    virtual ~IReadChannel() = default;

    /**
     * @brief Read bytes into the supplied buffer.
     *
     * Reads up to buffer.size() bytes.
     * The returned value is the actual number of bytes read.
     *
     * Returning fewer bytes than requested is NOT an error.
     */
    [[nodiscard]]
    virtual Result<Size>
    read(ByteSpan buffer) noexcept = 0;

    /**
     * @brief Read one byte without removing it.
     */
    [[nodiscard]]
    virtual Result<Byte>
    peek() noexcept = 0;

    /**
     * @brief Number of bytes immediately available.
     */
    [[nodiscard]]
    virtual Size
    bytesAvailable() const noexcept = 0;

    /**
     * @brief Returns true if reading is currently possible.
     */
    [[nodiscard]]
    virtual bool
    isReadable() const noexcept = 0;
};

} // namespace LoRaMesh