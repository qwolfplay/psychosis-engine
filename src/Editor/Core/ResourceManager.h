/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#pragma once

#include <filesystem>
#include <string>
#include <unordered_map>

#include "imgui.h"

#include "Logger/Logger.h"

#define INVALID_ASSET_ID 0x0;

namespace Psychosis::Editor
{
using AssetID = unsigned long;

enum class ASSET_TYPE : uint8_t
{
    TEXTURE, FONT, SOUND,
};

typedef struct AssetMetadata
{
    AssetID     asset_id    = INVALID_ASSET_ID;
    void*       data        = nullptr;
    size_t      file_size   = 0;
    size_t      in_mem_size = 0;
    ASSET_TYPE  type;
    std::string path = "";
};

typedef struct Font
{
    std::string name;
    ImFont*     im_font;
};

class ResourceManager
{
    Logger m_Logger;

    std::unordered_map<AssetID, AssetMetadata>         m_AssetRegistry;
    std::unordered_map<std::filesystem::path, AssetID> m_AssetPathMap;

    std::unordered_map<AssetID, Font> m_Fonts;

    AssetID m_AssetIdCounter;

    AssetID getNextAssetID();

    template <typename T>
    std::unordered_map<AssetID, T>& storage();

public:
    ResourceManager();

    ~ResourceManager() = default;

    AssetID FindAssetID(const std::filesystem::path& path);

    AssetMetadata* GetMetadata(AssetID assetId);

    template <typename T>
    T* Get(AssetID id);

    template <ASSET_TYPE type>
    AssetID Load(std::filesystem::path path);

    void Unload(AssetID assetId);

    template <ASSET_TYPE>
    void Unload(AssetID assetId);
};
}

#include "ResourceManager.inl"
