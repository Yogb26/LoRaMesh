/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : Version.h
 *  Description : SDK version information.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

namespace LoRaMesh
{

/**
 * @brief SDK semantic version.
 *
 * Example:
 *
 *  Major : 1
 *  Minor : 0
 *  Patch : 3
 *
 * Version String:
 *
 * 1.0.3
 *
 */
struct Version
{
    uint16_t major;
    uint16_t minor;
    uint16_t patch;

    //----------------------------------------------------------------------
    // Comparison
    //----------------------------------------------------------------------

    constexpr bool operator==(const Version& other) const noexcept
    {
        return major == other.major &&
               minor == other.minor &&
               patch == other.patch;
    }

    constexpr bool operator!=(const Version& other) const noexcept
    {
        return !(*this == other);
    }

    constexpr bool operator<(const Version& other) const noexcept
    {
        if (major != other.major)
        {
            return major < other.major;
        }

        if (minor != other.minor)
        {
            return minor < other.minor;
        }

        return patch < other.patch;
    }

    constexpr bool operator>(const Version& other) const noexcept
    {
        return other < *this;
    }

    constexpr bool operator<=(const Version& other) const noexcept
    {
        return !(*this > other);
    }

    constexpr bool operator>=(const Version& other) const noexcept
    {
        return !(*this < other);
    }

    //----------------------------------------------------------------------
    // Utilities
    //----------------------------------------------------------------------

    /**
     * @brief Packs version into a 32-bit integer.
     *
     * Format:
     *
     * 0xMMMMNNPP
     *
     * Major = 16 bits
     * Minor = 8 bits
     * Patch = 8 bits
     */
    constexpr uint32_t packed() const noexcept
    {
        return (static_cast<uint32_t>(major) << 16) |
               (static_cast<uint32_t>(minor) << 8)  |
               (static_cast<uint32_t>(patch));
    }

};

/******************************************************************************
 *
 * SDK Version
 *
 ******************************************************************************/

inline constexpr uint16_t SDK_VERSION_MAJOR = 4;
inline constexpr uint16_t SDK_VERSION_MINOR = 0;
inline constexpr uint16_t SDK_VERSION_PATCH = 0;

/**
 * @brief Current SDK Version.
 */
inline constexpr Version SDKVersion
{
    SDK_VERSION_MAJOR,
    SDK_VERSION_MINOR,
    SDK_VERSION_PATCH
};

/******************************************************************************
 *
 * Version API
 *
 ******************************************************************************/

/**
 * @brief Returns the SDK version.
 */
const Version& GetVersion() noexcept;

/**
 * @brief Returns version string.
 *
 * Example:
 *
 * 0.1.0
 */
const char* GetVersionString() noexcept;

/**
 * @brief Returns compiler information.
 *
 * Example:
 *
 * GCC 14.2.0
 *
 * Clang 18
 *
 * ESP-IDF GCC
 */
const char* GetCompilerString() noexcept;

/**
 * @brief Returns build date.
 *
 * Example:
 *
 * Jul 20 2026
 */
const char* GetBuildDate() noexcept;

/**
 * @brief Returns build time.
 *
 * Example:
 *
 * 10:42:18
 */
const char* GetBuildTime() noexcept;

/**
 * @brief Returns Git commit hash.
 *
 * If unavailable:
 *
 * "Unknown"
 */
const char* GetGitHash() noexcept;

/**
 * @brief Returns Git branch.
 */
const char* GetGitBranch() noexcept;

/******************************************************************************
 *
 * Helper Functions
 *
 ******************************************************************************/

/**
 * @brief Checks whether the supplied version is compatible.
 *
 * Compatibility Rule:
 *
 * Same Major Version
 *
 * Example:
 *
 * 1.2.0  <-- compatible with
 * 1.9.8
 *
 * but not
 *
 * 2.0.0
 */
constexpr bool IsCompatible(const Version& version) noexcept
{
    return version.major == SDKVersion.major;
}

/**
 * @brief Checks if the supplied version is newer.
 */
constexpr bool IsNewer(const Version& version) noexcept
{
    return version > SDKVersion;
}

/**
 * @brief Checks if the supplied version is older.
 */
constexpr bool IsOlder(const Version& version) noexcept
{
    return version < SDKVersion;
}

} // namespace LoRaMesh