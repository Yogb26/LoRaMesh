/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : E22Config.h
 *  Description : E22 radio configuration.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

#include "E22Types.h"

namespace LoRaMesh
{

struct E22Config
{
    //----------------------------------------------------------------------
    // Addressing
    //----------------------------------------------------------------------

    std::uint16_t address = 0x0000;

    std::uint8_t channel = 23;

    std::uint8_t networkId = 0;

    //----------------------------------------------------------------------
    // Radio
    //----------------------------------------------------------------------

    E22AirRate airRate = E22AirRate::Rate2400;

    E22Power power = E22Power::Max;

    //----------------------------------------------------------------------
    // Transmission
    //----------------------------------------------------------------------

    E22TransmissionMode transmissionMode =
        E22TransmissionMode::Transparent;

    //----------------------------------------------------------------------
    // Features
    //----------------------------------------------------------------------

    bool enableRSSI = false;

    bool enableLBT = false;

    bool enableRepeater = false;

    bool enableWOR = false;

    //----------------------------------------------------------------------
    // UART
    //----------------------------------------------------------------------

    std::uint32_t uartBaudRate = 9600;

    //----------------------------------------------------------------------
    // Validation
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return
            channel <= 83 &&
            uartBaudRate > 0;
    }

    //----------------------------------------------------------------------
    // Defaults
    //----------------------------------------------------------------------

    [[nodiscard]]
    static constexpr E22Config Default() noexcept
    {
        return {};
    }
};

} // namespace LoRaMesh