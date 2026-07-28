/******************************************************************************
 * LoRaMeshSDK - DeviceIdentity.h
 * Unified device identity (Base layer aggregate).
 ******************************************************************************/

#pragma once

#include "DeviceID.h"
#include "IPv4Address.h"
#include "IPv6Address.h"
#include "MACAddress.h"
#include "UUID.h"

namespace LoRaMesh
{

struct DeviceIdentity
{
    DeviceID deviceId{};
    UUID uuid{};
    MACAddress macAddress{};
    IPv4Address ipv4Address{};
    IPv6Address ipv6Address{};

    [[nodiscard]]
    bool isValid() const noexcept
    {
        return deviceId.c_str()[0] != '\0' || !uuid.isZero() || !macAddress.isZero();
    }
};

} // namespace LoRaMesh
