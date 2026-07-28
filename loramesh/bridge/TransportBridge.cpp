/******************************************************************************
 * LoRaMeshSDK - TransportBridge.cpp
 ******************************************************************************/

#include "TransportBridge.h"
#include "../config/JsonConfigParser.h"

#include <cstring>

namespace LoRaMesh
{

namespace
{

constexpr char ConfigPrefix[] = "CONFIG:";

} // namespace

TransportBridge::TransportBridge(IDataChannel& ble,
                                 IDataChannel& tcp,
                                 IDataChannel& e22,
                                 IDataChannel& espNow) noexcept
    : m_ble(ble),
      m_tcp(tcp),
      m_e22(e22),
      m_espNow(espNow)
{
}

Result<void> TransportBridge::applyConfig(const DeviceConfig& config) noexcept
{
    m_config = config;
    return Result<void>();
}

Result<void> TransportBridge::start() noexcept
{
    if (m_config.ble.enabled)
    {
        const auto result = m_ble.start();
        if (!result)
        {
            return result;
        }
    }

    if (m_config.tcp.enabled)
    {
        const auto result = m_tcp.start();
        if (!result)
        {
            return result;
        }
    }

    if (m_config.e22.enabled)
    {
        const auto result = m_e22.start();
        if (!result)
        {
            return result;
        }
    }

    if (m_config.espNow.enabled)
    {
        const auto result = m_espNow.start();
        if (!result)
        {
            return result;
        }
    }

    return Result<void>();
}

void TransportBridge::poll() noexcept
{
    IDataChannel* channels[] = {&m_ble, &m_tcp, &m_e22, &m_espNow};

    for (IDataChannel* channel : channels)
    {
        if (!channel->isEnabled())
        {
            continue;
        }

        channel->poll();

        while (channel->hasPacket())
        {
            const BridgePacket packet = channel->receive();
            if (isConfigPayload(packet))
            {
                handleConfigJson(channel->hop(), packet);
                continue;
            }

            routePacket(packet);
        }
    }
}

bool TransportBridge::isConfigPayload(const BridgePacket& packet) const noexcept
{
    if (packet.length < sizeof(ConfigPrefix))
    {
        return false;
    }

    return std::memcmp(packet.payload.data(), ConfigPrefix, sizeof(ConfigPrefix) - 1U) == 0;
}

void TransportBridge::handleConfigJson(BridgeHop source, const BridgePacket& packet) noexcept
{
    const char* json = reinterpret_cast<const char*>(packet.payload.data()) + (sizeof(ConfigPrefix) - 1U);
    JsonConfigParser::applyPatch(m_config, json);

    char response[512]{};
    if (JsonConfigParser::serialize(m_config, response, sizeof(response)))
    {
        BridgePacket ack{};
        ack.source = source;
        ack.destination = source;
        ack.length = std::strlen(response);
        if (ack.length <= BridgeMaxPayload)
        {
            std::memcpy(ack.payload.data(), response, ack.length);

            switch (source)
            {
            case BridgeHop::BLE:
                m_ble.send(ack);
                break;
            case BridgeHop::TCP:
                m_tcp.send(ack);
                break;
            default:
                break;
            }
        }
    }
}

void TransportBridge::routePacket(const BridgePacket& packet) noexcept
{
    BridgePacket outbound = packet;

    switch (packet.source)
    {
    case BridgeHop::BLE:
        if (m_config.bridge.bleToE22 && m_e22.isEnabled())
        {
            outbound.destination = BridgeHop::E22;
            if (m_e22.send(outbound))
            {
                ++m_forwardedCount;
            }
        }
        break;

    case BridgeHop::E22:
        if (m_config.bridge.e22ToEspNow && m_espNow.isEnabled())
        {
            outbound.destination = BridgeHop::ESPNow;
            if (m_espNow.send(outbound))
            {
                ++m_forwardedCount;
            }
        }
        if (m_config.bridge.e22ToBle && m_ble.isEnabled())
        {
            outbound.destination = BridgeHop::BLE;
            if (m_ble.send(outbound))
            {
                ++m_forwardedCount;
            }
        }
        break;

    case BridgeHop::ESPNow:
        if (m_config.bridge.espNowToE22 && m_e22.isEnabled())
        {
            outbound.destination = BridgeHop::E22;
            if (m_e22.send(outbound))
            {
                ++m_forwardedCount;
            }
        }
        break;

    default:
        break;
    }
}

} // namespace LoRaMesh
