/******************************************************************************
 * LoRaMeshSDK - MockDataChannel.h
 * In-memory channel for unit tests and host simulation.
 ******************************************************************************/

#pragma once

#include "../../loramesh/bridge/BridgeTypes.h"
#include "../../loramesh/bridge/IDataChannel.h"
#include "../../loramesh/base/Result.h"

namespace LoRaMesh
{

class MockDataChannel final : public IDataChannel
{
public:

    explicit MockDataChannel(BridgeHop hop, bool enabled = true) noexcept
        : m_hop(hop),
          m_enabled(enabled)
    {
    }

    [[nodiscard]]
    BridgeHop hop() const noexcept override
    {
        return m_hop;
    }

    [[nodiscard]]
    bool isEnabled() const noexcept override
    {
        return m_enabled;
    }

    void setEnabled(bool enabled) noexcept
    {
        m_enabled = enabled;
    }

    Result<void> start() noexcept override
    {
        m_started = true;
        return Result<void>();
    }

    void poll() noexcept override
    {
    }

    Result<std::size_t> send(const BridgePacket& packet) noexcept override
    {
        if (!m_enabled || !m_started)
        {
            return Result<std::size_t>(ErrorCode::InvalidState);
        }

        if (!m_txQueue.push(packet))
        {
            return Result<std::size_t>(ErrorCode::BufferOverflow);
        }

        return Result<std::size_t>(packet.length);
    }

    [[nodiscard]]
    bool hasPacket() const noexcept override
    {
        return !m_rxQueue.empty();
    }

    [[nodiscard]]
    BridgePacket receive() noexcept override
    {
        BridgePacket packet{};
        m_rxQueue.pop(packet);
        return packet;
    }

    void injectRx(const BridgePacket& packet) noexcept
    {
        m_rxQueue.push(packet);
    }

    [[nodiscard]]
    bool hasTx() const noexcept
    {
        return !m_txQueue.empty();
    }

    [[nodiscard]]
    BridgePacket popTx() noexcept
    {
        BridgePacket packet{};
        m_txQueue.pop(packet);
        return packet;
    }

private:

    BridgeHop m_hop;
    bool m_enabled;
    bool m_started = false;
    BridgeQueue m_rxQueue{};
    BridgeQueue m_txQueue{};
};

} // namespace LoRaMesh
