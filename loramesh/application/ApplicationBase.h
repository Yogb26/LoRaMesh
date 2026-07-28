/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : ApplicationBase.h
 *  Description : Base application implementation.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

#include "IApplication.h"

namespace LoRaMesh
{

//==============================================================================
// Application State
//==============================================================================

enum class ApplicationState : std::uint8_t
{
    Uninitialized = 0,

    Initialized,

    Running,

    Stopped,

    Suspended
};

//==============================================================================
// ApplicationBase
//==============================================================================

class ApplicationBase : public IApplication
{
public:

    explicit ApplicationBase(const char* applicationName) noexcept
        :
        m_name(applicationName)
    {
    }

    virtual ~ApplicationBase() = default;

    //----------------------------------------------------------------------
    // Lifecycle
    //----------------------------------------------------------------------

    Result<void> initialize() noexcept override
    {
        if (m_state != ApplicationState::Uninitialized)
        {
            return {};
        }

        auto result = onInitialize();

        if (result)
        {
            m_state = ApplicationState::Initialized;
        }

        return result;
    }

    Result<void> start() noexcept override
    {
        if (m_state != ApplicationState::Initialized &&
            m_state != ApplicationState::Stopped)
        {
            return {};
        }

        auto result = onStart();

        if (result)
        {
            m_state = ApplicationState::Running;
        }

        return result;
    }

    Result<void> stop() noexcept override
    {
        if (m_state != ApplicationState::Running)
        {
            return {};
        }

        auto result = onStop();

        if (result)
        {
            m_state = ApplicationState::Stopped;
        }

        return result;
    }

    void reset() noexcept override
    {
        onReset();

        m_state = ApplicationState::Uninitialized;
    }

    //----------------------------------------------------------------------
    // Runtime
    //----------------------------------------------------------------------

    void update(std::uint32_t currentTime) noexcept override
    {
        if (m_state == ApplicationState::Running)
        {
            onUpdate(currentTime);
        }
    }

    //----------------------------------------------------------------------
    // Status
    //----------------------------------------------------------------------

    [[nodiscard]]
    bool running() const noexcept override
    {
        return m_state == ApplicationState::Running;
    }

    [[nodiscard]]
    const char* name() const noexcept override
    {
        return m_name;
    }

    [[nodiscard]]
    ApplicationState state() const noexcept
    {
        return m_state;
    }

protected:

    //----------------------------------------------------------------------
    // Hooks
    //----------------------------------------------------------------------

    virtual Result<void> onInitialize() noexcept
    {
        return {};
    }

    virtual Result<void> onStart() noexcept
    {
        return {};
    }

    virtual Result<void> onStop() noexcept
    {
        return {};
    }

    virtual void onReset() noexcept
    {
    }

    virtual void onUpdate(std::uint32_t currentTime) noexcept
    {
        (void)currentTime;
    }

private:

    const char* m_name;

    ApplicationState m_state =
        ApplicationState::Uninitialized;
};

} // namespace LoRaMesh