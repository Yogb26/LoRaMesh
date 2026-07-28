/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : HeartbeatService.h
 *  Description : Heartbeat service.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

#include "../error/Result.h"

namespace LoRaMesh
{

//==============================================================================
// Heartbeat Status
//==============================================================================

enum class HeartbeatState : std::uint8_t
{
    Stopped = 0,

    Running,

    Suspended
};

//==============================================================================
// Heartbeat Information
//==============================================================================

struct HeartbeatInfo
{
    std::uint32_t sequence = 0;

    std::uint32_t timestamp = 0;

    std::uint32_t uptime = 0;

    bool healthy = true;

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return healthy;
    }
};

//==============================================================================
// IHeartbeatListener
//==============================================================================

class IHeartbeatListener
{
public:

    virtual ~IHeartbeatListener() = default;

    virtual void onHeartbeat(
        const HeartbeatInfo& info) noexcept = 0;
};

//==============================================================================
// Heartbeat Service
//==============================================================================

class HeartbeatService
{
public:

    explicit HeartbeatService(
        std::uint32_t intervalMs = 1000) noexcept
        :
        m_interval(intervalMs)
    {
    }

    //----------------------------------------------------------------------
    // Lifecycle
    //----------------------------------------------------------------------

    Result<void> start() noexcept
    {
        m_state = HeartbeatState::Running;
        return {};
    }

    Result<void> stop() noexcept
    {
        m_state = HeartbeatState::Stopped;
        return {};
    }

    void reset() noexcept
    {
        m_sequence = 0;
        m_lastHeartbeat = 0;
        m_state = HeartbeatState::Stopped;
    }

    //----------------------------------------------------------------------
    // Runtime
    //----------------------------------------------------------------------

    void update(std::uint32_t currentTime) noexcept
    {
        if (m_state != HeartbeatState::Running)
        {
            return;
        }

        if ((currentTime - m_lastHeartbeat) < m_interval)
        {
            return;
        }

        m_lastHeartbeat = currentTime;

        HeartbeatInfo info;

        info.sequence = ++m_sequence;
        info.timestamp = currentTime;
        info.uptime = currentTime;
        info.healthy = true;

        if (m_listener != nullptr)
        {
            m_listener->onHeartbeat(info);
        }
    }

    //----------------------------------------------------------------------
    // Configuration
    //----------------------------------------------------------------------

    void setInterval(
        std::uint32_t intervalMs) noexcept
    {
        m_interval = intervalMs;
    }

    void setListener(
        IHeartbeatListener* listener) noexcept
    {
        m_listener = listener;
    }

    //----------------------------------------------------------------------
    // Accessors
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr HeartbeatState state() const noexcept
    {
        return m_state;
    }

    [[nodiscard]]
    constexpr std::uint32_t interval() const noexcept
    {
        return m_interval;
    }

    [[nodiscard]]
    constexpr std::uint32_t sequence() const noexcept
    {
        return m_sequence;
    }

private:

    HeartbeatState m_state =
        HeartbeatState::Stopped;

    std::uint32_t m_interval = 1000;

    std::uint32_t m_lastHeartbeat = 0;

    std::uint32_t m_sequence = 0;

    IHeartbeatListener* m_listener = nullptr;
};

} // namespace LoRaMesh