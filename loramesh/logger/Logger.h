/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : Logger.h
 * Description : Public logging interface.
 *
 ******************************************************************************/

#pragma once

#include "LogDispatcher.h"

namespace LoRaMesh
{

template<std::size_t MaxSinks = 8>
class Logger
{
public:

    constexpr Logger() noexcept = default;

    //==========================================================================
    // Sink Management
    //==========================================================================

    [[nodiscard]]
    Result<void>
    addSink(
        const LogSinkRegistration& registration) noexcept
    {
        return m_dispatcher.addSink(registration);
    }

    [[nodiscard]]
    Result<void>
    removeSink(
        LogSinkId id) noexcept
    {
        return m_dispatcher.removeSink(id);
    }

    //==========================================================================
    // Logging
    //==========================================================================

    [[nodiscard]]
    Result<void>
    log(
        const LogMessage& message) noexcept
    {
        return m_dispatcher.dispatch(message);
    }

    [[nodiscard]]
    Result<void>
    trace(
        const LogMessage& message) noexcept;

    [[nodiscard]]
    Result<void>
    debug(
        const LogMessage& message) noexcept;

    [[nodiscard]]
    Result<void>
    info(
        const LogMessage& message) noexcept;

    [[nodiscard]]
    Result<void>
    warning(
        const LogMessage& message) noexcept;

    [[nodiscard]]
    Result<void>
    error(
        const LogMessage& message) noexcept;

    [[nodiscard]]
    Result<void>
    critical(
        const LogMessage& message) noexcept;

    [[nodiscard]]
    Result<void>
    fatal(
        const LogMessage& message) noexcept;

    [[nodiscard]]
    constexpr const LogDispatchStatistics&
    statistics() const noexcept
    {
        return m_dispatcher.statistics();
    }

private:

    LogDispatcher<MaxSinks> m_dispatcher;
};

} // namespace LoRaMesh