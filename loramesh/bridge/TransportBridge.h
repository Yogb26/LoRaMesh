/******************************************************************************
 * LoRaMeshSDK - TransportBridge.h
 * Routes data: BLE -> E22 -> ESP-NOW (configurable).
 ******************************************************************************/

#pragma once

#include "BridgeTypes.h"
#include "IDataChannel.h"
#include "../config/DeviceConfig.h"
#include "../base/Result.h"

namespace LoRaMesh
{

class TransportBridge
{
public:

    TransportBridge(IDataChannel& ble,
                    IDataChannel& tcp,
                    IDataChannel& e22,
                    IDataChannel& espNow) noexcept;

    Result<void> applyConfig(const DeviceConfig& config) noexcept;

    [[nodiscard]]
    const DeviceConfig& config() const noexcept
    {
        return m_config;
    }

    Result<void> start() noexcept;

    void poll() noexcept;

    [[nodiscard]]
    std::uint32_t forwardedCount() const noexcept
    {
        return m_forwardedCount;
    }

private:

    void routePacket(const BridgePacket& packet) noexcept;

    void handleConfigJson(BridgeHop source, const BridgePacket& packet) noexcept;

    [[nodiscard]]
    bool isConfigPayload(const BridgePacket& packet) const noexcept;

    IDataChannel& m_ble;
    IDataChannel& m_tcp;
    IDataChannel& m_e22;
    IDataChannel& m_espNow;
    DeviceConfig m_config{};
    std::uint32_t m_forwardedCount = 0U;
};

} // namespace LoRaMesh
