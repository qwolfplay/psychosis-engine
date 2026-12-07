/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Development Team. All right reserved
 */

#pragma once

#include "imgui.h"

#define BEGIN(Node) if (ImGui::Node) {
#define END(Node)                                                                                                      \
    ImGui::Node();                                                                                                     \
    }

namespace Psychosis::Editor::UIPanels
{
inline void SceneTree() {
    ImGui::Begin("Scene Tree");
    using namespace ImGui;

    BEGIN(TreeNode("Scene"))
            BEGIN(TreeNode("Player"))
            END(TreePop)
        END(TreePop)

            ImGui::End();
}
} // namespace Psychosis::Editor::UI::Panels
