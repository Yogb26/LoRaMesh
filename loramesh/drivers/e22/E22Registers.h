/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : E22Registers.h
 *  Description : E22 register definitions.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

namespace LoRaMesh::E22
{

//=============================================================================
// Commands
//=============================================================================

inline constexpr std::uint8_t CMD_READ_REGISTER      = 0xC1;
inline constexpr std::uint8_t CMD_WRITE_REGISTER     = 0xC0;
inline constexpr std::uint8_t CMD_WRITE_REGISTER_ROM = 0xC2;

inline constexpr std::uint8_t CMD_READ_VERSION       = 0xC3;
inline constexpr std::uint8_t CMD_RESET              = 0xC4;

//=============================================================================
// Register Addresses
//=============================================================================

inline constexpr std::uint8_t REG_ADDH   = 0x00;
inline constexpr std::uint8_t REG_ADDL   = 0x01;
inline constexpr std::uint8_t REG_NETID  = 0x02;
inline constexpr std::uint8_t REG_REG0   = 0x03;
inline constexpr std::uint8_t REG_REG1   = 0x04;
inline constexpr std::uint8_t REG_REG2   = 0x05;
inline constexpr std::uint8_t REG_REG3   = 0x06;
inline constexpr std::uint8_t REG_CRYPTH = 0x07;
inline constexpr std::uint8_t REG_CRYPTL = 0x08;

inline constexpr std::uint8_t REGISTER_COUNT = 9;

//=============================================================================
// REG0
//=============================================================================

inline constexpr std::uint8_t UART_BAUD_MASK = 0b11100000;
inline constexpr std::uint8_t PARITY_MASK    = 0b00011000;
inline constexpr std::uint8_t AIR_RATE_MASK  = 0b00000111;

//=============================================================================
// REG1
//=============================================================================

inline constexpr std::uint8_t SUB_PACKET_MASK = 0b11000000;
inline constexpr std::uint8_t RSSI_AMBIENT    = 0b00100000;
inline constexpr std::uint8_t POWER_MASK      = 0b00000011;

//=============================================================================
// REG2
//=============================================================================

inline constexpr std::uint8_t CHANNEL_MASK = 0xFF;

//=============================================================================
// REG3
//=============================================================================

inline constexpr std::uint8_t RSSI_ENABLE   = 0b10000000;
inline constexpr std::uint8_t FIXED_MODE    = 0b01000000;
inline constexpr std::uint8_t LBT_ENABLE    = 0b00010000;
inline constexpr std::uint8_t WOR_ENABLE    = 0b00001000;
inline constexpr std::uint8_t WOR_MASK      = 0b00000111;

} // namespace LoRaMesh::E22