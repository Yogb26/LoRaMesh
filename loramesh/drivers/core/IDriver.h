/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : IDriver.h
 *  Description : Base interface for all hardware drivers.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include <loramesh/base/Result.h>
#include <loramesh/error/Error.h>
#include "DriverTypes.h"

namespace LoRaMesh
{

//==============================================================================
// IDriver
//==============================================================================

class IDriver
{
public:

    virtual ~IDriver() = default;

    //--------------------------------------------------------------------------
    // Information
    //--------------------------------------------------------------------------

    [[nodiscard]]
    virtual DriverType type() const noexcept = 0;

    [[nodiscard]]
    virtual DriverState state() const noexcept = 0;

    [[nodiscard]]
    virtual DriverMode mode() const noexcept = 0;

    [[nodiscard]]
    virtual DriverCapabilities capabilities() const noexcept = 0;

    //--------------------------------------------------------------------------
    // Lifecycle
    //--------------------------------------------------------------------------

    [[nodiscard]]
    virtual Result<void> initialize() noexcept = 0;

    [[nodiscard]]
    virtual Result<void> start() noexcept = 0;

    [[nodiscard]]
    virtual Result<void> stop() noexcept = 0;

    virtual void reset() noexcept = 0;

    //--------------------------------------------------------------------------
    // Runtime
    //--------------------------------------------------------------------------

    virtual void poll() noexcept = 0;

    [[nodiscard]]
    virtual bool ready() const noexcept = 0;

    [[nodiscard]]
    virtual bool connected() const noexcept = 0;

    //--------------------------------------------------------------------------
    // Raw I/O
    //--------------------------------------------------------------------------

    [[nodiscard]]
    virtual Result<std::size_t> write(
        const void* data,
        std::size_t length) noexcept = 0;

    [[nodiscard]]
    virtual Result<std::size_t> read(
        void* buffer,
        std::size_t length) noexcept = 0;

    [[nodiscard]]
    virtual std::size_t available() const noexcept = 0;

    virtual void flush() noexcept = 0;

protected:

    constexpr IDriver() noexcept = default;

    IDriver(const IDriver&) = delete;
    IDriver& operator=(const IDriver&) = delete;

    IDriver(IDriver&&) = delete;
    IDriver& operator=(IDriver&&) = delete;
};

} // namespace LoRaMesh