/**
 * @file MockTransport.h
 * @brief Minimal loopback ITransport for examples (no hardware required).
 */

#pragma once

#include <loramesh/error/Error.h>
#include <loramesh/packet/Packet.h>
#include <loramesh/transport/core/ITransport.h>
#include <loramesh/transport/core/TransportConfig.h>

namespace LoRaMesh
{

class MockTransport final : public ITransport
{
public:

    Result<void> initialize(const TransportConfig& config) noexcept override
    {
        m_config = config;
        m_state = TransportState::Ready;
        return {};
    }

    Result<void> start() noexcept override
    {
        m_connected = true;
        return {};
    }

    Result<void> stop() noexcept override
    {
        m_connected = false;
        m_state = TransportState::Stopped;
        return {};
    }

    Result<void> reset() noexcept override
    {
        m_txCount = 0U;
        m_state = TransportState::Uninitialized;
        m_connected = false;
        return {};
    }

    void poll() noexcept override {}

    Result<void> transmit(const PacketView& packet) noexcept override
    {
        if (!ready())
        {
            return Error::InvalidState;
        }

        m_lastTxSize = packet.size();
        ++m_txCount;
        return {};
    }

protected:

    Result<std::size_t> receive(PacketView&) noexcept override
    {
        return Error::BufferUnderflow;
    }

public:

    TransportState state() const noexcept override { return m_state; }

    TransportCapability capabilities() const noexcept override
    {
        return TransportCapability::Tx | TransportCapability::Rx;
    }

    const TransportStatistics& statistics() const noexcept override
    {
        return m_stats;
    }

    const TransportConfig& configuration() const noexcept override
    {
        return m_config;
    }

    std::size_t maximumPacketSize() const noexcept override
    {
        return m_config.maximumPacketSize;
    }

    std::size_t maximumPayloadSize() const noexcept override
    {
        return m_config.maximumPayloadSize;
    }

    bool connected() const noexcept override { return m_connected; }
    std::size_t available() const noexcept override { return 0U; }
    TransportType type() const noexcept override { return TransportType::Custom; }
    const char* name() const noexcept override { return "MockTransport"; }
    void flush() noexcept override {}

    std::size_t txCount() const noexcept { return m_txCount; }
    std::size_t lastTxSize() const noexcept { return m_lastTxSize; }

private:

    TransportState m_state = TransportState::Uninitialized;
    bool m_connected = false;
    TransportConfig m_config{};
    TransportStatistics m_stats{};
    std::size_t m_txCount = 0U;
    std::size_t m_lastTxSize = 0U;
};

} // namespace LoRaMesh
