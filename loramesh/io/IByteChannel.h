/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : IByteChannel.h
 * Description : Abstract bidirectional byte channel.
 *
 * SPDX-License-Identifier: MIT
 *
 ******************************************************************************/

#pragma once

#include <loramesh/base/Result.h>
#include <loramesh/io/ChannelTypes.h>
#include <loramesh/io/IReadChannel.h>
#include <loramesh/io/IWriteChannel.h>

namespace LoRaMesh
{

/**
 * @brief Abstract bidirectional byte channel.
 *
 * Base interface for all communication devices.
 *
 * Examples:
 *  - UART
 *  - USB CDC
 *  - TCP Socket
 *  - BLE
 *  - Mock Channel
 */
class IByteChannel :
    public IReadChannel,
    public IWriteChannel
{
public:

    virtual ~IByteChannel() = default;

    /**
     * @brief Open the channel.
     */
    [[nodiscard]]
    virtual Result<void>
    open() noexcept = 0;

    /**
     * @brief Close the channel.
     */
    [[nodiscard]]
    virtual Result<void>
    close() noexcept = 0;

    /**
     * @brief Returns true if the channel is open.
     */
    [[nodiscard]]
    virtual bool
    isOpen() const noexcept = 0;

    /**
     * @brief Current channel state.
     */
    [[nodiscard]]
    virtual ChannelState
    state() const noexcept = 0;

    /**
     * @brief Channel capabilities.
     */
    [[nodiscard]]
    virtual ChannelCapabilities
    capabilities() const noexcept = 0;
};

} // namespace LoRaMesh