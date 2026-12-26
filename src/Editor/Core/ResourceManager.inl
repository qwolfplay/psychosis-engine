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
}
