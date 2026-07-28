/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : UARTTransport.h
 *  Description : UART transport implementation.
 *
 ******************************************************************************/

#pragma once

#include "../TransportBase.h"
#include "../../drivers/uart/UARTDriver.h"

namespace LoRaMesh
{

class UARTTransport final : public TransportBase
{
public:

    explicit UARTTransport(UARTDriver& driver) noexcept;

    ~UARTTransport() override = default;

    UARTTransport(const UARTTransport&) = delete;
    UARTTransport& operator=(const UARTTransport&) = delete;

    UARTTransport(UARTTransport&&) = delete;
    UARTTransport& operator=(UARTTransport&&) = delete;

    //----------------------------------------------------------------------
    // Lifecycle
    //----------------------------------------------------------------------

    Result<void> initialize() noexcept override;
    Result<void> start() noexcept override;
    Result<void> stop() noexcept override;

    //----------------------------------------------------------------------
    // Runtime
    //----------------------------------------------------------------------

    void poll() noexcept override;

    [[nodiscard]]
    bool available() const noexcept override;

    //----------------------------------------------------------------------
    // Packet I/O
    //----------------------------------------------------------------------

    Result<void> send(const Packet& packet) noexcept override;

    Result<Packet> receive() noexcept override;

private:

    UARTDriver& m_driver;
};

} // namespace LoRaMesh