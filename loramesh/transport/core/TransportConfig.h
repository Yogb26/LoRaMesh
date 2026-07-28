/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : TransportConfig.h
 *  Description : Generic transport configuration.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "TransportTypes.h"

namespace LoRaMesh
{

    //==============================================================================
    // Retry Policy
    //==============================================================================

    struct RetryPolicy
    {
        /// Maximum transmission retries.
        std::uint8_t maximumRetries = 3;

        /// Delay between retries (milliseconds).
        std::uint32_t retryDelayMs = 100;

        /// Request acknowledgement.
        bool acknowledgement = true;

        constexpr void reset() noexcept
        {
            maximumRetries = 3;
            retryDelayMs = 100;
            acknowledgement = true;
        }
    };

    //==============================================================================
    // Queue Configuration
    //==============================================================================

    struct QueueConfig
    {
        /// Maximum queued TX packets.
        std::size_t transmitQueueSize = 8;

        /// Maximum queued RX packets.
        std::size_t receiveQueueSize = 8;

        constexpr void reset() noexcept
        {
            transmitQueueSize = 8;
            receiveQueueSize = 8;
        }
    };

    //==============================================================================
    // Timeout Configuration
    //==============================================================================

    struct TimeoutConfig
    {
        /// Initialization timeout.
        std::uint32_t initializeMs = 5000;

        /// Packet transmit timeout.
        std::uint32_t transmitMs = 1000;

        /// Packet receive timeout.
        std::uint32_t receiveMs = 1000;

        /// ACK timeout.
        std::uint32_t acknowledgementMs = 300;

        constexpr void reset() noexcept
        {
            initializeMs = 5000;
            transmitMs = 1000;
            receiveMs = 1000;
            acknowledgementMs = 300;
        }
    };

    //==============================================================================
    // Power Configuration
    //==============================================================================

    struct PowerConfig
    {
        /// Allow transport sleep mode.
        bool sleepEnabled = false;

        /// Automatic sleep after inactivity.
        bool autoSleep = false;

        /// Idle timeout before sleep.
        std::uint32_t idleTimeoutMs = 60000;

        constexpr void reset() noexcept
        {
            sleepEnabled = false;
            autoSleep = false;
            idleTimeoutMs = 60000;
        }
    };

    //==============================================================================
    // Transport Configuration
    //==============================================================================

    struct TransportConfig
    {
        /// Transport type.
        TransportType type = TransportType::Unknown;

        /// Duplex capability.
        DuplexMode duplex = DuplexMode::Half;

        /// Addressing mode.
        AddressingMode addressing = AddressingMode::None;

        /// Retry policy.
        RetryPolicy retry;

        /// Queue configuration.
        QueueConfig queue;

        /// Timeout configuration.
        TimeoutConfig timeout;

        /// Power configuration.
        PowerConfig power;

        /// Maximum packet size.
        std::size_t maximumPacketSize = 255;

        /// Maximum payload size.
        std::size_t maximumPayloadSize = 240;

        /// Enable CRC verification.
        bool crcEnabled = true;

        /// Enable packet fragmentation.
        bool fragmentationEnabled = false;

        /// Enable broadcast support.
        bool broadcastEnabled = true;

        /// Enable transport logging.
        bool loggingEnabled = false;

        constexpr void reset() noexcept
        {
            type = TransportType::Unknown;
            duplex = DuplexMode::Half;
            addressing = AddressingMode::None;

            retry.reset();
            queue.reset();
            timeout.reset();
            power.reset();

            maximumPacketSize = 255;
            maximumPayloadSize = 240;

            crcEnabled = true;
            fragmentationEnabled = false;
            broadcastEnabled = true;
            loggingEnabled = false;
        }

        [[nodiscard]]
        constexpr bool valid() const noexcept
        {
            return maximumPacketSize > 0 &&
                   maximumPayloadSize > 0 &&
                   maximumPayloadSize <= maximumPacketSize &&
                   queue.transmitQueueSize > 0 &&
                   queue.receiveQueueSize > 0;
        }
    };

    //==============================================================================
    // Default Configuration
    //==============================================================================

    [[nodiscard]]
    constexpr TransportConfig DefaultTransportConfig() noexcept
    {
        return TransportConfig{};
    }

    //==============================================================================
    // Validation Helpers
    //==============================================================================

    [[nodiscard]]
    constexpr bool IsPacketSizeValid(
        const TransportConfig &config) noexcept
    {
        return config.maximumPacketSize > 0 &&
               config.maximumPayloadSize > 0 &&
               config.maximumPayloadSize <= config.maximumPacketSize;
    }

    [[nodiscard]]
    constexpr bool IsQueueConfigValid(
        const TransportConfig &config) noexcept
    {
        return config.queue.transmitQueueSize > 0 &&
               config.queue.receiveQueueSize > 0;
    }

    [[nodiscard]]
    constexpr bool IsRetryPolicyValid(
        const TransportConfig &config) noexcept
    {
        return config.retry.retryDelayMs > 0 &&
               config.retry.maximumRetries <= UnlimitedRetries;
    }

