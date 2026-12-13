/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

namespace Psychosis::Editor
{
template <typename T>
std::unordered_map<AssetID, T>& ResourceManager::storage() {
    if constexpr (std::is_same_v<T, Font>) {
        return m_Fonts;
    } else {
        static_assert(!sizeof(T), "Unknown asset type");
    }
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

    m_Fonts.emplace(assetIdCounter++, Font{.name = stem, .im_font = imFont});
}
}
