/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All right reserved
 */

#pragma once

#include "imgui.h"

#include "ImGuiHelper.h"

namespace Psychosis::Editor::UIPanels
{
inline void SceneTree() {
    using namespace ImGui;
    Begin("Scene Tree");

    BEGIN(TreeNode("Player"))
            BEGIN(TreeNode("Camera")) END(TreePop)
            BEGIN(TreeNode("Character"))
                BEGIN(TreeNode("Weapon")) END(TreePop)
            END(TreePop)
        END(TreePop)

    End();
}
} // namespace Psychosis::Editor::UIPanels