    [[nodiscard]]
    constexpr bool IsTimeoutConfigValid(
        const TransportConfig &config) noexcept
    {
        return config.timeout.initializeMs > 0 &&
               config.timeout.transmitMs > 0 &&
               config.timeout.receiveMs > 0 &&
               config.timeout.acknowledgementMs > 0;
    }

    [[nodiscard]]
    Result<void> ValidateTransportConfig(
        const TransportConfig &) noexcept;
    {
        return IsPacketSizeValid(config) &&
               IsQueueConfigValid(config) &&
               IsRetryPolicyValid(config) &&
               IsTimeoutConfigValid(config);
    }

    //==============================================================================
    // Comparison Operators
    //==============================================================================

    constexpr bool operator==(
        const RetryPolicy &lhs,
        const RetryPolicy &rhs) noexcept
    {
        return lhs.maximumRetries == rhs.maximumRetries &&
               lhs.retryDelayMs == rhs.retryDelayMs &&
               lhs.acknowledgement == rhs.acknowledgement;
    }

    constexpr bool operator!=(
        const RetryPolicy &lhs,
        const RetryPolicy &rhs) noexcept
    {
        return !(lhs == rhs);
    }

    constexpr bool operator==(
        const QueueConfig &lhs,
        const QueueConfig &rhs) noexcept
    {
        return lhs.transmitQueueSize == rhs.transmitQueueSize &&
               lhs.receiveQueueSize == rhs.receiveQueueSize;
    }

    constexpr bool operator!=(
        const QueueConfig &lhs,
        const QueueConfig &rhs) noexcept
    {
        return !(lhs == rhs);
    }

    constexpr bool operator==(
        const TimeoutConfig &lhs,
        const TimeoutConfig &rhs) noexcept
    {
        return lhs.initializeMs == rhs.initializeMs &&
               lhs.transmitMs == rhs.transmitMs &&
               lhs.receiveMs == rhs.receiveMs &&
               lhs.acknowledgementMs == rhs.acknowledgementMs;
    }

    constexpr bool operator!=(
        const TimeoutConfig &lhs,
        const TimeoutConfig &rhs) noexcept
    {
        return !(lhs == rhs);
    }

    constexpr bool operator==(
        const PowerConfig &lhs,
        const PowerConfig &rhs) noexcept
    {
        return lhs.sleepEnabled == rhs.sleepEnabled &&
               lhs.autoSleep == rhs.autoSleep &&
               lhs.idleTimeoutMs == rhs.idleTimeoutMs;
    }

    constexpr bool operator!=(
        const PowerConfig &lhs,
        const PowerConfig &rhs) noexcept
    {
        return !(lhs == rhs);
    }

    constexpr bool operator==(
        const TransportConfig &lhs,
        const TransportConfig &rhs) noexcept
    {
        return lhs.type == rhs.type &&
               lhs.duplex == rhs.duplex &&
               lhs.addressing == rhs.addressing &&
               lhs.retry == rhs.retry &&
               lhs.queue == rhs.queue &&
               lhs.timeout == rhs.timeout &&
               lhs.power == rhs.power &&
               lhs.maximumPacketSize == rhs.maximumPacketSize &&
               lhs.maximumPayloadSize == rhs.maximumPayloadSize &&
               lhs.crcEnabled == rhs.crcEnabled &&
               lhs.fragmentationEnabled == rhs.fragmentationEnabled &&
               lhs.broadcastEnabled == rhs.broadcastEnabled &&
               lhs.loggingEnabled == rhs.loggingEnabled;
    }

    constexpr bool operator!=(
        const TransportConfig &lhs,
        const TransportConfig &rhs) noexcept
    {
        return !(lhs == rhs);
    }

    //==============================================================================
    // Factory Helpers
    //==============================================================================

    [[nodiscard]]
    constexpr TransportConfig MakeDefaultTransportConfig(
        TransportType type = TransportType::Unknown) noexcept
    {
        TransportConfig config;
        config.type = type;
        return config;
    }

    //==============================================================================
    // Compile-Time Validation
    //==============================================================================

    static_assert(
        std::is_trivially_copyable_v<RetryPolicy>,
        "RetryPolicy must be trivially copyable.");

    static_assert(
        std::is_trivially_copyable_v<QueueConfig>,
        "QueueConfig must be trivially copyable.");

    static_assert(
        std::is_trivially_copyable_v<TimeoutConfig>,
        "TimeoutConfig must be trivially copyable.");

    static_assert(
        std::is_trivially_copyable_v<PowerConfig>,
        "PowerConfig must be trivially copyable.");

    static_assert(
        std::is_trivially_copyable_v<TransportConfig>,
        "TransportConfig must be trivially copyable.");

    static_assert(
        sizeof(RetryPolicy) <= 16,
        "RetryPolicy unexpectedly large.");

    static_assert(
        sizeof(QueueConfig) <= 16,
        "QueueConfig unexpectedly large.");

    static_assert(
        sizeof(TimeoutConfig) <= 16,
        "TimeoutConfig unexpectedly large.");

    static_assert(
        sizeof(PowerConfig) <= 16,
        "PowerConfig unexpectedly large.");

    //==============================================================================
    // Version
    //==============================================================================

    inline constexpr std::uint32_t TransportConfigVersion = 1;

    //==============================================================================
    // Namespace
    //==============================================================================

} // namespace LoRaMesh