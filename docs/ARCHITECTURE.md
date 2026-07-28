# LoRaMesh V4 — BLE → E22 → ESP-NOW Bridge Architecture

## Overview

This bridge forwards payloads across three radio interfaces on an ESP32 gateway:

```
[Phone / BLE client] --BLE--> [ESP32 Gateway] --UART/E22--> [Remote LoRa node]
                                      |
                                      +--ESP-NOW--> [ESP32 peer]
```

Configuration and identity are applied over **BLE** or **TCP** using a **JSON string**.

## Layer Model

```
Base (identity)
 ├── MACAddress
 ├── IPv4Address
 ├── IPv6Address
 ├── UUID
 ├── DeviceID
 └── DeviceIdentity (aggregate)

Config
 ├── DeviceConfig
 └── JsonConfigParser

Bridge
 ├── BridgePacket / BridgeHop
 ├── IDataChannel
 └── TransportBridge
```

## Identity (Base)

| Type | Example | Header |
|------|---------|--------|
| DeviceID | `NRFM123456789789` | `loramesh/base/DeviceID.h` |
| UUID | `550e8400-e29b-41d4-a716-446655440000` | `loramesh/base/UUID.h` |
| MACAddress | `AA:BB:CC:DD:EE:FF` | `loramesh/base/MACAddress.h` |
| IPv4Address | `192.168.1.100` | `loramesh/base/IPv4Address.h` |
| IPv6Address | `fe80::1` | `loramesh/base/IPv6Address.h` |

`DeviceIdentity` groups all five fields for runtime use.

## JSON Configuration

Send a JSON object over BLE (config characteristic) or TCP (newline-terminated line).

### Example

```json
{
  "DeviceID": "NRFM123456789789",
  "UUID": "550e8400-e29b-41d4-a716-446655440000",
  "MACAddress": "AA:BB:CC:DD:EE:FF",
  "IPv4Address": "192.168.1.100",
  "IPv6Address": "fe80::1",
  "BLEEnabled": true,
  "BLEDeviceName": "LoRaMesh-GW",
  "TCPEnabled": false,
  "TCPHost": "192.168.1.1",
  "TCPPort": 8080,
  "E22Enabled": true,
  "E22Address": 1,
  "E22Channel": 23,
  "E22BaudRate": 9600,
  "ESPNowEnabled": true,
  "ESPNowPeerMAC": "FF:FF:FF:FF:FF:FF",
  "ESPNowChannel": 1,
  "BridgeBleToE22": true,
  "BridgeE22ToEspNow": true
}
```

### Apply config at runtime

Prefix the JSON with `CONFIG:` on BLE or TCP:

```
CONFIG:{"DeviceID":"NRFM123456789789","BridgeBleToE22":true}
```

The gateway responds with the full merged configuration JSON.

## Bridge Routing

| Source | Default route | Flag |
|--------|---------------|------|
| BLE | E22 | `BridgeBleToE22` |
| E22 | ESP-NOW | `BridgeE22ToEspNow` |
| ESP-NOW | E22 (optional) | `espNowToE22` in `BridgeConfig` |
| E22 | BLE (optional) | `e22ToBle` in `BridgeConfig` |

`TransportBridge::poll()` reads each enabled channel, handles config payloads, and forwards data packets.

## Channel Adapters (ESP32)

| Channel | Class | Interface |
|---------|-------|-----------|
| BLE | `BLEConfigChannel` | GATT write/notify |
| TCP | `TCPConfigChannel` | WiFi client, line-based |
| E22 | `E22UartChannel` | UART to Ebyte E22 |
| ESP-NOW | `ESPNowChannel` | `esp_now` API |

For host/unit testing, use `examples/common/MockDataChannel.h`.

## Build & Test

```bash
# Unit tests (bridge + identity + JSON)
pio test -e esp32-test -vv

# Simulated pipeline on ESP32 (no hardware)
pio run -e example_bridge_sim -t upload
pio device monitor

# Hardware bridge (BLE + UART E22 + ESP-NOW)
pio run -e example_bridge_hw -t upload
pio device monitor
```

## Hardware Wiring (E22)

| ESP32 | E22 |
|-------|-----|
| GPIO17 (TX) | RX |
| GPIO16 (RX) | TX |
| GND | GND |
| 3.3V | VCC |

Adjust pins in JSON (`E22BaudRate`, UART pins in `DeviceConfig::E22Config`).

## Recommended Test Flow

1. Flash `example_bridge_sim` and confirm serial log shows BLE → E22 → ESP-NOW simulation.
2. Run `pio test -e esp32-test` to validate JSON parsing and bridge routing.
3. Flash `example_bridge_hw`, connect E22 and a second ESP32 ESP-NOW peer.
4. Use a BLE app to write data to the data characteristic; verify E22 UART output and ESP-NOW receive on the peer.
5. Send `CONFIG:{...}` over BLE to change `DeviceID`, peer MAC, or routing flags.
