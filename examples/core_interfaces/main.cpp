/**
 * LoRaMeshSDK - Core interfaces example
 *
 * Demonstrates frame encoding, application services, and mock transport usage.
 * Build with CMake: examples/core_interfaces
 */

#include <loramesh/application/ApplicationBase.h>
#include <loramesh/application/HeartbeatService.h>
#include <loramesh/application/MessageDispatcher.h>
#include <loramesh/frame/FrameDecoder.h>
#include <loramesh/frame/FrameEncoder.h>
#include <loramesh/packet/Packet.h>
#include <loramesh/transport/core/ITransport.h>

#include <cstdio>
#include <cstring>

using namespace LoRaMesh;
using namespace LoRaMesh::Frame;

class ConsoleApp final : public ApplicationBase
{
public:

    ConsoleApp() : ApplicationBase("CoreExample") {}

protected:

    Result<void> onStart() noexcept override
    {
        std::printf("[app] started\n");
        return {};
    }
};

class MockLoopbackTransport final : public ITransport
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
        return {};
    }

    Result<void> reset() noexcept override
    {
        m_state = TransportState::Uninitialized;
        m_connected = false;
        return {};
    }

    void poll() noexcept override {}

    Result<void> transmit(const PacketView& packet) noexcept override
    {
        m_lastTxSize = packet.size();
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
    const TransportStatistics& statistics() const noexcept override { return m_stats; }
    const TransportConfig& configuration() const noexcept override { return m_config; }
    std::size_t maximumPacketSize() const noexcept override { return m_config.maximumPacketSize; }
    std::size_t maximumPayloadSize() const noexcept override { return m_config.maximumPayloadSize; }
    bool connected() const noexcept override { return m_connected; }
    std::size_t available() const noexcept override { return 0U; }
    TransportType type() const noexcept override { return TransportType::Custom; }
    const char* name() const noexcept override { return "Loopback"; }
    void flush() noexcept override {}

    std::size_t lastTxSize() const noexcept { return m_lastTxSize; }

private:

    TransportState m_state = TransportState::Uninitialized;
    bool m_connected = false;
    TransportConfig m_config{};
    TransportStatistics m_stats{};
    std::size_t m_lastTxSize = 0U;
};

int main()
{
    std::printf("LoRaMeshSDK core example\n");

    FrameEncoder encoder;
    FrameDecoder decoder;
    Frame frame{};

    const char message[] = "LoRaMesh";
    const auto encoded = encoder.encode(
        reinterpret_cast<const std::uint8_t*>(message),
        sizeof(message) - 1U,
        FrameType::Data,
        0U,
        frame);

    if (!encoded)
    {
        std::printf("encode failed\n");
        return 1;
    }

    std::printf("frame encoded, payload=%zu bytes\n", frame.payloadSize);

    ConsoleApp app;
    app.initialize();
    app.start();
    app.update(0U);

    MockLoopbackTransport transport;
    TransportConfig config{};
    config.maximumPacketSize = 128;
    config.maximumPayloadSize = 120;
    config.queue.transmitQueueSize = 4;
    config.queue.receiveQueueSize = 4;
    transport.initialize(config);
    transport.start();

    Packet<64> packet;
    packet.append(
        reinterpret_cast<const std::uint8_t*>(message),
        sizeof(message) - 1U);
    transport.transmit(PacketView(packet));

    std::printf("transport sent %zu bytes\n", transport.lastTxSize());

    HeartbeatService heartbeat(500U);
    heartbeat.start();
    heartbeat.update(600U);
    std::printf("heartbeat sequence=%u\n", heartbeat.sequence());

    app.stop();
    return 0;
}
