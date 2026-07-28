/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : IApplication.h
 *  Description : Base application interface.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

#include "../error/Result.h"

namespace LoRaMesh
{

//==============================================================================
// IApplication
//==============================================================================

class IApplication
{
public:

    virtual ~IApplication() = default;

    //----------------------------------------------------------------------
    // Lifecycle
    //----------------------------------------------------------------------

    virtual Result<void> initialize() noexcept = 0;

    virtual Result<void> start() noexcept = 0;

    virtual Result<void> stop() noexcept = 0;

    virtual void reset() noexcept = 0;

    //----------------------------------------------------------------------
    // Runtime
    //----------------------------------------------------------------------

    virtual void update(std::uint32_t currentTime) noexcept = 0;

    //----------------------------------------------------------------------
    // Status
    //----------------------------------------------------------------------

    [[nodiscard]]
    virtual bool running() const noexcept = 0;

    [[nodiscard]]
    virtual const char* name() const noexcept = 0;
};

} // namespace LoRaMesh