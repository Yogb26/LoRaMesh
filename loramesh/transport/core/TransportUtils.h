/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : TransportUtils.h
 *  Description : Common transport utility functions.
 *
 ******************************************************************************/

#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{
    namespace TransportUtils
    {

        //==============================================================================
        // Address Utilities
        //==============================================================================

        [[nodiscard]]
        constexpr bool isBroadcastAddress(
            std::uint32_t address) noexcept
        {
            return address == 0xFFFFFFFFUL;
        }

        [[nodiscard]]
        constexpr bool isValidAddress(
            std::uint32_t address) noexcept
        {
            return address != 0U;
        }

        //==============================================================================
        // Size Utilities
        //==============================================================================

        template <typename T>
        [[nodiscard]]
        constexpr bool fits(
            std::size_t value) noexcept
        {
            return value <= sizeof(T);
        }

        [[nodiscard]]
        constexpr bool isPowerOfTwo(
            std::size_t value) noexcept
        {
            return value &&
                   ((value & (value - 1U)) == 0U);
        }

        template <typename T>
        [[nodiscard]]
        constexpr T clamp(
            T value,
            T minimum,
            T maximum) noexcept
        {
            return (value < minimum)
                       ? minimum
                   : (value > maximum)
                       ? maximum
                       : value;
        }

        template <typename T>
        [[nodiscard]]
        constexpr T minimum(
            T a,
            T b) noexcept
        {
            return (a < b) ? a : b;
        }

        template <typename T>
        [[nodiscard]]
        constexpr T maximum(
            T a,
            T b) noexcept
        {
            return (a > b) ? a : b;
        }

        template <typename T>
        [[nodiscard]]
        constexpr void swap(
            T &lhs,
            T &rhs) noexcept
        {
            T temp = lhs;
            lhs = rhs;
            rhs = temp;
        }

        //==============================================================================
        // Alignment
        //==============================================================================

        [[nodiscard]]
        constexpr std::size_t alignUp(
            std::size_t value,
            std::size_t alignment) noexcept
        {
            return ((value + alignment - 1U) / alignment) * alignment;
        }

        [[nodiscard]]
        constexpr std::size_t alignDown(
            std::size_t value,
            std::size_t alignment) noexcept
        {
            return (value / alignment) * alignment;
        }

        //==============================================================================
        // Timeout Utilities
        //==============================================================================

        [[nodiscard]]
        constexpr bool timeoutExpired(
            std::uint64_t now,
            std::uint64_t start,
            std::uint32_t timeoutMs) noexcept
        {
            return (now - start) >= timeoutMs;
        }

        //==============================================================================
        // RSSI Utilities
        //==============================================================================

        [[nodiscard]]
        constexpr bool hasSignal(
            std::int16_t rssi) noexcept
        {
            return rssi > -127;
        }

        [[nodiscard]]
        constexpr bool isSignalGood(
            std::int16_t rssi) noexcept
        {
            return rssi >= -70;
        }

        [[nodiscard]]
        constexpr bool isSignalWeak(
            std::int16_t rssi) noexcept
        {
            return rssi < -90;
        }

    } // namespace TransportUtils
} // namespace LoRaMesh