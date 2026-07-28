/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : DriverError.h
 *  Description : Driver-specific error definitions.
 *
 ******************************************************************************/

#pragma once

#include "../error/Error.h"

namespace LoRaMesh
{

//==============================================================================
// Driver Error Codes
//==============================================================================

enum class DriverError : std::uint8_t
{
    None = 0,

    NotInitialized,

    AlreadyInitialized,

    AlreadyStarted,

    NotStarted,

    InvalidConfiguration,

    InvalidParameter,

    UnsupportedOperation,

    DeviceNotFound,

    DeviceBusy,

    Timeout,

    BufferOverflow,

    BufferUnderflow,

    CommunicationFailure,

    CRCError,

    FrameError,

    ParityError,

    HardwareFailure
};

//==============================================================================
// Driver Error Helpers
//==============================================================================

namespace DriverErrors
{

[[nodiscard]]
constexpr Error notInitialized() noexcept
{
    return Error::invalidState(ErrorDomain::Driver);
}

[[nodiscard]]
constexpr Error alreadyInitialized() noexcept
{
    return Error::alreadyInitialized(ErrorDomain::Driver);
}

[[nodiscard]]
constexpr Error alreadyStarted() noexcept
{
    return Error::alreadyExists(ErrorDomain::Driver);
}

[[nodiscard]]
constexpr Error invalidConfiguration() noexcept
{
    return Error::configuration(ErrorDomain::Driver);
}

[[nodiscard]]
constexpr Error invalidParameter() noexcept
{
    return Error::invalidArgument(ErrorDomain::Driver);
}

[[nodiscard]]
constexpr Error unsupported() noexcept
{
    return Error::unsupported(ErrorDomain::Driver);
}

[[nodiscard]]
constexpr Error busy() noexcept
{
    return Error::busy(ErrorDomain::Driver);
}

[[nodiscard]]
constexpr Error timeout() noexcept
{
    return Error::timeout(ErrorDomain::Driver);
}

[[nodiscard]]
constexpr Error overflow() noexcept
{
    return Error::overflow(ErrorDomain::Driver);
}

[[nodiscard]]
constexpr Error underflow() noexcept
{
    return Error::underflow(ErrorDomain::Driver);
}

[[nodiscard]]
constexpr Error communicationFailure() noexcept
{
    return Error::communication(ErrorDomain::Driver);
}

[[nodiscard]]
constexpr Error hardwareFailure() noexcept
{
    return Error::hardware(ErrorDomain::Driver);
}

} // namespace DriverErrors

} // namespace LoRaMesh