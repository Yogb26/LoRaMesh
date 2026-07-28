/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : RetryEntry.h
 *  Description : Retry scheduler entry definition.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

namespace LoRaMesh
{

    //==============================================================================
    // Retry Entry
    //==============================================================================

    /**
     * @brief Represents a pending retry operation.
     */
    struct RetryEntry
    {
        /// Unique packet/request identifier.
        std::uint32_t id = 0;

        /// Timestamp when retry was scheduled (ms).
        std::uint64_t timestamp = 0;

        /// Retry timeout (ms).
        std::uint32_t timeout = 0;

        /// Number of retry attempts already performed.
        std::uint8_t retryCount = 0;

        /// Maximum permitted retry attempts.
        std::uint8_t maximumRetries = 0;

        /// Entry currently active.
        bool active = false;

        //--------------------------------------------------------------------------
        // Utilities
        //--------------------------------------------------------------------------

        /**
         * @brief Reset entry to default state.
         */
        constexpr void reset() noexcept
        {
            id = 0;
            timestamp = 0;
            timeout = 0;
            retryCount = 0;
            maximumRetries = 0;
            active = false;
        }

        /**
         * @brief Returns true if entry is valid.
         */
        [[nodiscard]]
        constexpr bool valid() const noexcept
        {
            return active;
        }

        /**
         * @brief Returns true if retry limit reached.
         */
        [[nodiscard]]
        constexpr bool exhausted() const noexcept
        {
            return retryCount >= maximumRetries;
        }

        /**
         * @brief Increment retry counter.
         */
        constexpr void increment() noexcept
        {
            if (retryCount < 0xFF)
            {
                ++retryCount;
            }
        }
    };

    //==============================================================================
    // Comparison Operators
    //==============================================================================

    [[nodiscard]]
    constexpr bool operator==(
        const RetryEntry &lhs,
        const RetryEntry &rhs) noexcept
    {
        return lhs.id == rhs.id;
    }

    [[nodiscard]]
    constexpr bool operator!=(
        const RetryEntry &lhs,
        const RetryEntry &rhs) noexcept
    {
        return !(lhs == rhs);
    }

} // namespace LoRaMesh