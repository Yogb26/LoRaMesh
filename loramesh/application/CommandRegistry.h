/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : CommandRegistry.h
 *  Description : Application command registry.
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
// Command Types
//==============================================================================

using CommandId = std::uint16_t;

constexpr CommandId InvalidCommandId = 0;

//==============================================================================
// Command Context
//==============================================================================

struct CommandContext
{
    const void* input = nullptr;

    std::size_t inputLength = 0;

    void* output = nullptr;

    std::size_t outputLength = 0;
};

//==============================================================================
// ICommandHandler
//==============================================================================

class ICommandHandler
{
public:

    virtual ~ICommandHandler() = default;

    virtual Result<void> execute(
        CommandContext& context) noexcept = 0;
};

//==============================================================================
// Command Entry
//==============================================================================

struct CommandEntry
{
    CommandId id = InvalidCommandId;

    const char* name = nullptr;

    ICommandHandler* handler = nullptr;

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return
            id != InvalidCommandId &&
            name != nullptr &&
            handler != nullptr;
    }
};

//==============================================================================
// Command Registry
//==============================================================================

template<std::size_t MaxCommands>
class CommandRegistry
{
public:

    using CommandList =
        FixedVector<CommandEntry, MaxCommands>;

    //----------------------------------------------------------------------
    // Registration
    //----------------------------------------------------------------------

    Result<void> registerCommand(
        const CommandEntry& command) noexcept;

    Result<void> unregisterCommand(
        CommandId id) noexcept;

    //----------------------------------------------------------------------
    // Lookup
    //----------------------------------------------------------------------

    [[nodiscard]]
    Result<CommandEntry*> find(
        CommandId id) noexcept;

    [[nodiscard]]
    Result<const CommandEntry*> find(
        CommandId id) const noexcept;

    //----------------------------------------------------------------------
    // Execution
    //----------------------------------------------------------------------

    Result<void> execute(
        CommandId id,
        CommandContext& context) noexcept;

    //----------------------------------------------------------------------
    // Status
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr std::size_t size() const noexcept
    {
        return m_commands.size();
    }

    [[nodiscard]]
    constexpr std::size_t capacity() const noexcept
    {
        return MaxCommands;
    }

    [[nodiscard]]
    constexpr bool empty() const noexcept
    {
        return m_commands.empty();
    }

private:

    CommandList m_commands;
};

template<std::size_t MaxCommands>
Result<void> CommandRegistry<MaxCommands>::registerCommand(
    const CommandEntry& command) noexcept
{
    if (!command.valid())
    {
        return Error::InvalidArgument;
    }

    for (const auto& entry : m_commands)
    {
        if (entry.id == command.id)
        {
            return Error::AlreadyExists;
        }
    }

    if (!m_commands.push_back(command))
    {
        return Error::QueueFull;
    }

    return {};
}

template<std::size_t MaxCommands>
Result<void> CommandRegistry<MaxCommands>::unregisterCommand(
    CommandId id) noexcept
{
    for (std::size_t i = 0; i < m_commands.size(); ++i)
    {
        if (m_commands[i].id == id)
        {
            m_commands.erase(i);
            return {};
        }
    }

    return Error::NotFound;
}

template<std::size_t MaxCommands>
Result<CommandEntry*> CommandRegistry<MaxCommands>::find(
    CommandId id) noexcept
{
    for (auto& entry : m_commands)
    {
        if (entry.id == id)
        {
            return &entry;
        }
    }

    return Error::NotFound;
}

template<std::size_t MaxCommands>
Result<const CommandEntry*> CommandRegistry<MaxCommands>::find(
    CommandId id) const noexcept
{
    for (const auto& entry : m_commands)
    {
        if (entry.id == id)
        {
            return &entry;
        }
    }

    return Error::NotFound;
}

template<std::size_t MaxCommands>
Result<void> CommandRegistry<MaxCommands>::execute(
    CommandId id,
    CommandContext& context) noexcept
{
    auto found = find(id);

    if (!found)
    {
        return found.error();
    }

    return found.value()->handler->execute(context);
}

} // namespace LoRaMesh