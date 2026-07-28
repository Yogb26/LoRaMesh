# Changelog

All notable changes to LoRaMesh V4 are documented in this file.

## [4.0.0] - 2026-07-28

### Added

- **LoRaMesh V4** branding and `LoRaMeshV4.h` umbrella header
- Base identity layer: `DeviceID`, `UUID`, `MACAddress`, `IPv4Address`, `IPv6Address`, `DeviceIdentity`
- JSON device configuration via `DeviceConfig` and `JsonConfigParser`
- Transport bridge: BLE → E22 → ESP-NOW (`TransportBridge`, `IDataChannel`)
- ESP32 channel adapters: BLE, TCP, E22 UART, ESP-NOW
- Example `BleE22EspNowBridge` (simulation + hardware PlatformIO envs)
- Unity tests for identity, JSON config, and bridge routing
- `library.properties` for Arduino IDE
- Architecture documentation in `docs/ARCHITECTURE.md`
- `huge_app.csv` partition table for full BLE+WiFi builds

### Changed

- Library renamed from LoRaMeshSDK **0.1.0-alpha** to **LoRaMesh V4 4.0.0**
- `LoRaMeshSDK.h` retained as backward-compatible alias to `LoRaMeshV4.h`
- Default Arduino build includes identity, config, and bridge sources
- CMake library sources expanded to match core V4 modules

### Fixed

- Empty/broken config headers (`PlatformConfig.h`, `ConfigValidation.h`, etc.)
- Missing driver stubs (`BLEDriver`, `TCPDriver`, `ESPNowDriver`)
- Missing TCP transport helpers (`TCPLinkMonitor`, `TCPRetryScheduler`, `TCPValidator`)
- `drivers/DriverBase.h` shim for include path compatibility
- `FrameChecksum.h` alias to `FrameCRC`
