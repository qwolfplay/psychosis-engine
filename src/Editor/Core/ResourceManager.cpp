/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#include "ResourceManager.h"

namespace Psychosis::Editor
{
AssetID ResourceManager::getNextAssetID() {
    return m_AssetIdCounter++;
}

ResourceManager::ResourceManager()
    : m_Logger("ResourceManager"),
      m_AssetIdCounter(1) { }

AssetID ResourceManager::FindAssetID(const std::filesystem::path& path) {
    const auto iterator = m_AssetPathMap.find(path.stem().string());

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

template <>
AssetID ResourceManager::Load<ASSET_TYPE::FONT>(std::filesystem::path path) {
    static AssetID assetIdCounter = 1; // TODO: Replace with CRC32 or UUID
    if (!exists(path)) {
        m_Logger.Error(fmt::format("File {} not found", path.string()));
        return INVALID_ASSET_ID;
    }
    ImFont* imFont = ImGui::GetIO().Fonts->AddFontFromFileTTF(path.string().c_str());

    if (imFont == nullptr) {
        m_Logger.Error(fmt::format("Error while loading font {}", path.string()));
        return INVALID_ASSET_ID;
    }

    auto stem = path.stem().string();

    auto retAssetID = assetIdCounter;

    m_Fonts.emplace(assetIdCounter++, Font{.name = stem, .im_font = imFont});

    m_Logger.Debug(fmt::format("Loaded font {} (AssetID: {})", stem, retAssetID));

    return retAssetID;
}
}
