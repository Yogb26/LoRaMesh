/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : OTAService.h
 *  Description : Transport independent OTA service.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "../error/Result.h"

namespace LoRaMesh
{

//==============================================================================
// OTA Types
//==============================================================================

enum class OTAState : std::uint8_t
{
    Idle = 0,

    Preparing,

    Receiving,

    Verifying,

    Installing,

    Completed,

    Failed
};

enum class OTAResult : std::uint8_t
{
    Success = 0,

    InvalidImage,

    VerificationFailed,

    WriteFailed,

    Timeout,

    Cancelled
};

//==============================================================================
// OTA Information
//==============================================================================

struct OTAInfo
{
    std::uint32_t firmwareVersion = 0;

    std::uint32_t imageSize = 0;

    std::uint32_t bytesReceived = 0;

    std::uint32_t crc32 = 0;

    [[nodiscard]]
    constexpr bool complete() const noexcept
    {
        return imageSize != 0 &&
               bytesReceived >= imageSize;
    }

    [[nodiscard]]
    constexpr float progress() const noexcept
    {
        return imageSize == 0 ?
            0.0f :
            (100.0f * bytesReceived) / imageSize;
    }
};

//==============================================================================
// OTA Backend
//==============================================================================

class IOTABackend
{
public:

    virtual ~IOTABackend() = default;

    virtual Result<void> begin(
        std::uint32_t imageSize) noexcept = 0;

    virtual Result<void> write(
        const void* data,
        std::size_t length) noexcept = 0;

    virtual Result<void> verify() noexcept = 0;

    virtual Result<void> install() noexcept = 0;

    virtual void abort() noexcept = 0;
};

//==============================================================================
// OTA Listener
//==============================================================================

class IOTAListener
{
public:

    virtual ~IOTAListener() = default;

    virtual void onProgress(
        const OTAInfo& info) noexcept = 0;

    virtual void onCompleted(
        OTAResult result) noexcept = 0;
};

//==============================================================================
// OTA Service
//==============================================================================

class OTAService
{
public:

    explicit OTAService(
        IOTABackend& backend) noexcept
        :
        m_backend(backend)
    {
    }

    //----------------------------------------------------------------------
    // OTA Control
    //----------------------------------------------------------------------

    Result<void> begin(
        std::uint32_t imageSize) noexcept;

    Result<void> write(
        const void* data,
        std::size_t length) noexcept;

    Result<void> finish() noexcept;

    void cancel() noexcept;

    //----------------------------------------------------------------------
    // Runtime
    //----------------------------------------------------------------------

    void update(
        std::uint32_t currentTime) noexcept;

    //----------------------------------------------------------------------
    // Configuration
    //----------------------------------------------------------------------

    void setListener(
        IOTAListener* listener) noexcept
    {
        m_listener = listener;
    }

    //----------------------------------------------------------------------
    // Accessors
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr OTAState state() const noexcept
    {
        return m_state;
    }

    [[nodiscard]]
    constexpr const OTAInfo& info() const noexcept
    {
        return m_info;
    }

private:

    OTAState m_state = OTAState::Idle;

    OTAInfo m_info;

    IOTABackend& m_backend;

    IOTAListener* m_listener = nullptr;
};

} // namespace LoRaMesh