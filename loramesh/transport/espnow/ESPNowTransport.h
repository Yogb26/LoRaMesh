/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : ESPNowTransport.h
 *  Description : ESP-NOW Transport Implementation
 *
 ******************************************************************************/

#pragma once

#include "../core/TransportBase.h"

#include "../../drivers/espnow/ESPNowDriver.h"

#include "../../frame/FrameEncoder.h"
#include "../../frame/FrameDecoder.h"

#include "ESPNowConfig.h"
#include "ESPNowEvents.h"
#include "ESPNowStatistics.h"

namespace LoRaMesh
{
    namespace Transport
    {

        class ESPNowTransport final : public TransportBase
        {
        public:
            explicit ESPNowTransport(
                Drivers::ESPNowDriver &driver);

            ~ESPNowTransport() override = default;

            //--------------------------------------------------------------------------
            // Lifecycle
            //--------------------------------------------------------------------------

            Result<void> initialize(
                const ESPNowConfig &config);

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
            const ESPNowStatistics &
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
                ESPNowEventType type);

        private:
            Drivers::ESPNowDriver &m_driver;

            Frame::FrameEncoder m_encoder;

            Frame::FrameDecoder m_decoder;

            ESPNowConfig m_config;

            ESPNowStatistics m_statistics;

            bool m_initialized{false};

            bool m_open{false};
        };

    } // namespace Transport
} // namespace LoRaMesh