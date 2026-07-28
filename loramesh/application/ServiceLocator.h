/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : ServiceLocator.h
 *  Description : Framework service locator.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "../base/FixedVector.h"
#include "../error/Error.h"
#include "../error/Result.h"

namespace LoRaMesh
{

//==============================================================================
// Service Types
//==============================================================================

using ServiceId = std::uint16_t;

constexpr ServiceId InvalidServiceId = 0;

//==============================================================================
// Service Entry
//==============================================================================

struct ServiceEntry
{
    ServiceId id = InvalidServiceId;

    const char* name = nullptr;

    void* instance = nullptr;

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return
            id != InvalidServiceId &&
            name != nullptr &&
            instance != nullptr;
    }
};

//==============================================================================
// Service Locator
//==============================================================================

template<std::size_t MaxServices>
class ServiceLocator
{
public:

    using ServiceList =
        FixedVector<ServiceEntry, MaxServices>;

    //----------------------------------------------------------------------
    // Registration
    //----------------------------------------------------------------------

    template<typename T>
    Result<void> registerService(
        ServiceId id,
        const char* name,
        T& service) noexcept;

    Result<void> unregisterService(
        ServiceId id) noexcept;

    //----------------------------------------------------------------------
    // Lookup
    //----------------------------------------------------------------------

    template<typename T>
    [[nodiscard]]
    Result<T*> find(
        ServiceId id) noexcept;

    template<typename T>
    [[nodiscard]]
    Result<const T*> find(
        ServiceId id) const noexcept;

    //----------------------------------------------------------------------
    // Status
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr std::size_t size() const noexcept
    {
        return m_services.size();
    }

    [[nodiscard]]
    constexpr std::size_t capacity() const noexcept
    {
        return MaxServices;
    }

    [[nodiscard]]
    constexpr bool empty() const noexcept
    {
        return m_services.empty();
    }

private:

    ServiceList m_services;
};

template<std::size_t MaxServices>
template<typename T>
Result<void> ServiceLocator<MaxServices>::registerService(
    ServiceId id,
    const char* name,
    T& service) noexcept
{
    if (id == InvalidServiceId || name == nullptr)
    {
        return Error::InvalidArgument;
    }

    for (const auto& entry : m_services)
    {
        if (entry.id == id)
        {
            return Error::AlreadyExists;
        }
    }

    ServiceEntry entry{};
    entry.id = id;
    entry.name = name;
    entry.instance = static_cast<void*>(&service);

    if (!m_services.push_back(entry))
    {
        return Error::QueueFull;
    }

    return {};
}

template<std::size_t MaxServices>
Result<void> ServiceLocator<MaxServices>::unregisterService(
    ServiceId id) noexcept
{
    for (std::size_t i = 0; i < m_services.size(); ++i)
    {
        if (m_services[i].id == id)
        {
            m_services.erase(i);
            return {};
        }
    }

    return Error::NotFound;
}

template<std::size_t MaxServices>
template<typename T>
Result<T*> ServiceLocator<MaxServices>::find(
    ServiceId id) noexcept
{
    for (auto& entry : m_services)
    {
        if (entry.id == id)
        {
            return static_cast<T*>(entry.instance);
        }
    }

    return Error::NotFound;
}

template<std::size_t MaxServices>
template<typename T>
Result<const T*> ServiceLocator<MaxServices>::find(
    ServiceId id) const noexcept
{
    for (const auto& entry : m_services)
    {
        if (entry.id == id)
        {
            return static_cast<const T*>(entry.instance);
        }
    }

    return Error::NotFound;
}

} // namespace LoRaMesh