/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : MeshTransportAdapter.h
 *  Description : Adapter between Mesh and Transport layers.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

#include "../transport/core/ITransport.h"
#include "../transport/core/TransportTypes.h"
#include "../utils/Result.h"

namespace LoRaMesh
{

    /**
     * @brief Mesh-to-Transport adapter.
     *
     * This class decouples the Mesh layer from any specific transport
     * implementation (BLE, ESP-NOW, TCP, E22, etc.).
     */
    class MeshTransportAdapter
    {
    public:
        constexpr MeshTransportAdapter() noexcept = default;

        explicit MeshTransportAdapter(
            ITransport *transport) noexcept : m_transport(transport)
        {
        }

        //----------------------------------------------------------------------
        // Transport Management
        //----------------------------------------------------------------------

        void attach(
            ITransport *transport) noexcept
        {
            m_transport = transport;
        }

        [[nodiscard]]
        ITransport *transport() noexcept
        {
            return m_transport;
        }

        [[nodiscard]]
        const ITransport *transport() const noexcept
        {
            return m_transport;
        }

        [[nodiscard]]
        bool attached() const noexcept
        {
            return m_transport != nullptr;
        }

        //----------------------------------------------------------------------
        // Transport Operations
        //----------------------------------------------------------------------

        [[nodiscard]]
        Result<void> open() noexcept
        {
            if (!m_transport)
                return ErrorCode::NotInitialized;

            return m_transport->open();
        }

        [[nodiscard]]
        Result<void> close() noexcept
        {
            if (!m_transport)
                return ErrorCode::NotInitialized;

            return m_transport->close();
        }

        [[nodiscard]]
        Result<void> send(
            const Packet &packet) noexcept
        {
            if (!m_transport)
                return ErrorCode::NotInitialized;

            return m_transport->send(packet);
        }

        [[nodiscard]]
        Result<void> receive(
            Packet &packet) noexcept
        {
            if (!m_transport)
                return ErrorCode::NotInitialized;

            return m_transport->receive(packet);
        }

        [[nodiscard]]
        bool connected() const noexcept
        {
            return (m_transport != nullptr) &&
                   m_transport->isConnected();
        }

    private:
        ITransport *m_transport = nullptr;
    };

} // namespace LoRaMesh