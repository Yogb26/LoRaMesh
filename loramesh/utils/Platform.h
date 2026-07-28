/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : Platform.h
 *  Description : Platform detection and abstraction.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

namespace LoRaMesh
{

/******************************************************************************
 *
 * Platform Enumeration
 *
 ******************************************************************************/

/**
 * @brief Supported target platforms.
 */
enum class Platform : uint8_t
{
    Unknown = 0,

    ESP8266,

    ESP32,

    ESP32S2,

    ESP32S3,

    ESP32C3,

    ESP32C6,

    Linux,

    Windows
};

/******************************************************************************
 *
 * Architecture Enumeration
 *
 ******************************************************************************/

enum class Architecture : uint8_t
{
    Unknown = 0,

    Xtensa,

    RISCV,

    X86,

    X64,

    ARM
};

/******************************************************************************
 *
 * Endianness
 *
 ******************************************************************************/

enum class Endian : uint8_t
{
    Little,

    Big
};

/******************************************************************************
 *
 * Platform Detection
 *
 ******************************************************************************/

#if defined(CONFIG_IDF_TARGET_ESP32)

inline constexpr Platform CurrentPlatform = Platform::ESP32;

#elif defined(CONFIG_IDF_TARGET_ESP32S2)

inline constexpr Platform CurrentPlatform = Platform::ESP32S2;

#elif defined(CONFIG_IDF_TARGET_ESP32S3)

inline constexpr Platform CurrentPlatform = Platform::ESP32S3;

#elif defined(CONFIG_IDF_TARGET_ESP32C3)

inline constexpr Platform CurrentPlatform = Platform::ESP32C3;

#elif defined(CONFIG_IDF_TARGET_ESP32C6)

inline constexpr Platform CurrentPlatform = Platform::ESP32C6;

#elif defined(ESP8266)

inline constexpr Platform CurrentPlatform = Platform::ESP8266;

#elif defined(_WIN32)

inline constexpr Platform CurrentPlatform = Platform::Windows;

#elif defined(__linux__)

inline constexpr Platform CurrentPlatform = Platform::Linux;

#else

inline constexpr Platform CurrentPlatform = Platform::Unknown;

#endif

/******************************************************************************
 *
 * Architecture Detection
 *
 ******************************************************************************/

#if defined(__XTENSA__)

inline constexpr Architecture CurrentArchitecture =
    Architecture::Xtensa;

#elif defined(__riscv)

inline constexpr Architecture CurrentArchitecture =
    Architecture::RISCV;

#elif defined(_M_X64) || defined(__x86_64__)

inline constexpr Architecture CurrentArchitecture =
    Architecture::X64;

#elif defined(_M_IX86) || defined(__i386__)

inline constexpr Architecture CurrentArchitecture =
    Architecture::X86;

#elif defined(__arm__) || defined(__aarch64__)

inline constexpr Architecture CurrentArchitecture =
    Architecture::ARM;

#else

inline constexpr Architecture CurrentArchitecture =
    Architecture::Unknown;

#endif

/******************************************************************************
 *
 * Endian Detection
 *
 ******************************************************************************/

#if defined(__BYTE_ORDER__) && (__BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)

inline constexpr Endian CurrentEndian = Endian::Big;

#else

inline constexpr Endian CurrentEndian = Endian::Little;

#endif

/******************************************************************************
 *
 * Platform Helpers
 *
 ******************************************************************************/

constexpr bool IsESP() noexcept
{
    return CurrentPlatform == Platform::ESP32 ||
           CurrentPlatform == Platform::ESP32S2 ||
           CurrentPlatform == Platform::ESP32S3 ||
           CurrentPlatform == Platform::ESP32C3 ||
           CurrentPlatform == Platform::ESP32C6 ||
           CurrentPlatform == Platform::ESP8266;
}

constexpr bool IsDesktop() noexcept
{
    return CurrentPlatform == Platform::Linux ||
           CurrentPlatform == Platform::Windows;
}

constexpr bool IsXtensa() noexcept
{
    return CurrentArchitecture ==
           Architecture::Xtensa;
}

constexpr bool IsRISCV() noexcept
{
    return CurrentArchitecture ==
           Architecture::RISCV;
}

constexpr bool IsLittleEndian() noexcept
{
    return CurrentEndian ==
           Endian::Little;
}

constexpr bool IsBigEndian() noexcept
{
    return CurrentEndian ==
           Endian::Big;
}

/******************************************************************************
 *
 * Platform Strings
 *
 ******************************************************************************/

constexpr const char* PlatformName() noexcept
{
    switch (CurrentPlatform)
    {
        case Platform::ESP8266: return "ESP8266";
        case Platform::ESP32: return "ESP32";
        case Platform::ESP32S2: return "ESP32-S2";
        case Platform::ESP32S3: return "ESP32-S3";
        case Platform::ESP32C3: return "ESP32-C3";
        case Platform::ESP32C6: return "ESP32-C6";
        case Platform::Linux: return "Linux";
        case Platform::Windows: return "Windows";
        default: return "Unknown";
    }
}

constexpr const char* ArchitectureName() noexcept
{
    switch (CurrentArchitecture)
    {
        case Architecture::Xtensa: return "Xtensa";
        case Architecture::RISCV: return "RISC-V";
        case Architecture::X86: return "x86";
        case Architecture::X64: return "x64";
        case Architecture::ARM: return "ARM";
        default: return "Unknown";
    }
}

constexpr const char* EndianName() noexcept
{
    return IsLittleEndian()
        ? "Little Endian"
        : "Big Endian";
}

/******************************************************************************
 *
 * Compile-Time Features
 *
 ******************************************************************************/

inline constexpr bool kHasRTOS = IsESP();

inline constexpr bool kHasBLE = IsESP();

inline constexpr bool kHasWiFi = IsESP();

inline constexpr bool kHasLoRa = IsESP();

inline constexpr bool kHasOTA = IsESP();

inline constexpr bool kSupportsThreads = IsDesktop();

inline constexpr bool SupportsBLE = IsESP();

inline constexpr bool SupportsWiFi = IsESP();

inline constexpr bool SupportsLoRa = IsESP();

inline constexpr bool SupportsOTA =  IsESP();

} // namespace LoRaMesh