/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#pragma once

#include <spdlog/spdlog.h>

#include "imgui.h"

#include "ImGuiHelper.h"

namespace Psychosis::Editor::UIPanels
{
inline void SceneTree() {
    using namespace ImGui;
    Begin("Scene Tree");

    if (Button("New")) {
        spdlog::debug("New object button clicked");
    }

    BEGIN(TreeNode("Player"))
            BEGIN(TreeNode("Camera")) END(TreePop)
            BEGIN(TreeNode("Character"))
                BEGIN(TreeNode("Weapon")) END(TreePop)
            END(TreePop)
        END(TreePop)

    End();
}
} // namespace Psychosis::Editor::UIPanels
