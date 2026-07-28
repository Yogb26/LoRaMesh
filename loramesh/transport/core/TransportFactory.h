/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : TransportFactory.h
 * Description : Transport factory.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "../utils/Result.h"
#include "TransportTypes.h"
#include "TransportConfig.h"
#include "ITransport.h"

namespace LoRaMesh
{

    //==============================================================================
    // Dependencies
    //==============================================================================

    struct TransportDependencies
    {
        void *uart = nullptr;

        void *gpio = nullptr;

        void *timer = nullptr;

        void *logger = nullptr;

        void *storage = nullptr;
    };

    //==============================================================================
    // Factory Result
    //==============================================================================

    struct TransportFactoryResult
    {
        ITransport *transport = nullptr;

        ErrorCode error = ErrorCode::None;

        [[nodiscard]]
        constexpr explicit operator bool() const noexcept
        {
            return error == ErrorCode::None;
        }
    };

    //==============================================================================
    // Factory Interface
    //==============================================================================

    class ITransportFactory
    {
    public:
        virtual ~ITransportFactory() = default;

        [[nodiscard]]
        virtual TransportFactoryResult create(
            const TransportConfig &config,
            const TransportDependencies &deps) noexcept = 0;

        [[nodiscard]]
        virtual bool supports(
            TransportType type) const noexcept = 0;

        [[nodiscard]]
        virtual const char *name() const noexcept = 0;
    };

} // namespace LoRaMesh

//==============================================================================
// Factory Registry
//==============================================================================

template <std::size_t MaxFactories = 8>
class TransportFactoryRegistry
{
public:
    constexpr TransportFactoryRegistry() noexcept = default;

    [[nodiscard]]
    constexpr std::size_t capacity() const noexcept
    {
        return MaxFactories;
    }

    [[nodiscard]]
    constexpr std::size_t size() const noexcept
    {
        return m_count;
    }

    [[nodiscard]]
    constexpr bool empty() const noexcept
    {
        return m_count == 0;
    }

    [[nodiscard]]
    constexpr bool full() const noexcept
    {
        return m_count >= MaxFactories;
    }

    [[nodiscard]]
    Result<void> registerFactory(
        ITransportFactory &factory) noexcept
    {
        if (full())
        {
            return ErrorCode::BufferFull;
        }

        if (contains(factory))
        {
            return ErrorCode::AlreadyExists;
        }

        m_factories[m_count++] = &factory;

        return {};
    }

    [[nodiscard]]
    Result<void> unregisterFactory(
        ITransportFactory &factory) noexcept
    {
        for (std::size_t i = 0; i < m_count; ++i)
        {
            if (m_factories[i] == &factory)
            {
                for (std::size_t j = i;
                     j + 1 < m_count;
                     ++j)
                {
                    m_factories[j] = m_factories[j + 1];
                }

                m_factories[--m_count] = nullptr;

                return {};
            }
        }

        return ErrorCode::NotFound;
    }

    [[nodiscard]]
    bool contains(
        const ITransportFactory &factory) const noexcept
    {
        for (std::size_t i = 0; i < m_count; ++i)
        {
            if (m_factories[i] == &factory)
            {
                return true;
            }
        }

        return false;
    }

    [[nodiscard]]
    ITransportFactory *
    findFactory(TransportType type) noexcept
    {
        for (std::size_t i = 0; i < m_count; ++i)
        {
            if (m_factories[i]->supports(type))
            {
                return m_factories[i];
            }
        }

        return nullptr;
    }

    [[nodiscard]]
    const ITransportFactory *
    findFactory(TransportType type) const noexcept
    {
        for (std::size_t i = 0; i < m_count; ++i)
        {
            if (m_factories[i]->supports(type))
            {
                return m_factories[i];
            }
        }

        return nullptr;
    }

    [[nodiscard]]
    ITransportFactory &
    operator[](std::size_t index) noexcept
    {
        return *m_factories[index];
    }

    [[nodiscard]]
    const ITransportFactory &
    operator[](std::size_t index) const noexcept
    {
        return *m_factories[index];
    }

private:
    std::array<ITransportFactory *, MaxFactories> m_factories{};

    std::size_t m_count = 0;
};

//==============================================================================
// Transport Builder
//==============================================================================

template <std::size_t MaxFactories = 8>
class TransportBuilder
{
public:
    explicit constexpr TransportBuilder(
        TransportFactoryRegistry<MaxFactories> &registry) noexcept : m_registry(registry)
    {
    }

    [[nodiscard]]
    TransportFactoryResult build(
        TransportType type,
        const TransportConfig &config,
        const TransportDependencies &deps) noexcept
    {
        auto *factory = m_registry.findFactory(type);

        if (factory == nullptr)
        {
            return {
                nullptr,
                ErrorCode::NotSupported};
        }

        return factory->create(config, deps);
    }

    [[nodiscard]]
    bool supported(
        TransportType type) const noexcept
    {
        return m_registry.findFactory(type) != nullptr;
    }

private:
    TransportFactoryRegistry<MaxFactories> &
        m_registry;
};

//==============================================================================
// Transport Builder
//==============================================================================

template <std::size_t MaxFactories = 8>
class TransportBuilder
{
public:
    explicit constexpr TransportBuilder(
        TransportFactoryRegistry<MaxFactories> &registry) noexcept : m_registry(registry)
    {
    }

    [[nodiscard]]
    TransportFactoryResult build(
        TransportType type,
        const TransportConfig &config,
        const TransportDependencies &deps) noexcept
    {
        auto *factory = m_registry.findFactory(type);

        if (factory == nullptr)
        {
            return {
                nullptr,
                ErrorCode::NotSupported};
        }

        return factory->create(config, deps);
    }

    [[nodiscard]]
    bool supported(
        TransportType type) const noexcept
    {
        return m_registry.findFactory(type) != nullptr;
    }

private:
    TransportFactoryRegistry<MaxFactories> &
        m_registry;
};

//==============================================================================
// Helper Functions
//==============================================================================

template <std::size_t MaxFactories>
[[nodiscard]]
inline TransportFactoryResult
BuildTransport(
    TransportFactoryRegistry<MaxFactories> &registry,
    TransportType type,
    const TransportConfig &config,
    const TransportDependencies &deps) noexcept
{
    TransportBuilder<MaxFactories> builder(registry);

    return builder.build(type, config, deps);
}

//==============================================================================
// Compile-Time Validation
//==============================================================================

static_assert(
    std::is_polymorphic_v<ITransportFactory>,
    "ITransportFactory must be polymorphic.");

static_assert(
    std::has_virtual_destructor_v<ITransportFactory>,
    "ITransportFactory requires a virtual destructor.");

static_assert(
    std::is_trivially_copyable_v<TransportDependencies>,
    "TransportDependencies should remain trivially copyable.");

static_assert(
    std::is_trivially_copyable_v<TransportValidationResult>,
    "TransportValidationResult must be trivially copyable.");

inline constexpr std::uint32_t
    TransportFactoryVersion = 1;

} // namespace LoRaMesh
