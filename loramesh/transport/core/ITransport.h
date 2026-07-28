/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : ITransport.h
 *  Description : Generic transport interface.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include <loramesh/utils/Result.h>
#include <loramesh/error/Error.h>
#include <loramesh/packet/Packet.h>
#include <loramesh/packet/PacketView.h>
#include "TransportTypes.h"

namespace LoRaMesh
{

    //==============================================================================
    // Forward Declarations
    //==============================================================================

    struct TransportConfig;
    struct TransportStatistics;

    //==============================================================================
    // Transport State
    //==============================================================================

    enum class TransportState : std::uint8_t
    {
        Uninitialized = 0,

        Stopped,

        Initializing,

        Ready,

        Busy,

        Sleeping,

        Error
    };

    //==============================================================================
    // Transport Capability Flags
    //==============================================================================

    enum class TransportCapability : std::uint32_t
    {
        None = 0,

        Tx = 1UL << 0,

        Rx = 1UL << 1,

        HalfDuplex = 1UL << 2,

        FullDuplex = 1UL << 3,

        Broadcast = 1UL << 4,

        Addressing = 1UL << 5,

        RSSI = 1UL << 6,

        Encryption = 1UL << 7,

        SleepMode = 1UL << 8,

        WakeOnRadio = 1UL << 9,

        Fragmentation = 1UL << 10,

        Retransmission = 1UL << 11
    };

    //==============================================================================
    // Bitwise Operators
    //==============================================================================

    constexpr TransportCapability operator|(
        TransportCapability lhs,
        TransportCapability rhs) noexcept
    {
        return static_cast<TransportCapability>(
            static_cast<std::uint32_t>(lhs) |
            static_cast<std::uint32_t>(rhs));
    }

    constexpr TransportCapability operator&(
        TransportCapability lhs,
        TransportCapability rhs) noexcept
    {
        return static_cast<TransportCapability>(
            static_cast<std::uint32_t>(lhs) &
            static_cast<std::uint32_t>(rhs));
    }

    constexpr TransportCapability operator^(
        TransportCapability lhs,
        TransportCapability rhs) noexcept
    {
        return static_cast<TransportCapability>(
            static_cast<std::uint32_t>(lhs) ^
            static_cast<std::uint32_t>(rhs));
    }

    constexpr TransportCapability operator~(
        TransportCapability value) noexcept
    {
        return static_cast<TransportCapability>(
            ~static_cast<std::uint32_t>(value));
    }

    inline TransportCapability &operator|=(
        TransportCapability &lhs,
        TransportCapability rhs) noexcept
    {
        lhs = lhs | rhs;
        return lhs;
    }

    inline TransportCapability &operator&=(
        TransportCapability &lhs,
        TransportCapability rhs) noexcept
    {
        lhs = lhs & rhs;
        return lhs;
    }

    //==============================================================================
    // Helper Functions
    //==============================================================================

    [[nodiscard]]
    constexpr bool HasCapability(
        TransportCapability value,
        TransportCapability capability) noexcept
    {
        return (static_cast<std::uint32_t>(value) &
                static_cast<std::uint32_t>(capability)) != 0;
    }

    //==============================================================================
    // ITransport
    //==============================================================================

    class ITransport
    {
    public:
        //----------------------------------------------------------------------
        // Lifecycle
        //----------------------------------------------------------------------

        [[nodiscard]]
        virtual Result<void> initialize(
            const TransportConfig &config) noexcept = 0;

        [[nodiscard]]
        virtual Result<void> start() noexcept = 0;

        [[nodiscard]]
        virtual Result<void> stop() noexcept = 0;

        [[nodiscard]]
        virtual Result<void> reset() noexcept = 0;

        //----------------------------------------------------------------------
        // Processing
        //----------------------------------------------------------------------

        virtual void poll() noexcept = 0;

        //----------------------------------------------------------------------
        // Packet I/O
        //----------------------------------------------------------------------

        [[nodiscard]]
        virtual Result<void> transmit(
            const PacketView &packet) noexcept = 0;

        public:

        template<std::size_t Capacity>
        Result<std::size_t> receive(Packet<Capacity>& packet) noexcept
        {
            PacketView view(packet.data(), packet.capacity());

            auto result = receive(view);

            if (!result)
                return result;

            packet.resize(result.value());

            return result;
        }

        protected:

        virtual Result<std::size_t> receive(PacketView& view) noexcept = 0;

    public:
        //----------------------------------------------------------------------
        // State
        //----------------------------------------------------------------------

