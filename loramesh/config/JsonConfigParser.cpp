/******************************************************************************
 * LoRaMeshSDK - JsonConfigParser.cpp
 ******************************************************************************/

#include "JsonConfigParser.h"
#include "../base/Error.h"

#include <cstdio>
#include <cstring>

namespace LoRaMesh
{

namespace
{

const char* skipWhitespace(const char* p) noexcept
{
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n')
    {
        ++p;
    }
    return p;
}

const char* findKey(const char* json, const char* key) noexcept
{
    if (json == nullptr || key == nullptr)
    {
        return nullptr;
    }

    const std::size_t keyLen = std::strlen(key);
    for (const char* p = json; *p != '\0'; ++p)
    {
        if (*p != '"')
        {
            continue;
        }

        ++p;
        if (std::strncmp(p, key, keyLen) != 0 || p[keyLen] != '"')
        {
            continue;
        }

        p += keyLen + 1U;
        p = skipWhitespace(p);
        if (*p != ':')
        {
            continue;
        }
        ++p;
        return skipWhitespace(p);
    }

    return nullptr;
}

bool readQuotedString(const char* valueStart, char* out, std::size_t capacity) noexcept
{
    if (valueStart == nullptr || *valueStart != '"' || out == nullptr || capacity == 0U)
    {
        return false;
    }

    ++valueStart;
    std::size_t len = 0U;

    for (; valueStart[len] != '\0' && valueStart[len] != '"'; ++len)
    {
        if (len + 1U >= capacity)
        {
            return false;
        }
        out[len] = valueStart[len];
    }

    if (valueStart[len] != '"')
    {
        return false;
    }

    out[len] = '\0';
    return true;
}

bool readBool(const char* valueStart, bool& out) noexcept
{
    if (valueStart == nullptr)
    {
        return false;
    }

    if (std::strncmp(valueStart, "true", 4) == 0)
    {
        out = true;
        return true;
    }

    if (std::strncmp(valueStart, "false", 5) == 0)
    {
        out = false;
        return true;
    }

    return false;
}

bool readUint16(const char* valueStart, std::uint16_t& out) noexcept
{
    if (valueStart == nullptr || *valueStart < '0' || *valueStart > '9')
    {
        return false;
    }

    unsigned long value = 0UL;
    for (const char* p = valueStart; *p >= '0' && *p <= '9'; ++p)
    {
        value = (value * 10UL) + static_cast<unsigned long>(*p - '0');
        if (value > 65535UL)
        {
            return false;
        }
    }

    out = static_cast<std::uint16_t>(value);
    return true;
}

bool readUint32(const char* valueStart, std::uint32_t& out) noexcept
{
    if (valueStart == nullptr || *valueStart < '0' || *valueStart > '9')
    {
        return false;
    }

    unsigned long value = 0UL;
    for (const char* p = valueStart; *p >= '0' && *p <= '9'; ++p)
    {
        value = (value * 10UL) + static_cast<unsigned long>(*p - '0');
    }

    out = static_cast<std::uint32_t>(value);
    return true;
}

bool readUint8(const char* valueStart, std::uint8_t& out) noexcept
{
    std::uint16_t value = 0U;
    if (!readUint16(valueStart, value) || value > 255U)
    {
        return false;
    }
    out = static_cast<std::uint8_t>(value);
    return true;
}

void copyStringField(std::array<char, ConfigStringMax>& field, const char* json, const char* key) noexcept
{
    char temp[ConfigStringMax]{};
    const char* value = findKey(json, key);
    if (value != nullptr && readQuotedString(value, temp, sizeof(temp)))
    {
        std::strncpy(field.data(), temp, field.size() - 1U);
        field[field.size() - 1U] = '\0';
    }
}

Result<void> applyIdentityFields(DeviceConfig& config, const char* json) noexcept
{
    char temp[ConfigStringMax]{};

    const char* deviceId = findKey(json, "DeviceID");
    if (deviceId != nullptr && readQuotedString(deviceId, temp, sizeof(temp)))
    {
        const auto parsed = DeviceID::parse(temp);
        if (!parsed)
        {
            return Result<void>(parsed.error());
        }
        config.identity.deviceId = parsed.value();
    }

    const char* uuid = findKey(json, "UUID");
    if (uuid != nullptr && readQuotedString(uuid, temp, sizeof(temp)))
    {
        const auto parsed = UUID::parse(temp);
        if (!parsed)
        {
            return Result<void>(parsed.error());
        }
        config.identity.uuid = parsed.value();
    }

    const char* mac = findKey(json, "MACAddress");
    if (mac != nullptr && readQuotedString(mac, temp, sizeof(temp)))
    {
        const auto parsed = MACAddress::parse(temp);
        if (!parsed)
        {
            return Result<void>(parsed.error());
        }
        config.identity.macAddress = parsed.value();
    }

    const char* ipv4 = findKey(json, "IPv4Address");
    if (ipv4 != nullptr && readQuotedString(ipv4, temp, sizeof(temp)))
    {
        const auto parsed = IPv4Address::parse(temp);
        if (!parsed)
        {
            return Result<void>(parsed.error());
        }
        config.identity.ipv4Address = parsed.value();
    }

    const char* ipv6 = findKey(json, "IPv6Address");
    if (ipv6 != nullptr && readQuotedString(ipv6, temp, sizeof(temp)))
    {
        const auto parsed = IPv6Address::parse(temp);
        if (!parsed)
        {
            return Result<void>(parsed.error());
        }
        config.identity.ipv6Address = parsed.value();
    }

    return Result<void>();
}

Result<void> applyTransportFields(DeviceConfig& config, const char* json) noexcept
{
    bool enabled = false;

    const char* bleEnabled = findKey(json, "BLEEnabled");
    if (bleEnabled != nullptr && readBool(bleEnabled, enabled))
    {
        config.ble.enabled = enabled;
    }

    copyStringField(config.ble.deviceName, json, "BLEDeviceName");
    copyStringField(config.ble.serviceUuid, json, "BLEServiceUUID");
    copyStringField(config.ble.configCharUuid, json, "BLEConfigCharUUID");
    copyStringField(config.ble.dataCharUuid, json, "BLEDataCharUUID");

    const char* tcpEnabled = findKey(json, "TCPEnabled");
    if (tcpEnabled != nullptr && readBool(tcpEnabled, enabled))
    {
        config.tcp.enabled = enabled;
    }

    char host[ConfigStringMax]{};
    const char* tcpHost = findKey(json, "TCPHost");
    if (tcpHost != nullptr && readQuotedString(tcpHost, host, sizeof(host)))
    {
        const auto parsed = IPv4Address::parse(host);
        if (parsed)
        {
            config.tcp.host = parsed.value();
        }
    }

    const char* tcpPort = findKey(json, "TCPPort");
    if (tcpPort != nullptr)
    {
        readUint16(tcpPort, config.tcp.port);
    }

    const char* e22Enabled = findKey(json, "E22Enabled");
    if (e22Enabled != nullptr && readBool(e22Enabled, enabled))
    {
        config.e22.enabled = enabled;
    }

    const char* e22Address = findKey(json, "E22Address");
    if (e22Address != nullptr)
    {
        readUint8(e22Address, config.e22.address);
    }

    const char* e22Channel = findKey(json, "E22Channel");
    if (e22Channel != nullptr)
    {
        readUint8(e22Channel, config.e22.channel);
    }

    const char* e22Baud = findKey(json, "E22BaudRate");
    if (e22Baud != nullptr)
    {
        readUint32(e22Baud, config.e22.baudRate);
    }

    const char* espEnabled = findKey(json, "ESPNowEnabled");
    if (espEnabled != nullptr && readBool(espEnabled, enabled))
    {
        config.espNow.enabled = enabled;
    }

    char peerMac[ConfigStringMax]{};
    const char* espPeer = findKey(json, "ESPNowPeerMAC");
    if (espPeer != nullptr && readQuotedString(espPeer, peerMac, sizeof(peerMac)))
    {
        const auto parsed = MACAddress::parse(peerMac);
        if (parsed)
        {
            config.espNow.peerMac = parsed.value();
        }
    }

    const char* espChannel = findKey(json, "ESPNowChannel");
    if (espChannel != nullptr)
    {
        readUint8(espChannel, config.espNow.channel);
    }

    const char* bleToE22 = findKey(json, "BridgeBleToE22");
    if (bleToE22 != nullptr)
    {
        readBool(bleToE22, config.bridge.bleToE22);
    }

    const char* e22ToEsp = findKey(json, "BridgeE22ToEspNow");
    if (e22ToEsp != nullptr)
    {
        readBool(e22ToEsp, config.bridge.e22ToEspNow);
    }

    return Result<void>();
}

} // namespace

Result<DeviceConfig> JsonConfigParser::parse(const char* json) noexcept
{
    if (json == nullptr)
    {
        return Result<DeviceConfig>(ErrorCode::InvalidArgument);
    }

    DeviceConfig config{};

    const auto identityResult = applyIdentityFields(config, json);
    if (!identityResult)
    {
        return Result<DeviceConfig>(identityResult.error());
    }

    const auto transportResult = applyTransportFields(config, json);
    if (!transportResult)
    {
        return Result<DeviceConfig>(transportResult.error());
    }

    return Result<DeviceConfig>(config);
}

Result<void> JsonConfigParser::applyPatch(DeviceConfig& config, const char* json) noexcept
{
    if (json == nullptr)
    {
        return Result<void>(ErrorCode::InvalidArgument);
    }

    const auto identityResult = applyIdentityFields(config, json);
    if (!identityResult)
    {
        return identityResult;
    }

    return applyTransportFields(config, json);
}

Result<void> JsonConfigParser::serialize(const DeviceConfig& config,
                                         char* buffer,
                                         std::size_t capacity) noexcept
{
    if (buffer == nullptr || capacity < 128U)
    {
        return Result<void>(ErrorCode::InvalidArgument);
    }

    char deviceId[DeviceIdMaxLength]{};
    char uuidText[37]{};
    char macText[18]{};
    char ipv4Text[16]{};
    char ipv6Text[40]{};
    char peerMacText[18]{};

    if (config.identity.deviceId.c_str()[0] != '\0')
    {
        config.identity.deviceId.toString(deviceId, sizeof(deviceId));
    }
    if (!config.identity.uuid.isZero())
    {
        config.identity.uuid.toString(uuidText, sizeof(uuidText));
    }
    if (!config.identity.macAddress.isZero())
    {
        config.identity.macAddress.toString(macText, sizeof(macText));
    }
    config.identity.ipv4Address.toString(ipv4Text, sizeof(ipv4Text));
    if (!config.identity.ipv6Address.isZero())
    {
        config.identity.ipv6Address.toString(ipv6Text, sizeof(ipv6Text));
    }
    if (!config.espNow.peerMac.isZero())
    {
        config.espNow.peerMac.toString(peerMacText, sizeof(peerMacText));
    }

    char tcpHost[16]{};
    config.tcp.host.toString(tcpHost, sizeof(tcpHost));

    const int written = snprintf(
        buffer,
        capacity,
        "{"
        "\"DeviceID\":\"%s\","
        "\"UUID\":\"%s\","
        "\"MACAddress\":\"%s\","
        "\"IPv4Address\":\"%s\","
        "\"IPv6Address\":\"%s\","
        "\"BLEEnabled\":%s,"
        "\"BLEDeviceName\":\"%s\","
        "\"TCPEnabled\":%s,"
        "\"TCPHost\":\"%s\","
        "\"TCPPort\":%u,"
        "\"E22Enabled\":%s,"
        "\"E22Address\":%u,"
        "\"E22Channel\":%u,"
        "\"E22BaudRate\":%lu,"
        "\"ESPNowEnabled\":%s,"
        "\"ESPNowPeerMAC\":\"%s\","
        "\"ESPNowChannel\":%u,"
        "\"BridgeBleToE22\":%s,"
        "\"BridgeE22ToEspNow\":%s"
        "}",
        deviceId,
        uuidText,
        macText,
        ipv4Text,
        ipv6Text,
        config.ble.enabled ? "true" : "false",
        config.ble.deviceName.data(),
        config.tcp.enabled ? "true" : "false",
        tcpHost,
        static_cast<unsigned>(config.tcp.port),
        config.e22.enabled ? "true" : "false",
        static_cast<unsigned>(config.e22.address),
        static_cast<unsigned>(config.e22.channel),
        static_cast<unsigned long>(config.e22.baudRate),
        config.espNow.enabled ? "true" : "false",
        peerMacText,
        static_cast<unsigned>(config.espNow.channel),
        config.bridge.bleToE22 ? "true" : "false",
        config.bridge.e22ToEspNow ? "true" : "false");

    if (written <= 0 || static_cast<std::size_t>(written) >= capacity)
    {
        return Result<void>(ErrorCode::BufferOverflow);
    }

    return Result<void>();
}

} // namespace LoRaMesh
