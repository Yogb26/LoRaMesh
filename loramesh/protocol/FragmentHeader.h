/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : FragmentHeader.h
 *  Description : Packet fragmentation header.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{

/**
 * @brief Fragment information header.
 *
 * Used when a payload is split across multiple packets.
 *
 * Serialized Size : 6 Bytes
 *
 * Byte Layout
 * -------------------------------------------------------------------------
 * Byte 0-1 : Message ID
 * Byte 2   : Fragment Index
 * Byte 3   : Total Fragments
 * Byte 4-5 : Fragment Size
 */
struct FragmentHeader
{
    /**
     * @brief Unique fragmented message identifier.
     */
    uint16_t messageId = 0;

    /**
     * @brief Zero-based fragment number.
     */
    uint8_t fragmentIndex = 0;

    /**
     * @brief Total number of fragments.
     */
    uint8_t totalFragments = 1;

    /**
     * @brief Payload size contained in this fragment.
     */
    uint16_t fragmentSize = 0;

    //----------------------------------------------------------------------
    // Helpers
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr bool isFirst() const noexcept
    {
        return fragmentIndex == 0;
    }

    [[nodiscard]]
    constexpr bool isLast() const noexcept
    {
        return totalFragments > 0 &&
               fragmentIndex == (totalFragments - 1);
    }

    [[nodiscard]]
    constexpr bool isSingleFragment() const noexcept
    {
        return totalFragments == 1;
    }

    [[nodiscard]]
    constexpr bool hasMoreFragments() const noexcept
    {
        return !isLast();
    }

    //----------------------------------------------------------------------
    // Reset
    //----------------------------------------------------------------------

    constexpr void reset() noexcept
    {
        *this = {};
    }

    //----------------------------------------------------------------------
    // Validation
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr bool isValid() const noexcept
    {
        return
            totalFragments > 0 &&
            fragmentIndex < totalFragments;
    }

    //----------------------------------------------------------------------
    // Constants
    //----------------------------------------------------------------------

    static constexpr std::size_t SerializedSize = 6;
};

} // namespace LoRaMesh