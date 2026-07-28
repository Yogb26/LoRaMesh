/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : DriverManager.h
 *  Description : Driver manager.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>

#include "../base/FixedVector.h"
#include "../error/Result.h"

#include "IDriver.h"

namespace LoRaMesh
{

//==============================================================================
// Driver Manager
//==============================================================================

template <std::size_t MaxDrivers>
class DriverManager
{
public:

    using DriverList = FixedVector<IDriver*, MaxDrivers>;

    //----------------------------------------------------------------------
    // Registration
    //----------------------------------------------------------------------

    Result<void> registerDriver(IDriver* driver) noexcept;

    Result<void> unregisterDriver(IDriver* driver) noexcept;

    //----------------------------------------------------------------------
    // Lifecycle
    //----------------------------------------------------------------------

    Result<void> initialize() noexcept;

    Result<void> start() noexcept;

    Result<void> stop() noexcept;

    Result<void> reset() noexcept;

    //----------------------------------------------------------------------
    // Runtime
    //----------------------------------------------------------------------

    void update(std::uint32_t currentTime) noexcept;

    //----------------------------------------------------------------------
    // Lookup
    //----------------------------------------------------------------------

    [[nodiscard]]
    IDriver* find(DriverType type) noexcept;

    [[nodiscard]]
    const IDriver* find(DriverType type) const noexcept;

    //----------------------------------------------------------------------
    // Accessors
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr std::size_t size() const noexcept
    {
        return m_drivers.size();
    }

    [[nodiscard]]
    constexpr std::size_t capacity() const noexcept
    {
        return MaxDrivers;
    }

    [[nodiscard]]
    constexpr bool empty() const noexcept
    {
        return m_drivers.empty();
    }

private:

    DriverList m_drivers;
};

} // namespace LoRaMesh