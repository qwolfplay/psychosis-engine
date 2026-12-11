/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#include "ResourceManager.h"

namespace Psychosis::Editor
{
ResourceManager::ResourceManager(): m_Logger("ResourceManager") { }

AssetID ResourceManager::FindAssetID(const std::filesystem::path& path) {
    const auto iterator = m_AssetPathMap.find(path);

    if (iterator == m_AssetPathMap.end()) {
        return INVALID_ASSET_ID;
    }

    return iterator->second;
}

AssetMetadata* ResourceManager::GetMetadata(const AssetID assetId) {
    const auto iterator = m_AssetRegistry.find(assetId);

    if (iterator == m_AssetRegistry.end()) {
        return nullptr;
    }

    return &iterator->second;
}

template <>
Font* ResourceManager::Get<Font>(AssetID id) {
    auto iterator = m_Fonts.find(id);

    if (iterator == m_Fonts.end()) {
        auto metadata = GetMetadata(id);

        if (metadata == nullptr) {
            m_Logger.Error(fmt::format("Asset {:#x}<Font> was not found", id));
        } else {
            m_Logger.Error(fmt::format("Asset \"{}\" ({:#x})<Font> was not found", metadata->path, id));
        }

        return nullptr;
    }

    return &iterator->second;
}
}
