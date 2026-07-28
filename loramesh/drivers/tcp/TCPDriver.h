#pragma once

#include "../core/DriverBase.h"
#include "../core/DriverTypes.h"

namespace LoRaMesh
{
namespace Drivers
{

class TCPDriver final : public DriverBase
{
public:

    TCPDriver() noexcept
        : DriverBase(DriverType::TCP, DriverMode::Duplex)
    {
    }

    Result<void> initialize() noexcept override
    {
        return Result<void>();
    }

    Result<void> start() noexcept override
    {
        return Result<void>();
    }

    Result<void> stop() noexcept override
    {
        return Result<void>();
    }

    Result<void> reset() noexcept override
    {
        return Result<void>();
    }

    void poll() noexcept override
    {
    }

    [[nodiscard]]
    DriverState state() const noexcept override
    {
        return m_state;
    }

    [[nodiscard]]
    DriverCapabilities capabilities() const noexcept override
    {
        return static_cast<DriverCapabilities>(0);
    }

private:

    DriverState m_state = DriverState::Stopped;
};

} // namespace Drivers
} // namespace LoRaMesh
