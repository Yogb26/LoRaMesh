.#pragma once

#include "../core/TransportBase.h"

#include "../../drivers/e22/E22Driver.h"

#include "../../frame/FrameEncoder.h"
#include "../../frame/FrameDecoder.h"

#include "E22Config.h"
#include "E22Events.h"
#include "E22Statistics.h"

    namespace LoRaMesh
{
    namespace Transport
    {

        class E22Transport final : public TransportBase
        {
        public:
            explicit E22Transport(
                Drivers::E22Driver &driver);

            ~E22Transport() override = default;

            //----------------------------------------------------------
            // Lifecycle
            //----------------------------------------------------------

            Result<void> initialize(
                const E22Config &config);

            Result<void> open() override;

            Result<void> close() override;

            void process() override;

            //----------------------------------------------------------
            // Frame TX/RX
            //----------------------------------------------------------

            Result<void> send(
                const Frame::Frame &frame) override;

            Result<void> receive(
                Frame::Frame &frame) override;

            //----------------------------------------------------------
            // State
            //----------------------------------------------------------

            [[nodiscard]]
            bool isOpen() const noexcept override;

            [[nodiscard]]
            bool isInitialized() const noexcept;

            //----------------------------------------------------------
            // Statistics
            //----------------------------------------------------------

            [[nodiscard]]
            const E22Statistics &
            statistics() const noexcept;

        private:
            Result<void> sendEncodedFrame(
                const std::uint8_t *data,
                std::size_t length);

            Result<void> receiveEncodedFrame(
                std::uint8_t *buffer,
                std::size_t &length);

        private:
            Drivers::E22Driver &m_driver;

            Frame::FrameEncoder m_encoder;

            Frame::FrameDecoder m_decoder;

            E22Config m_config;

            E22Statistics m_statistics;

            bool m_initialized{false};

            bool m_open{false};
        };

    } // namespace Transport
} // namespace LoRaMesh