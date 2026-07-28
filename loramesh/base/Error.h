/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : Error.h
 * Description : Common error definitions.
 *
 * Copyright (c) 2026
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

namespace LoRaMesh
{

    //==============================================================================
    // Error Domain
    //==============================================================================

    enum class ErrorDomain : std::uint8_t
    {
        None = 0,

        General,

        IO,

        Packet,

        Serialization,

        Checksum,

        Transport,

        Event,

        Logger,

        Driver,

        Protocol,

        Application
    };

    //==============================================================================
    // Error Code
    //==============================================================================

    enum class ErrorCode : std::uint16_t
    {
        Success = 0,

        Unknown,

        InvalidArgument,

        InvalidState,

        NotInitialized,

        AlreadyInitialized,

        Unsupported,

        NotFound,

        Busy,

        Timeout,

        Overflow,

        Underflow,

        BufferOverflow,

        BufferUnderflow,

        ResourceUnavailable,

        CommunicationError,

        IntegrityError,

        EncodingError,

        DecodingError,

        InternalError,

        CRCFailure,

        Disconnected,

        AuthenticationFailed,

        PermissionDenied,

        AlreadyExists,

        Cancelled,

        NotSupported,

        QueueFull,

        QueueEmpty
    };

    //==============================================================================
    // Error
    //==============================================================================

    struct Error
    {
        ErrorDomain domain = ErrorDomain::None;
        ErrorCode code = ErrorCode::Success;

        constexpr Error() noexcept = default;

        constexpr Error(
            ErrorDomain d,
            ErrorCode c) noexcept
            : domain(d),
              code(c)
        {
        }

        [[nodiscard]]
        constexpr bool success() const noexcept
        {
            return code == ErrorCode::Success;
        }

        [[nodiscard]]
        constexpr bool failure() const noexcept
        {
            return !success();
        }

        [[nodiscard]]
        constexpr explicit operator bool() const noexcept
        {
            return success();
        }

        //------------------------------------------------------------
        // Factory Helpers
        //------------------------------------------------------------

        [[nodiscard]]
        static constexpr Error ok() noexcept
        {
            return {ErrorDomain::None, ErrorCode::Success};
        }

        [[nodiscard]]
        static constexpr Error timeout(ErrorDomain domain) noexcept
        {
            return {domain, ErrorCode::Timeout};
        }

        [[nodiscard]]
        static constexpr Error invalidArgument(ErrorDomain domain) noexcept
        {
            return {domain, ErrorCode::InvalidArgument};
        }

        [[nodiscard]]
        static constexpr Error invalidState(ErrorDomain domain) noexcept
        {
            return {domain, ErrorCode::InvalidState};
        }

        [[nodiscard]]
        static constexpr Error notFound(ErrorDomain domain) noexcept
        {
            return {domain, ErrorCode::NotFound};
        }

        [[nodiscard]]
        static constexpr Error communication(ErrorDomain domain) noexcept
        {
            return {domain, ErrorCode::CommunicationError};
        }

        [[nodiscard]]
        static constexpr Error integrity(ErrorDomain domain) noexcept
        {
            return {domain, ErrorCode::IntegrityError};
        }

        [[nodiscard]]
        static constexpr Error internal(ErrorDomain domain) noexcept
        {
            return {domain, ErrorCode::InternalError};
        }

        [[nodiscard]]
        static constexpr Error bufferOverflow(ErrorDomain domain) noexcept
        {
            return {domain, ErrorCode::BufferOverflow};
        }

        [[nodiscard]]
        static constexpr Error bufferUnderflow(ErrorDomain domain) noexcept
        {
            return {domain, ErrorCode::BufferUnderflow};
        }

        [[nodiscard]]
        static constexpr Error unsupported(ErrorDomain domain) noexcept
        {
            return {domain, ErrorCode::Unsupported};
        }

        [[nodiscard]]
        static constexpr Error busy(ErrorDomain domain) noexcept
        {
            return {domain, ErrorCode::Busy};
        }

        [[nodiscard]]
        static constexpr Error overflow(ErrorDomain domain) noexcept
        {
            return {domain, ErrorCode::Overflow};
        }

        [[nodiscard]]
        static constexpr Error underflow(ErrorDomain domain) noexcept
        {
            return {domain, ErrorCode::Underflow};
        }

        [[nodiscard]]
        static constexpr Error resourceUnavailable(ErrorDomain domain) noexcept
        {
            return {domain, ErrorCode::ResourceUnavailable};
        }

        [[nodiscard]]
        static constexpr Error encoding(ErrorDomain domain) noexcept
        {
            return {domain, ErrorCode::EncodingError};
        }

        [[nodiscard]]
        static constexpr Error decoding(ErrorDomain domain) noexcept
        {
            return {domain, ErrorCode::DecodingError};
        }

        constexpr bool operator!() const noexcept;

        constexpr const char* toString() const noexcept;
        
    };

    //==============================================================================
    // Comparison Operators
    //==============================================================================

    [[nodiscard]]
    constexpr bool
    operator==(
        const Error &lhs,
        const Error &rhs) noexcept
    {
        return lhs.domain == rhs.domain &&
               lhs.code == rhs.code;
    }

    [[nodiscard]]
    constexpr bool
    operator!=(
        const Error &lhs,
        const Error &rhs) noexcept
    {
        return !(lhs == rhs);
    }

} // namespace LoRaMesh