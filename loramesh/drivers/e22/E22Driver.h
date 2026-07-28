/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : E22Driver.h
 *  Description : Ebyte E22 LoRa radio driver.
 *
 ******************************************************************************/

#pragma once

#include "../DriverBase.h"
#include "../uart/UARTDriver.h"

#include "E22Config.h"
#include "E22Events.h"
#include "E22Statistics.h"
#include "E22Protocol.h"

namespace LoRaMesh
{

class E22Driver final : public DriverBase
{
public:

    explicit E22Driver(UARTDriver& uart,
                       const E22Config& config = E22Config::Default()) noexcept;

    ~E22Driver() override = default;

    E22Driver(const E22Driver&) = delete;
    E22Driver& operator=(const E22Driver&) = delete;

    E22Driver(E22Driver&&) = delete;
    E22Driver& operator=(E22Driver&&) = delete;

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

    //----------------------------------------------------------------------
    // Configuration
    //----------------------------------------------------------------------

    Result<E22Config> readConfiguration() noexcept;

    Result<void> writeConfiguration(
        const E22Config& config,
        bool permanent = false) noexcept;

    //----------------------------------------------------------------------
    // Radio Control
    //----------------------------------------------------------------------

    Result<void> setMode(E22Mode mode) noexcept;

    [[nodiscard]]
    E22Mode mode() const noexcept;

    Result<VersionInfo> readVersion() noexcept;

    Result<void> factoryReset() noexcept;

    //----------------------------------------------------------------------
    // Data
    //----------------------------------------------------------------------

    Result<std::size_t> write(
        const void* data,
        std::size_t length) noexcept override;

    Result<std::size_t> read(
        void* buffer,
        std::size_t length) noexcept override;

    [[nodiscard]]
    std::size_t available() const noexcept override;

    Result<void> flush() noexcept override;

    //----------------------------------------------------------------------
    // Information
    //----------------------------------------------------------------------

    [[nodiscard]]
    const E22Config& config() const noexcept
    {
        return m_config;
    }

    [[nodiscard]]
    const E22Statistics& statistics() const noexcept
    {
        return m_statistics;
    }

private:

    Result<void> applyConfiguration() noexcept;

    Result<void> waitForAUX() noexcept;

    Result<void> sendCommand(
        const std::uint8_t* data,
        std::size_t length) noexcept;

    Result<std::size_t> receiveResponse(
        std::uint8_t* buffer,
        std::size_t capacity) noexcept;

private:

    UARTDriver& m_uart;

    E22Config m_config;

    E22Statistics m_statistics;

    E22Mode m_mode { E22Mode::Normal };
};

} // namespace LoRaMesh