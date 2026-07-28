/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : PacketEncoder.h
 * Description : Packet to wire format encoder.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

#include <loramesh/base/Result.h>
#include <loramesh/packet/Packet.h>
#include <loramesh/packet/PacketView.h>

namespace LoRaMesh
{

template<std::size_t OutputCapacity>
class PacketEncoder
{
public:

    using OutputPacket = Packet<OutputCapacity>;

    PacketEncoder() = default;

    /**
     * @brief Encode packet into transport frame.
     *
     * Frame Format:
     *
     * +------+--------+---------+------+
     * | SOF  | Length | Payload | CRC  |
     * +------+--------+---------+------+
     *
     */
    [[nodiscard]]
    Result<void> encode(
        const PacketView& input,
        OutputPacket& output) const noexcept;

private:

    [[nodiscard]]
    Result<void> writeHeader(
        uint16_t payloadLength,
        OutputPacket& output) const noexcept;

    [[nodiscard]]
    Result<void> writePayload(
        const PacketView& input,
        OutputPacket& output) const noexcept;

    [[nodiscard]]
    Result<void> writeCRC(
        OutputPacket& output) const noexcept;
};

} // namespace LoRaMesh