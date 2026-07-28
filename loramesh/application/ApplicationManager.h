/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : ApplicationManager.h
 *  Description : Application manager.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "../base/FixedVector.h"
#include "../error/Error.h"
#include "../error/Result.h"

#include "IApplication.h"

namespace LoRaMesh
{

template<std::size_t MaxApplications>
class ApplicationManager
{
public:

    using ApplicationList =
        FixedVector<IApplication*, MaxApplications>;

    ApplicationManager() = default;

    ApplicationManager(const ApplicationManager&) = delete;
    ApplicationManager& operator=(const ApplicationManager&) = delete;

    //----------------------------------------------------------------------
    // Registration
    //----------------------------------------------------------------------

    Result<void> registerApplication(
        IApplication& application) noexcept;

    Result<void> unregisterApplication(
        IApplication& application) noexcept;

    //----------------------------------------------------------------------
    // Lifecycle
    //----------------------------------------------------------------------

    Result<void> initialize() noexcept;

    Result<void> start() noexcept;

    Result<void> stop() noexcept;

    void reset() noexcept;

    //----------------------------------------------------------------------
    // Runtime
    //----------------------------------------------------------------------

    void update(std::uint32_t currentTime) noexcept;

    //----------------------------------------------------------------------
    // Accessors
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr std::size_t applicationCount() const noexcept
    {
        return m_applications.size();
    }

    [[nodiscard]]
    constexpr std::size_t capacity() const noexcept
    {
        return MaxApplications;
    }

    [[nodiscard]]
    constexpr bool empty() const noexcept
    {
        return m_applications.empty();
    }

    [[nodiscard]]
    constexpr const ApplicationList& applications() const noexcept
    {
        return m_applications;
    }

private:

    ApplicationList m_applications;
};

template<std::size_t MaxApplications>
Result<void> ApplicationManager<MaxApplications>::registerApplication(
    IApplication& application) noexcept
{
    for (const auto* app : m_applications)
    {
        if (app == &application)
        {
            return Error::AlreadyExists;
        }
    }

    if (!m_applications.push_back(&application))
    {
        return Error::QueueFull;
    }

    return {};
}

template<std::size_t MaxApplications>
Result<void> ApplicationManager<MaxApplications>::unregisterApplication(
    IApplication& application) noexcept
{
    for (std::size_t i = 0; i < m_applications.size(); ++i)
    {
        if (m_applications[i] == &application)
        {
            m_applications.erase(i);
            return {};
        }
    }

    return Error::NotFound;
}

template<std::size_t MaxApplications>
Result<void> ApplicationManager<MaxApplications>::initialize() noexcept
{
    for (auto* app : m_applications)
    {
        const auto result = app->initialize();

        if (!result)
        {
            return result.error();
        }
    }

    return {};
}

template<std::size_t MaxApplications>
Result<void> ApplicationManager<MaxApplications>::start() noexcept
{
    for (auto* app : m_applications)
    {
        const auto result = app->start();

        if (!result)
        {
            return result.error();
        }
    }

    return {};
}

template<std::size_t MaxApplications>
Result<void> ApplicationManager<MaxApplications>::stop() noexcept
{
    for (auto* app : m_applications)
    {
        const auto result = app->stop();

        if (!result)
        {
            return result.error();
        }
    }

    return {};
}

template<std::size_t MaxApplications>
void ApplicationManager<MaxApplications>::reset() noexcept
{
    for (auto* app : m_applications)
    {
        app->reset();
    }
}

template<std::size_t MaxApplications>
void ApplicationManager<MaxApplications>::update(
    std::uint32_t currentTime) noexcept
{
    for (auto* app : m_applications)
    {
        app->update(currentTime);
    }
}

} // namespace LoRaMesh