/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : PacketDecoder.h
 * Description : Streaming packet decoder.
 *
 * Copyright (c) 2026
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include <loramesh/base/Result.h>
#include <loramesh/packet/Packet.h>
#include <loramesh/packet/PacketView.h>
#include <loramesh/codec/CodecTypes.h>

namespace LoRaMesh
{

    /**
     * @brief Streaming packet decoder.
     *
     * Decodes an incoming byte stream into a Packet.
     *
     * Expected frame format:
     *
     * +------+--------+---------+------+
     * | SOF  | Length | Payload | CRC  |
     * +------+--------+---------+------+
     *
     * PacketDecoder processes one byte at a time.
     */
    template <std::size_t Capacity>
    class PacketDecoder
    {
    public:
        using PacketType = Packet<Capacity>;

        /**
         * @brief Constructor.
         *
         * The decoder writes directly into the supplied packet.
         */
        explicit PacketDecoder(PacketType &packet) noexcept;

        ~PacketDecoder() = default;

        PacketDecoder(const PacketDecoder &) = delete;
        PacketDecoder &operator=(const PacketDecoder &) = delete;

        /**
         * @brief Reset decoder state.
         */
        void reset() noexcept;

        /**
         * @brief Feed one byte into the decoder.
         *
         * @param byte Incoming byte.
         *
         * @return
         *      Result(false) -> packet not complete
         *      Result(true)  -> packet completed
         *      Error         -> decode error
         */
        [[nodiscard]]
        Result<bool> process(uint8_t byte) noexcept;

        /**
         * @brief Returns true if a complete packet is available.
         */
        [[nodiscard]]
        bool packetAvailable() const noexcept;

        /**
         * @brief Returns decoded packet.
         */
        [[nodiscard]]
        PacketView packet() const noexcept;

        /**
         * @brief Current decoder state.
         */
        [[nodiscard]]
        DecoderState state() const noexcept;

        /**
         * @brief Bytes received so far.
         */
        [[nodiscard]]
        std::size_t bytesReceived() const noexcept;

        /**
         * @brief Expected payload length.
         */
        [[nodiscard]]
        std::size_t expectedLength() const noexcept;

    private:
        Result<void> processSOF(uint8_t byte) noexcept;

        Result<void> processLengthLow(uint8_t byte) noexcept;

        Result<void> processLengthHigh(uint8_t byte) noexcept;

        Result<void> processPayload(uint8_t byte) noexcept;

        Result<void> processCRCLow(uint8_t byte) noexcept;

        Result<bool> processCRCHigh(uint8_t byte) noexcept;

    private:
        PacketType &m_packet;

        DecoderState m_state{DecoderState::WaitSOF};

        uint16_t m_expectedLength{0};

        uint16_t m_receivedBytes{0};

        uint16_t m_receivedCRC{0};

        uint16_t m_calculatedCRC{0};

        bool m_packetAvailable{false};
    };

} // namespace LoRaMesh