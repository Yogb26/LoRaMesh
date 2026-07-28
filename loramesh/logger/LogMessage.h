/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : LogMessage.h
 * Description : Generic log record.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "LogTypes.h"

namespace LoRaMesh
{

    using LogSourceId = std::uint16_t;

    //==============================================================================
    // Log Header
    //==============================================================================

    struct LogHeader
    {
        std::uint32_t timestamp = 0;

        LogLevel level = LogLevel::Info;

        LogDomain domain = LogDomain::Application;

        LogFlags flags = LogFlags::None;

        LogSourceId source = 0;

        std::uint32_t sequence = 0;
    };

    //==============================================================================
    // Log Message
    //==============================================================================

    struct LogMessage
    {
        LogHeader header{};

        const char *text = nullptr;

        std::size_t length = 0;

        [[nodiscard]]
        constexpr bool valid() const noexcept
        {
            return text != nullptr && length != 0;
        }
    };

} // namespace LoRaMesh