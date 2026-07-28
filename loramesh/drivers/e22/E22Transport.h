./******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : E22Transport.h
 *  Description : E22 transport implementation.
 *
 ******************************************************************************/

#pragma once

#include "../TransportBase.h"
#include "../../drivers/e22/E22Driver.h"

namespace LoRaMesh
{

class E22Transport final : public TransportBase
{
public:

    explicit E22Transport(E22Driver& driver) noexcept;

    ~E22Transport() override = default;

    E22Transport(const E22Transport&) = delete;
    E22Transport& operator=(const E22Transport&) = delete;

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

    E22Driver& m_driver;
};

} // namespace LoRaMesh