        [[nodiscard]]
        virtual TransportState state() const noexcept = 0;

        [[nodiscard]]
        virtual bool ready() const noexcept
        {
            return state() == TransportState::Ready;
        }

        [[nodiscard]]
        virtual bool busy() const noexcept
        {
            return state() == TransportState::Busy;
        }

        [[nodiscard]]
        virtual bool sleeping() const noexcept
        {
            return state() == TransportState::Sleeping;
        }

        [[nodiscard]]
        virtual bool hasError() const noexcept
        {
            return state() == TransportState::Error;
        }

        //----------------------------------------------------------------------
        // Information
        //----------------------------------------------------------------------

        [[nodiscard]]
        virtual TransportCapability capabilities() const noexcept = 0;

        [[nodiscard]]
        virtual const TransportStatistics &
        statistics() const noexcept = 0;

        [[nodiscard]]
        virtual const TransportConfig &
        configuration() const noexcept = 0;

        //----------------------------------------------------------------------
        // Transport Information
        //----------------------------------------------------------------------

        /// Maximum frame size supported by this transport.
        [[nodiscard]]
        virtual std::size_t maximumPacketSize() const noexcept = 0;

        /// Maximum user payload after protocol overhead.
        [[nodiscard]]
        virtual std::size_t maximumPayloadSize() const noexcept = 0;

        /// Returns true if the transport link is operational.
        [[nodiscard]]
        virtual bool connected() const noexcept = 0;

        /// Returns true if the transport can immediately transmit.
        [[nodiscard]]
        virtual bool canTransmit() const noexcept
        {
            return ready() && connected();
        }

        /// Returns true if a packet is waiting to be received.
        [[nodiscard]]
        virtual size_t available() const noexcept = 0;

        virtual bool canReceive() const noexcept
        {
            return ready();
        }

        virtual TransportType type() const noexcept = 0;

        virtual const char* name() const noexcept = 0;

        //----------------------------------------------------------------------
        // Maintenance
        //----------------------------------------------------------------------

        /// Clears any pending receive buffers.
        virtual void flush() noexcept = 0;

        /// Puts the transport into low-power mode if supported.
        [[nodiscard]]
        virtual Result<void> sleep() noexcept
        {
            return Error::UnsupportedOperation;
        }

        /// Wakes the transport from low-power mode.
        [[nodiscard]]
        virtual Result<void> wake() noexcept
        {
            return Error::UnsupportedOperation;
        }

        //----------------------------------------------------------------------
        // Utility
        //----------------------------------------------------------------------

        [[nodiscard]]
        bool supports(
            TransportCapability capability) const noexcept
        {
            return HasCapability(
                capabilities(),
                capability);
        }

        [[nodiscard]]
        bool supportsBroadcast() const noexcept
        {
            return supports(
                TransportCapability::Broadcast);
        }

        [[nodiscard]]
        bool supportsRSSI() const noexcept
        {
            return supports(
                TransportCapability::RSSI);
        }

        [[nodiscard]]
        bool supportsSleepMode() const noexcept
        {
            return supports(
                TransportCapability::SleepMode);
        }

        [[nodiscard]]
        bool supportsEncryption() const noexcept
        {
            return supports(
                TransportCapability::Encryption);
        }

        [[nodiscard]]
        bool supportsFragmentation() const noexcept
        {
            return supports(
                TransportCapability::Fragmentation);
        }

    protected:
        constexpr ITransport() noexcept = default;

    public:
        ITransport(const ITransport &) = delete;
        ITransport &operator=(const ITransport &) = delete;

        ITransport(ITransport &&) = delete;
        ITransport &operator=(ITransport &&) = delete;

        virtual ~ITransport() noexcept = default;
    };

    //==============================================================================
    // Compile-Time Validation
    //==============================================================================

    static_assert(
        std::is_abstract_v<ITransport>,
        "ITransport must remain an abstract interface.");

    static_assert(
        std::has_virtual_destructor_v<ITransport>,
        "ITransport must have a virtual destructor.");

    static_assert(
        !std::is_copy_constructible_v<ITransport>,
        "ITransport shall not be copy constructible.");

    static_assert(
        !std::is_copy_assignable_v<ITransport>,
        "ITransport shall not be copy assignable.");

    static_assert(
        !std::is_move_constructible_v<ITransport>,
        "ITransport shall not be move constructible.");

    static_assert(
        !std::is_move_assignable_v<ITransport>,
        "ITransport shall not be move assignable.");

} // namespace LoRaMesh