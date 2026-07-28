/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : TransportStatistics.h
 *  Description : Transport statistics and performance counters.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{

    //==============================================================================
    // Packet Statistics
    //==============================================================================

    struct PacketStatistics
    {
        /// Successfully transmitted packets.
        std::uint64_t transmittedPackets = 0;

        /// Successfully received packets.
        std::uint64_t receivedPackets = 0;

        /// Dropped packets.
        std::uint64_t droppedPackets = 0;

        /// Retransmitted packets.
        std::uint64_t retransmittedPackets = 0;

        constexpr void reset() noexcept
        {
            transmittedPackets = 0;
            receivedPackets = 0;
            droppedPackets = 0;
            retransmittedPackets = 0;
        }

        [[nodiscard]]
        constexpr std::uint64_t totalPackets() const noexcept
        {
            return transmittedPackets + receivedPackets;
        }
    };

    //==============================================================================
    // Byte Statistics
    //==============================================================================

    struct ByteStatistics
    {
        /// Total transmitted bytes.
        std::uint64_t transmittedBytes = 0;

        /// Total received bytes.
        std::uint64_t receivedBytes = 0;

        constexpr void reset() noexcept
        {
            transmittedBytes = 0;
            receivedBytes = 0;
        }

        [[nodiscard]]
        constexpr std::uint64_t totalBytes() const noexcept
        {
            return transmittedBytes + receivedBytes;
        }
    };

    //==============================================================================
    // Error Statistics
    //==============================================================================

    struct ErrorStatistics
    {
        /// CRC failures.
        std::uint32_t crcErrors = 0;

        /// Timeout errors.
        std::uint32_t timeoutErrors = 0;

        /// Buffer overflow errors.
        std::uint32_t overflowErrors = 0;

        /// Invalid packet errors.
        std::uint32_t invalidPackets = 0;

        /// Transport-specific errors.
        std::uint32_t transportErrors = 0;

        constexpr void reset() noexcept
        {
            crcErrors = 0;
            timeoutErrors = 0;
            overflowErrors = 0;
            invalidPackets = 0;
            transportErrors = 0;
        }

        [[nodiscard]]
        constexpr std::uint32_t totalErrors() const noexcept
        {
            return crcErrors +
                   timeoutErrors +
                   overflowErrors +
                   invalidPackets +
                   transportErrors;
        }
    };

    //==============================================================================
    // Retry Statistics
    //==============================================================================

    struct RetryStatistics
    {
        /// Total retry attempts.
        std::uint64_t retries = 0;

        /// ACK failures.
        std::uint32_t acknowledgementFailures = 0;

        /// Maximum retries reached.
        std::uint32_t retryLimitReached = 0;

        constexpr void reset() noexcept
        {
            retries = 0;
            acknowledgementFailures = 0;
            retryLimitReached = 0;
        }
    };

    //==============================================================================
    // Throughput Statistics
    //==============================================================================

    struct ThroughputStatistics
    {
        /// Current TX throughput (bytes/sec).
        std::uint32_t transmitBytesPerSecond = 0;

        /// Current RX throughput (bytes/sec).
        std::uint32_t receiveBytesPerSecond = 0;

        /// Peak TX throughput.
        std::uint32_t peakTransmitBytesPerSecond = 0;

        /// Peak RX throughput.
        std::uint32_t peakReceiveBytesPerSecond = 0;

        constexpr void reset() noexcept
        {
            transmitBytesPerSecond = 0;
            receiveBytesPerSecond = 0;
            peakTransmitBytesPerSecond = 0;
            peakReceiveBytesPerSecond = 0;
        }
    };

    //==============================================================================
    // Timing Statistics
    //==============================================================================

    struct TimingStatistics
    {
        /// Transport uptime.
        std::uint64_t uptimeMs = 0;

        /// Last transmit timestamp.
        std::uint64_t lastTransmitTimestamp = 0;

        /// Last receive timestamp.
        std::uint64_t lastReceiveTimestamp = 0;

        /// Average packet latency.
        std::uint32_t averageLatencyMs = 0;

        /// Maximum observed latency.
        std::uint32_t maximumLatencyMs = 0;

        constexpr void reset() noexcept
        {
            uptimeMs = 0;
            lastTransmitTimestamp = 0;
            lastReceiveTimestamp = 0;
            averageLatencyMs = 0;
            maximumLatencyMs = 0;
        }
    };

    //==============================================================================
    // Link Statistics
    //==============================================================================

    struct LinkStatistics
    {
        /// Current RSSI (dBm).
        std::int16_t currentRSSI = 0;

        /// Average RSSI (dBm).
        std::int16_t averageRSSI = 0;

        /// Best RSSI observed.
        std::int16_t maximumRSSI = 0;

        /// Worst RSSI observed.
        std::int16_t minimumRSSI = 0;

        /// Current SNR (dB).
        std::int16_t currentSNR = 0;

        /// Average SNR (dB).
        std::int16_t averageSNR = 0;

        /// Link Quality Indicator.
        std::uint8_t lqi = 0;

        constexpr void reset() noexcept
        {
            currentRSSI = 0;
            averageRSSI = 0;
            maximumRSSI = 0;
            minimumRSSI = 0;

            currentSNR = 0;
            averageSNR = 0;

            lqi = 0;
        }
    };

    //==============================================================================
    // Derived Statistics
    //==============================================================================

    struct DerivedStatistics
    {
        /// Packet success percentage (0-100).
        float packetSuccessRate = 0.0f;

        /// Packet error percentage (0-100).
        float packetErrorRate = 0.0f;

        /// Retry percentage (0-100).
        float retryRate = 0.0f;

        constexpr void reset() noexcept
        {
            packetSuccessRate = 0.0f;
            packetErrorRate = 0.0f;
            retryRate = 0.0f;
        }
    };

    //==============================================================================
    // Transport Statistics
    //==============================================================================

    struct TransportStatistics
    {
        /// Packet counters.
        PacketStatistics packets;

        /// Byte counters.
        ByteStatistics bytes;

        /// Error counters.
        ErrorStatistics errors;

        /// Retry counters.
        RetryStatistics retries;

        /// Throughput information.
        ThroughputStatistics throughput;

        /// Timing information.
        TimingStatistics timing;

        /// Link quality information.
        LinkStatistics link;

        constexpr void reset() noexcept
        {
            packets.reset();
            bytes.reset();
            errors.reset();
            retries.reset();
            throughput.reset();
            timing.reset();
            link.reset();
        }

        [[nodiscard]]
        constexpr bool hasErrors() const noexcept
        {
            return errors.totalErrors() != 0;
        }

        [[nodiscard]]
        constexpr bool hasTraffic() const noexcept
        {
            return packets.totalPackets() != 0 ||
                   bytes.totalBytes() != 0;
        }

        [[nodiscard]]
        constexpr std::uint64_t totalPackets() const noexcept
        {
            return packets.totalPackets();
        }

        [[nodiscard]]
        constexpr std::uint64_t totalBytes() const noexcept
        {
            return bytes.totalBytes();
        }

        [[nodiscard]]
        constexpr std::uint32_t totalErrors() const noexcept
        {
            return errors.totalErrors();
        }
    };

    //==============================================================================
    // Statistics Factory
    //==============================================================================

    [[nodiscard]]
    constexpr TransportStatistics
    MakeDefaultTransportStatistics() noexcept
    {
        return TransportStatistics{};
    }

    //==============================================================================
    // Statistics Helper Functions
    //==============================================================================

    [[nodiscard]]
    constexpr bool HasErrors(
        const TransportStatistics &statistics) noexcept
    {
        return statistics.hasErrors();
    }

    [[nodiscard]]
    constexpr bool HasTraffic(
        const TransportStatistics &statistics) noexcept
    {
        return statistics.hasTraffic();
    }

    [[nodiscard]]
    constexpr std::uint64_t TotalPackets(
        const TransportStatistics &statistics) noexcept
    {
        return statistics.totalPackets();
    }

    [[nodiscard]]
    constexpr std::uint64_t TotalBytes(
        const TransportStatistics &statistics) noexcept
    {
        return statistics.totalBytes();
    }

    //==============================================================================
    // Compile-Time Validation
    //==============================================================================

    static_assert(
        std::is_trivially_copyable_v<PacketStatistics>,
        "PacketStatistics must be trivially copyable.");

    static_assert(
        std::is_trivially_copyable_v<ByteStatistics>,
        "ByteStatistics must be trivially copyable.");

    static_assert(
        std::is_trivially_copyable_v<ErrorStatistics>,
        "ErrorStatistics must be trivially copyable.");

    static_assert(
        std::is_trivially_copyable_v<RetryStatistics>,
        "RetryStatistics must be trivially copyable.");

    static_assert(
        std::is_trivially_copyable_v<ThroughputStatistics>,
        "ThroughputStatistics must be trivially copyable.");

    static_assert(
        std::is_trivially_copyable_v<TimingStatistics>,
        "TimingStatistics must be trivially copyable.");

    static_assert(
        std::is_trivially_copyable_v<LinkStatistics>,
        "LinkStatistics must be trivially copyable.");

    static_assert(
        std::is_trivially_copyable_v<TransportStatistics>,
        "TransportStatistics must be trivially copyable.");

    //==============================================================================
    // Version
    //==============================================================================

    inline constexpr std::uint32_t TransportStatisticsVersion = 1;

    //==============================================================================
    // Namespace
    //==============================================================================

} // namespace LoRaMesh