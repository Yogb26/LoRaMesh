/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : E22Config.h
 *  Description : Configuration for E22 transport layer.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{
    namespace Transport
    {

        struct E22Config
        {
            //--------------------------------------------------------------------------
            // Device Address
            //--------------------------------------------------------------------------

            std::uint16_t address = 0x0000;

            std::uint8_t channel = 23;

            std::uint8_t networkId = 0;

            //--------------------------------------------------------------------------
            // UART
            //--------------------------------------------------------------------------

            std::uint32_t uartBaudRate = 9600;

            //--------------------------------------------------------------------------
            // Timeouts (milliseconds)
            //--------------------------------------------------------------------------

            std::uint32_t txTimeout = 1000;

            std::uint32_t rxTimeout = 1000;

            std::uint32_t ackTimeout = 500;

            //--------------------------------------------------------------------------
            // Retry
            //--------------------------------------------------------------------------

            std::uint8_t maxRetries = 3;

            //--------------------------------------------------------------------------
            // Frame Buffers
            //--------------------------------------------------------------------------

            std::size_t txBufferSize = 512;

            std::size_t rxBufferSize = 512;

            //--------------------------------------------------------------------------
            // Module Features
            //--------------------------------------------------------------------------

            bool enableRSSI = false;

            bool enableLBT = false;

            bool fixedTransmission = false;

            bool repeaterMode = false;

            bool wakeOnRadio = false;

            //--------------------------------------------------------------------------
            // Validation
            //--------------------------------------------------------------------------

            [[nodiscard]]
            constexpr bool isValid() const noexcept
            {
                return (txBufferSize > 0U) &&
                       (rxBufferSize > 0U) &&
                       (maxRetries <= 10U);
            }
        };

    } // namespace Transport
} // namespace LoRaMesh