/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : LogDispatcher.h
 * Description : Dispatches log records to registered sinks.
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

#include "../utils/Result.h"
#include "LogSink.h"

namespace LoRaMesh
{

//==============================================================================
// Log Filter
//==============================================================================

struct LogFilter
{
    LogLevel minimumLevel = LogLevel::Trace;

    LogDomain domain = LogDomain::Application;

    bool matchAllDomains = true;

    [[nodiscard]]
    constexpr bool
    matches(const LogMessage& message) const noexcept
    {
        if (message.header.level < minimumLevel)
        {
            return false;
        }

        if (!matchAllDomains &&
            message.header.domain != domain)
        {
            return false;
        }

        return true;
    }
};

//==============================================================================
// Sink Registration
//==============================================================================

struct LogSinkRegistration
{
    ILogSink* sink = nullptr;

    LogFilter filter{};

    std::uint8_t priority = 128;

    bool enabled = true;
};

//==============================================================================
// Dispatch Statistics
//==============================================================================

struct LogDispatchStatistics
{
    std::uint32_t dispatched = 0;

    std::uint32_t filtered = 0;

    std::uint32_t failed = 0;
};