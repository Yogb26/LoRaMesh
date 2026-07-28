/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : LogSink.h
 * Description : Generic logging sink interface.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "../utils/Result.h"
#include "LogFormatter.h"

namespace LoRaMesh
{

using LogSinkId = std::uint16_t;

//==============================================================================
// Sink State
//==============================================================================

enum class LogSinkState : std::uint8_t
{
    Disabled = 0,
    Enabled
};

//==============================================================================
// Sink Statistics
//==============================================================================

struct LogSinkStatistics
{
    std::uint32_t messages = 0;
    std::uint32_t bytes = 0;
    std::uint32_t errors = 0;
};

//==============================================================================
// Sink Interface
//==============================================================================

class ILogSink
{
public:

    virtual ~ILogSink() = default;

    [[nodiscard]]
    virtual Result<void>
    write(const LogMessage& message) noexcept = 0;

    [[nodiscard]]
    virtual LogSinkId
    id() const noexcept = 0;

    [[nodiscard]]
    virtual const char*
    name() const noexcept = 0;

    [[nodiscard]]
    virtual LogSinkState
    state() const noexcept = 0;

    virtual void
    setState(LogSinkState state) noexcept = 0;

    [[nodiscard]]
    virtual const ILogFormatter&
    formatter() const noexcept = 0;

    [[nodiscard]]
    virtual const LogSinkStatistics&
    statistics() const noexcept = 0;
};

} // namespace LoRaMesh