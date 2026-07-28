#pragma once

#include <loramesh/error/Error.h>
#include <loramesh/transport/core/ITransport.h>
#include <loramesh/packet/Packet.h>

#include <array>
#include <cstring>
#include <queue>
#include <vector>

namespace LoRaMesh::Test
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
        m_state = TransportState::Ready;
        m_connected = true;
        return {};
    }

    Result<void> stop() noexcept override
    {
        m_state = TransportState::Stopped;
        m_connected = false;
        return {};
    }

    Result<void> reset() noexcept override
    {
        m_rxQueue = {};
        m_txLog.clear();
        m_state = TransportState::Uninitialized;
        m_connected = false;
        return {};
    }

    void poll() noexcept override
    {
    }

    Result<void> transmit(const PacketView& packet) noexcept override
    {
        if (!ready())
        {
            return Error::InvalidState;
        }

        std::vector<std::uint8_t> copy(packet.data(), packet.data() + packet.size());
        m_txLog.push_back(std::move(copy));
        return {};
    }

protected:

    Result<std::size_t> receive(PacketView& view) noexcept override
    {
        if (m_rxQueue.empty())
        {
            return Error::BufferUnderflow;
        }

        const auto& front = m_rxQueue.front();
        const std::size_t toCopy = std::min(view.capacity(), front.size());

        if (toCopy > 0U)
        {
            std::memcpy(view.data(), front.data(), toCopy);
        }

        view.resize(toCopy);
        m_rxQueue.pop();
        return toCopy;
    }

public:

    TransportState state() const noexcept override
    {
        return m_state;
    }

    TransportCapability capabilities() const noexcept override
    {
        return TransportCapability::Tx |
               TransportCapability::Rx |
               TransportCapability::Broadcast;
    }

    const TransportStatistics& statistics() const noexcept override
    {
        return m_statistics;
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

    bool connected() const noexcept override
    {
        return m_connected;
    }

    std::size_t available() const noexcept override
    {
        return m_rxQueue.size();
    }

    TransportType type() const noexcept override
    {
        return TransportType::Custom;
    }

    const char* name() const noexcept override
    {
        return "MockTransport";
    }

    void flush() noexcept override
    {
        m_rxQueue = {};
    }

    void enqueueRx(const std::uint8_t* data, std::size_t length)
    {
        std::vector<std::uint8_t> packet(data, data + length);
        m_rxQueue.push(std::move(packet));
    }

    [[nodiscard]]
    std::size_t txCount() const noexcept
    {
        return m_txLog.size();
    }

private:

    TransportState m_state = TransportState::Uninitialized;
    bool m_connected = false;
    TransportConfig m_config{};
    TransportStatistics m_statistics{};
    std::queue<std::vector<std::uint8_t>> m_rxQueue;
    std::vector<std::vector<std::uint8_t>> m_txLog;
};

} // namespace LoRaMesh::Test
