/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : RetryPolicy.h
 *  Description : Generic retry policy definitions.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

namespace LoRaMesh
{

    //==============================================================================
    // Retry Strategy
    //==============================================================================

    /**
     * @brief Retry delay calculation strategy.
     */
    enum class RetryStrategy : std::uint8_t
    {
        None = 0,

        /// Constant delay.
        Fixed,

        /// Delay increases linearly.
        Linear,

        /// Delay doubles every retry.
        Exponential
    };

    //==============================================================================
    // Retry Policy
    //==============================================================================

    /**
     * @brief Generic retry policy used by all transports.
     */
    struct RetryPolicy
    {
        /// Retry strategy.
        RetryStrategy strategy = RetryStrategy::Fixed;

        /// Maximum retry attempts.
        std::uint8_t maximumRetries = 3;

        /// Initial retry delay (ms).
        std::uint32_t initialDelayMs = 100;

        /// Maximum delay (ms).
        std::uint32_t maximumDelayMs = 5000;

        /// Require acknowledgement.
        bool acknowledgementRequired = true;

        /// Enable retry.
        bool enabled = true;

        //----------------------------------------------------------------------
        // Utilities
        //----------------------------------------------------------------------

        constexpr void reset() noexcept
        {
            strategy = RetryStrategy::Fixed;
            maximumRetries = 3;
            initialDelayMs = 100;
            maximumDelayMs = 5000;
            acknowledgementRequired = true;
            enabled = true;
        }

        [[nodiscard]]
        constexpr bool valid() const noexcept
        {
            return enabled &&
                   maximumRetries > 0 &&
                   initialDelayMs > 0 &&
                   maximumDelayMs >= initialDelayMs;
        }

        /**
         * @brief Calculate retry delay.
         *
         * @param retry Current retry count (0-based)
         * @return Delay in milliseconds
         */
        [[nodiscard]]
        constexpr std::uint32_t delay(
            std::uint8_t retry) const noexcept
        {
            switch (strategy)
            {
            case RetryStrategy::Fixed:
                return initialDelayMs;

            case RetryStrategy::Linear:
            {
                const std::uint32_t value =
                    initialDelayMs * (retry + 1U);

                return value > maximumDelayMs ? maximumDelayMs : value;
            }

            case RetryStrategy::Exponential:
            {
                std::uint32_t value = initialDelayMs;

                for (std::uint8_t i = 0; i < retry; ++i)
                {
                    if (value >= (maximumDelayMs / 2U))
                    {
                        value = maximumDelayMs;
                        break;
                    }

                    value *= 2U;
                }

                return value;
            }

            default:
                return 0;
            }
        }
    };

    //==============================================================================
    // Comparison Operators
    //==============================================================================

    [[nodiscard]]
    constexpr bool operator==(
        const RetryPolicy &lhs,
        const RetryPolicy &rhs) noexcept
    {
        return lhs.strategy == rhs.strategy &&
               lhs.maximumRetries == rhs.maximumRetries &&
               lhs.initialDelayMs == rhs.initialDelayMs &&
               lhs.maximumDelayMs == rhs.maximumDelayMs &&
               lhs.acknowledgementRequired == rhs.acknowledgementRequired &&
               lhs.enabled == rhs.enabled;
    }

    [[nodiscard]]
    constexpr bool operator!=(
        const RetryPolicy &lhs,
        const RetryPolicy &rhs) noexcept
    {
        return !(lhs == rhs);
    }

} // namespace LoRaMesh