/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : Validator.h
 *  Description : Generic configuration validator.
 *
 ******************************************************************************/

#pragma once

#include "../utils/Result.h"

namespace LoRaMesh
{

    //==============================================================================
    // Validator
    //==============================================================================

    /**
     * @brief Generic validator template.
     *
     * Every transport should specialize this template.
     *
     * Example:
     *
     * template<>
     * struct Validator<TCPConfig>
     * {
     *     static Result<void> validate(const TCPConfig&);
     * };
     */
    template <typename Config>
    struct Validator
    {
        /**
         * @brief Validate configuration.
         *
         * Default implementation assumes configuration
         * provides a valid() member function.
         */
        [[nodiscard]]
        static Result<void> validate(
            const Config &config) noexcept
        {
            if constexpr (requires(const Config &c) {
                              { c.valid() } -> std::convertible_to<bool>;
                          })
            {
                if (config.valid())
                {
                    return {};
                }

                return ErrorCode::InvalidConfiguration;
            }
            else
            {
                static_assert(
                    sizeof(Config) == 0,
                    "Validator specialization required for this configuration type.");

                return ErrorCode::InvalidConfiguration;
            }
        }

        /**
         * @brief Convenience operator.
         */
        [[nodiscard]]
        constexpr bool operator()(
            const Config &config) const noexcept
        {
            return validate(config);
        }
    };

} // namespace LoRaMesh