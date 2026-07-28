# LoRaMesh V4

ESP32 mesh networking library by **Yogesh Borse** — frame encoding, device identity, JSON configuration, and a multi-transport bridge (BLE → E22 LoRa → ESP-NOW).

**Version:** 4.0.0  
**Include:** `#include <LoRaMeshV4.h>` (or legacy `LoRaMeshSDK.h`)

## Quick start

### PlatformIO — Unity tests

From the library root (`LoRa_Mesh_V4/`):

```bash
pio test -e esp32-test -vv
```

**16 tests** across core, application, and bridge suites. Serial monitor at **115200** baud.

### PlatformIO — examples

| Command | Example |
|---------|---------|
| `pio run -e example_basic -t upload` | Packet, frame, scheduler, heartbeat |
| `pio run -e example_frame -t upload` | Frame encode/decode round-trip |
| `pio run -e example_app -t upload` | Dispatcher, commands, service locator |
| `pio run -e example_transport -t upload` | `ITransport` mock |
| `pio run -e example_bridge_sim -t upload` | BLE→E22→ESP-NOW bridge (simulated) |
| `pio run -e example_bridge_hw -t upload` | BLE→E22→ESP-NOW bridge (hardware) |

```bash
pio device monitor -e example_bridge_sim
```

### Arduino IDE

1. Copy this folder to `Arduino/libraries/LoRaMesh V4` (or symlink).
2. Install **ESP32** board support (Espressif).
3. Open **File → Examples → LoRaMesh V4 → …**
4. Select your ESP32 board and upload.

## V4 architecture

```
Base (identity)
 ├── MACAddress, IPv4Address, IPv6Address
 ├── UUID, DeviceID, DeviceIdentity

Config
 ├── DeviceConfig
 └── JsonConfigParser

Bridge
 ├── IDataChannel
 └── TransportBridge   (BLE → E22 → ESP-NOW)

Frame / Transport / Mesh / Application layers
```

See [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md) for JSON config schema and wiring.

### JSON config example

```json
{
  "DeviceID": "NRFM123456789789",
  "UUID": "550e8400-e29b-41d4-a716-446655440000",
  "MACAddress": "AA:BB:CC:DD:EE:FF",
  "BridgeBleToE22": true,
  "BridgeE22ToEspNow": true
}
```

Send at runtime: `CONFIG:{...json...}` over BLE or TCP.

## Examples

| Folder | What it demonstrates |
|--------|----------------------|
| `examples/BasicInterfaces/` | Packet, frame, scheduler, heartbeat |
| `examples/FrameEncodeDecode/` | Frame encode/decode round-trip |
| `examples/ApplicationServices/` | Dispatcher, commands, service locator |
| `examples/TransportMock/` | `ITransport` lifecycle |
| `examples/BleE22EspNowBridge/` | Full BLE→E22→ESP-NOW pipeline |

## Tests

| Suite | Tests |
|-------|-------|
| `test_core.cpp` | FixedVector, FixedQueue, frames, Packet |
| `test_application.cpp` | Scheduler, dispatcher, commands, services |
| `test_bridge.cpp` | Identity, JSON config, bridge routing |

Transport/driver/I/O tests remain in `test/disabled/` until type-system conflicts are fully resolved.

## Project layout

```
LoRaMeshV4.h          Primary umbrella header
LoRaMeshSDK.h         Legacy alias
library.json          PlatformIO / Arduino manifest
library.properties    Arduino IDE manifest
loramesh/             Library source
examples/             Sketches + PlatformIO mains
test/                 Unity tests
docs/ARCHITECTURE.md  Bridge and config design
```

## CMake (optional, host)

```bash
cmake -B build && cmake --build build && ctest --test-dir build
```

## License

MIT — see [LICENSE](LICENSE).
