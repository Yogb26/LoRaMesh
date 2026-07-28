/******************************************************************************
 * LoRaMeshSDK - IDataChannel.h
 ******************************************************************************/

#pragma once

#include "BridgeTypes.h"
#include "../base/Result.h"

namespace LoRaMesh
{

class IDataChannel
{
public:

    virtual ~IDataChannel() = default;

    [[nodiscard]]
    virtual BridgeHop hop() const noexcept = 0;

    [[nodiscard]]
    virtual bool isEnabled() const noexcept = 0;

    virtual Result<void> start() noexcept = 0;

    virtual void poll() noexcept = 0;

    virtual Result<std::size_t> send(const BridgePacket& packet) noexcept = 0;

    [[nodiscard]]
    virtual bool hasPacket() const noexcept = 0;

    [[nodiscard]]
    virtual BridgePacket receive() noexcept = 0;
};

} // namespace LoRaMesh
