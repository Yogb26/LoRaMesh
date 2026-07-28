/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : BuildInfo.h
 *  Description : Build and firmware information.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

#include "Compiler.h"
#include "Platform.h"
#include "Version.h"

namespace LoRaMesh
{

/**
 * @brief Complete firmware build information.
 *
 * This structure contains compile-time metadata about the SDK and
 * firmware build. It can be transmitted over diagnostics, BLE, MQTT,
 * or displayed on a CLI or web dashboard.
 */
struct BuildInfo
{
    //----------------------------------------------------------------------
    // SDK
    //----------------------------------------------------------------------

    Version sdkVersion;

    //----------------------------------------------------------------------
    // Build Information
    //----------------------------------------------------------------------

    const char* buildDate;
    const char* buildTime;

    const char* compiler;

    const char* gitHash;

    const char* gitBranch;

    const char* buildType;

    //----------------------------------------------------------------------
    // Platform
    //----------------------------------------------------------------------

    Platform platform;

    Architecture architecture;

    Endian endian;

    //----------------------------------------------------------------------
    // Features
    //----------------------------------------------------------------------

    bool hasRTOS;

    bool hasBLE;

    bool hasWiFi;

    bool hasOTA;

    bool hasLoRa;

    bool supportsThreads;

};

/******************************************************************************
 *
 * Build Information API
 *
 ******************************************************************************/

/**
 * @brief Returns complete build information.
 *
 * This function never allocates memory and always returns the same
 * compile-time generated object.
 */
const BuildInfo& GetBuildInfo() noexcept;

/******************************************************************************
 *
 * Convenience API
 *
 ******************************************************************************/

/**
 * @brief Returns SDK version.
 */
inline constexpr Version SDK() noexcept
{
    return SDKVersion;
}

/**
 * @brief Returns compiler name.
 */
inline const char* Compiler() noexcept
{
    return GetCompilerString();
}

/**
 * @brief Returns build date.
 */
inline const char* BuildDate() noexcept
{
    return GetBuildDate();
}

/**
 * @brief Returns build time.
 */
inline const char* BuildTime() noexcept
{
    return GetBuildTime();
}

/**
 * @brief Returns Git hash.
 */
inline const char* GitHash() noexcept
{
    return GetGitHash();
}

/**
 * @brief Returns Git branch.
 */
inline const char* GitBranch() noexcept
{
    return GetGitBranch();
}

/**
 * @brief Returns current platform.
 */
inline constexpr Platform PlatformType() noexcept
{
    return CurrentPlatform;
}

/**
 * @brief Returns current architecture.
 */
inline constexpr Architecture ArchitectureType() noexcept
{
    return CurrentArchitecture;
}

/**
 * @brief Returns current endian.
 */
inline constexpr Endian EndianType() noexcept
{
    return CurrentEndian;
}

/******************************************************************************
 *
 * Feature Queries
 *
 ******************************************************************************/

inline constexpr bool HasBLE() noexcept
{
    return SupportsBLE;
}

inline constexpr bool HasWiFi() noexcept
{
    return SupportsWiFi;
}

inline constexpr bool HasOTA() noexcept
{
    return SupportsOTA;
}

inline constexpr bool HasLoRa() noexcept
{
    return SupportsLoRa;
}

inline constexpr bool HasRTOS() noexcept
{
    return kHasRTOS;
}

inline constexpr bool IsDesktopBuild() noexcept
{
    return kSupportsThreads;
}

} // namespace LoRaMesh