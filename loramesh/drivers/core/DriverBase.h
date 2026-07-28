/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : DriverBase.h
 *  Description : Common base implementation for hardware drivers.
 *
 ******************************************************************************/

#pragma once

#include "IDriver.h"
#include "DriverTypes.h"

namespace LoRaMesh
{

class DriverBase : public IDriver
{
public:

    DriverBase(DriverType type,
               DriverMode mode = DriverMode::Duplex) noexcept
        : m_type(type),
          m_mode(mode)
    {
    }

    ~DriverBase() override = default;

    //----------------------------------------------------------------------
    // Information
    //----------------------------------------------------------------------

    [[nodiscard]]
    DriverType type() const noexcept override
    {
        return m_type;
    }

    [[nodiscard]]
    DriverState state() const noexcept override
    {
        return m_state;
    }

    [[nodiscard]]
    DriverMode mode() const noexcept override
    {
        return m_mode;
    }

    [[nodiscard]]
    DriverCapabilities capabilities() const noexcept override
    {
        return m_capabilities;
    }

    //----------------------------------------------------------------------
    // Default Runtime
    //----------------------------------------------------------------------

    [[nodiscard]]
    bool ready() const noexcept override
    {
        return m_state == DriverState::Started;
    }

    [[nodiscard]]
    bool connected() const noexcept override
    {
        return ready();
    }

protected:

    //----------------------------------------------------------------------
    // State Helpers
    //----------------------------------------------------------------------

    void setState(DriverState state) noexcept
    {
        m_state = state;
    }

    void setCapabilities(
        DriverCapabilities capabilities) noexcept
    {
        m_capabilities = capabilities;
    }

private:

    DriverType m_type;

    DriverState m_state { DriverState::Uninitialized };

    DriverMode m_mode;

    DriverCapabilities m_capabilities { 0 };
};

} // namespace LoRaMesh