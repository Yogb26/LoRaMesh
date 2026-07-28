/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : BLETransport.h
 *  Description : BLE Transport Implementation
 *
 ******************************************************************************/

#pragma once

#include "../core/TransportBase.h"

#include "../../drivers/ble/BLEDriver.h"

#include "../../frame/FrameEncoder.h"
#include "../../frame/FrameDecoder.h"

#include "BLEConfig.h"
#include "BLEEvents.h"
#include "BLEStatistics.h"

namespace LoRaMesh
{
    namespace Transport
    {

        class BLETransport final : public TransportBase
        {
        public:
            explicit BLETransport(
                Drivers::BLEDriver &driver);

            ~BLETransport() override = default;

            //--------------------------------------------------------------------------
            // Lifecycle
            //--------------------------------------------------------------------------

            Result<void> initialize(
                const BLEConfig &config);

            Result<void> open() override;

            Result<void> close() override;

            void process() override;

            //--------------------------------------------------------------------------
            // Frame TX/RX
            //--------------------------------------------------------------------------

            Result<void> send(
                const Frame::Frame &frame) override;

            Result<void> receive(
                Frame::Frame &frame) override;

            //--------------------------------------------------------------------------
            // State
            //--------------------------------------------------------------------------

            [[nodiscard]]
            bool isOpen() const noexcept override;

            [[nodiscard]]
            bool isInitialized() const noexcept;

            //--------------------------------------------------------------------------
            // Statistics
            //--------------------------------------------------------------------------

            [[nodiscard]]
            const BLEStatistics &
            statistics() const noexcept;

        private:
            Result<void> sendEncodedFrame(
                const std::uint8_t *data,
                std::size_t length);

            Result<void> receiveEncodedFrame(
                std::uint8_t *buffer,
                std::size_t &length);

            void updateTxStatistics(
                std::size_t bytes) noexcept;

            void updateRxStatistics(
                std::size_t bytes) noexcept;

            void notify(
                BLEEventType type);

        private:
            Drivers::BLEDriver &m_driver;

            Frame::FrameEncoder m_encoder;

            Frame::FrameDecoder m_decoder;

            BLEConfig m_config;

            BLEStatistics m_statistics;

            bool m_initialized{false};

            bool m_open{false};
        };

    } // namespace Transport
} // namespace LoRaMesh