/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All right reserved
 */

#pragma once

#include "imgui.h"
#include "imgui_stdlib.h"

#include "ImGuiHelper.h"

namespace Psychosis::Editor::UIPanels
{
    inline void Component(const char *name) {
        using namespace ImGui;

        std::string x, y, z;

        const auto width = (GetContentRegionAvail().x - GetStyle().ItemSpacing.x * 2.0f) / 3.0f;

        if (CollapsingHeader(name)) {
            SetNextItemWidth(width);
            InputText("X", &x); SameLine();
            SetNextItemWidth(width);
            InputText("Y", &y); SameLine();
            SetNextItemWidth(width);
            InputText("Z", &z);
        }
    }

    inline void Inspector() {
        using namespace ImGui;

        bool enabled = true;
        std::string label;

        Begin("Inspector");
            Checkbox("##Label", &enabled); SameLine();
            InputText("##Enabled", &label);
            SeparatorText("Components");

            for (int i = 0; i < 5; i++) {
                Component(fmt::format("Transform [{}]", i).c_str());
            }
        End();
    }
} // namespace Psychosis::Editor::UIPanels
