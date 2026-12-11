/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#pragma once

#include "imgui.h"
#include "imgui_stdlib.h"

#include "ImGuiHelper.h"

namespace Psychosis::Editor::UIPanels
{
inline float x = 21;
inline float y = 21;
inline float z = 21;

inline uint8_t i = 0;

inline void transform() {
    // TODO: Make the compent list modular
    using namespace ImGui;

    if (CollapsingHeader(fmt::format("Transform {}", i).c_str())) {
        // Position
        if (BeginTable("PositionTable", 4, ImGuiTableFlags_SizingStretchSame)) {
            TableNextColumn();
            Text("Position");

            TableNextColumn();
            AlignTextToFramePadding();
            Text("X");
            SameLine();
            SetNextItemWidth(-FLT_MIN);
            InputFloat("##X", &x);

            TableNextColumn();
            AlignTextToFramePadding();
            Text("Y");
            SameLine();
            SetNextItemWidth(-FLT_MIN);
            InputFloat("##Y", &y);

            TableNextColumn();
            AlignTextToFramePadding();
            Text("Z");
            SameLine();
            SetNextItemWidth(-FLT_MIN);
            InputFloat("##Z", &z);

            EndTable();
        }

        // Rotation
        if (BeginTable("RotationTable", 4, ImGuiTableFlags_SizingStretchSame)) {
            TableNextColumn();
            Text("Rotation");

            TableNextColumn();
            AlignTextToFramePadding();
            Text("X");
            SameLine();
            SetNextItemWidth(-FLT_MIN);
            InputFloat("##X", &x);

            TableNextColumn();
            AlignTextToFramePadding();
            Text("Y");
            SameLine();
            SetNextItemWidth(-FLT_MIN);
            InputFloat("##Y", &y);

            TableNextColumn();
            AlignTextToFramePadding();
            Text("Z");
            SameLine();
            SetNextItemWidth(-FLT_MIN);
            InputFloat("##Z", &z);

            EndTable();
        }

        // Scale
        if (BeginTable("ScaleTable", 4, ImGuiTableFlags_SizingStretchSame)) {
            TableNextColumn();
            Text("Scale");

            TableNextColumn();
            AlignTextToFramePadding();
            Text("X");
            SameLine();
            SetNextItemWidth(-FLT_MIN);
            InputFloat("##X", &x);

            TableNextColumn();
            AlignTextToFramePadding();
            Text("Y");
            SameLine();
            SetNextItemWidth(-FLT_MIN);
            InputFloat("##Y", &y);

            TableNextColumn();
            AlignTextToFramePadding();
            Text("Z");
            SameLine();
            SetNextItemWidth(-FLT_MIN);
            InputFloat("##Z", &z);

            EndTable();
        }
    }
}

inline void Inspector() {
    using namespace ImGui;

    bool        enabled = true;
    std::string label;

    Begin("Inspector");
    Checkbox("##Label", &enabled);
    SameLine();
    InputText("##Enabled", &label);
    SeparatorText("Components");

    for (i = 0; i < 5; i++) {
        transform();
    }
    End();
}
} // namespace Psychosis::Editor::UIPanels
