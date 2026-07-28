/******************************************************************************
 * LoRaMeshSDK - DeviceConfig.h
 * Runtime configuration for BLE / TCP / E22 / ESP-NOW bridge nodes.
 ******************************************************************************/

#pragma once

#include "../base/DeviceIdentity.h"

#include <array>
#include <cstdint>

namespace LoRaMesh
{

inline constexpr std::size_t ConfigStringMax = 64U;

struct BLEConfig
{
    bool enabled = true;
    std::array<char, ConfigStringMax> deviceName{"LoRaMesh-GW"};
    std::array<char, ConfigStringMax> serviceUuid{"4FAFC201-1FB5-459E-8FCC-C5C9C331914B"};
    std::array<char, ConfigStringMax> configCharUuid{"BEB5483E-36E1-4688-B7F5-EA07361B26A8"};
    std::array<char, ConfigStringMax> dataCharUuid{"19B10001-E8F2-537E-4F6C-D104768A1214"};
};

struct TCPConfig
{
    bool enabled = false;
    IPv4Address host{};
    std::uint16_t port = 8080U;
};

struct E22Config
{
    bool enabled = true;
    std::uint8_t address = 1U;
    std::uint8_t channel = 23U;
    std::uint32_t baudRate = 9600U;
    std::uint8_t uartTxPin = 17U;
    std::uint8_t uartRxPin = 16U;
};

struct ESPNowConfig
{
    bool enabled = true;
    MACAddress peerMac{};
    std::uint8_t channel = 1U;
};

struct BridgeConfig
{
    bool bleToE22 = true;
    bool e22ToEspNow = true;
    bool espNowToE22 = false;
    bool e22ToBle = false;
};

struct DeviceConfig
{
    DeviceIdentity identity{};
    BLEConfig ble{};
    TCPConfig tcp{};
    E22Config e22{};
    ESPNowConfig espNow{};
    BridgeConfig bridge{};

    [[nodiscard]]
    bool isConfigured() const noexcept
    {
        return identity.isValid();
    }
};

} // namespace LoRaMesh
