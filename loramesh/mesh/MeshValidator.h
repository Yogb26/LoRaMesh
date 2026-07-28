/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : MeshValidator.h
 *  Description : Mesh configuration validator.
 *
 ******************************************************************************/

#pragma once

#include "../utils/Result.h"
#include "MeshConfig.h"
#include "MeshConstants.h"
#include "MeshErrors.h"

namespace LoRaMesh
{

    /**
     * @brief Mesh configuration validator.
     */
    class MeshValidator
    {
    public:
        MeshValidator() = delete;

        /**
         * @brief Validate mesh configuration.
         *
         * @param config Mesh configuration.
         *
         * @return Result<void>
         */
        [[nodiscard]]
        static Result<void> validate(
            const MeshConfig &config) noexcept
        {
            if (config.networkId == MeshConstants::InvalidNetworkId)
            {
                return MeshError::InvalidNetworkId;
            }

            if (config.nodeAddress == MeshConstants::InvalidAddress)
            {
                return MeshError::InvalidAddress;
            }

            if (config.defaultTTL == 0U ||
                config.defaultTTL > MeshConstants::MaximumHopCount)
            {
                return MeshError::InvalidConfiguration;
            }

            if (config.maximumNeighbors == 0U)
            {
                return MeshError::InvalidConfiguration;
            }

            if (config.maximumRoutes == 0U)
            {
                return MeshError::InvalidConfiguration;
            }

            return {};
        }
    };

} // namespace LoRaMesh