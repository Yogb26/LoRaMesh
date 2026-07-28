/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : UARTDriver.h
 *  Description : ESP32 UART driver.
 *
 ******************************************************************************/

#pragma once

#include "../DriverBase.h"

#include "UARTConfig.h"
#include "UARTEvents.h"
#include "UARTStatistics.h"

namespace LoRaMesh
{

class UARTDriver final : public DriverBase
{
public:

    explicit UARTDriver(const UARTConfig& config = UARTConfig::Default()) noexcept;

    ~UARTDriver() override;

    UARTDriver(const UARTDriver&) = delete;
    UARTDriver& operator=(const UARTDriver&) = delete;

    UARTDriver(UARTDriver&&) = delete;
    UARTDriver& operator=(UARTDriver&&) = delete;

    //----------------------------------------------------------------------
    // Lifecycle
    //----------------------------------------------------------------------

    Result<void> initialize() noexcept override;

    Result<void> start() noexcept override;

    Result<void> stop() noexcept override;

    Result<void> reset() noexcept override;

    //----------------------------------------------------------------------
    // Runtime
    //----------------------------------------------------------------------

    void poll() noexcept override;

    [[nodiscard]]
    std::size_t available() const noexcept override;

    [[nodiscard]]
    bool connected() const noexcept override;

    [[nodiscard]]
    bool ready() const noexcept override;

    //----------------------------------------------------------------------
    // I/O
    //----------------------------------------------------------------------

    Result<std::size_t> write(
        const void* data,
        std::size_t length) noexcept override;

    Result<std::size_t> read(
        void* buffer,
        std::size_t length) noexcept override;

    Result<void> flush() noexcept override;

    //----------------------------------------------------------------------
    // Configuration
    //----------------------------------------------------------------------

    [[nodiscard]]
    const UARTConfig& config() const noexcept
    {
        return m_config;
    }

    Result<void> configure(
        const UARTConfig& config) noexcept;

    //----------------------------------------------------------------------
    // Statistics
    //----------------------------------------------------------------------

    [[nodiscard]]
    const UARTStatistics& statistics() const noexcept
    {
        return m_statistics;
    }

    void clearStatistics() noexcept
    {
        m_statistics.reset();
    }

private:

    Result<void> installDriver() noexcept;

    Result<void> uninstallDriver() noexcept;

    Result<void> applyConfiguration() noexcept;

private:

    UARTConfig m_config;

    UARTStatistics m_statistics;

    void* m_handle = nullptr;
};

} // namespace LoRaMesh