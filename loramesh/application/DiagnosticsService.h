/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : DiagnosticsService.h
 *  Description : SDK diagnostics service.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

#include "../error/Result.h"

namespace LoRaMesh
{

//==============================================================================
// Diagnostics Types
//==============================================================================

enum class DiagnosticsState : std::uint8_t
{
    Idle = 0,

    Running,

    Suspended
};

enum class HealthStatus : std::uint8_t
{
    Unknown = 0,

    Healthy,

    Warning,

    Error
};

//==============================================================================
// Diagnostics Information
//==============================================================================

struct DiagnosticsInfo
{
    HealthStatus health = HealthStatus::Unknown;

    std::uint32_t uptime = 0;

    std::uint32_t freeMemory = 0;

    std::uint32_t usedMemory = 0;

    std::uint32_t cpuLoad = 0;

    std::uint32_t errorCount = 0;

    std::uint32_t warningCount = 0;

    [[nodiscard]]
    constexpr bool healthy() const noexcept
    {
        return health == HealthStatus::Healthy;
    }

    [[nodiscard]]
    constexpr std::uint32_t totalIssues() const noexcept
    {
        return errorCount + warningCount;
    }
};

//==============================================================================
// Diagnostics Provider
//==============================================================================

class IDiagnosticsProvider
{
public:

    virtual ~IDiagnosticsProvider() = default;

    virtual void collect(
        DiagnosticsInfo& info) noexcept = 0;
};

//==============================================================================
// Diagnostics Listener
//==============================================================================

class IDiagnosticsListener
{
public:

    virtual ~IDiagnosticsListener() = default;

    virtual void onDiagnosticsUpdated(
        const DiagnosticsInfo& info) noexcept = 0;
};

//==============================================================================
// Diagnostics Service
//==============================================================================

class DiagnosticsService
{
public:

    DiagnosticsService() = default;

    //----------------------------------------------------------------------
    // Lifecycle
    //----------------------------------------------------------------------

    Result<void> start() noexcept
    {
        m_state = DiagnosticsState::Running;
        return {};
    }

    Result<void> stop() noexcept
    {
        m_state = DiagnosticsState::Idle;
        return {};
    }

    void reset() noexcept
    {
        m_info = {};
        m_state = DiagnosticsState::Idle;
    }

    //----------------------------------------------------------------------
    // Runtime
    //----------------------------------------------------------------------

    void update(
        std::uint32_t currentTime) noexcept
    {
        (void)currentTime;

        if (m_state != DiagnosticsState::Running)
        {
            return;
        }

        if (m_provider != nullptr)
        {
            m_provider->collect(m_info);
        }

        if (m_listener != nullptr)
        {
            m_listener->onDiagnosticsUpdated(m_info);
        }
    }

    //----------------------------------------------------------------------
    // Configuration
    //----------------------------------------------------------------------

    void setProvider(
        IDiagnosticsProvider* provider) noexcept
    {
        m_provider = provider;
    }

    void setListener(
        IDiagnosticsListener* listener) noexcept
    {
        m_listener = listener;
    }

    //----------------------------------------------------------------------
    // Accessors
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr DiagnosticsState state() const noexcept
    {
        return m_state;
    }

    [[nodiscard]]
    constexpr const DiagnosticsInfo& info() const noexcept
    {
        return m_info;
    }

private:

    DiagnosticsState m_state =
        DiagnosticsState::Idle;

    DiagnosticsInfo m_info;

    IDiagnosticsProvider* m_provider = nullptr;

    IDiagnosticsListener* m_listener = nullptr;
};

} // namespace LoRaMesh