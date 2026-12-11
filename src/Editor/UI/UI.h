/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#pragma once

#include <string>

#include "SDL3/SDL_events.h"
#include "SDL3/SDL_video.h"
#include "imgui.h"

#define EDITOR_DOCKSPACE "EditorDockspace"

namespace Psychosis::Editor
{
class UI
{
    static UI* s_Instance;

    ImGuiContext* m_ImGuiContext;
    ImGuiID       m_Dockspace;

    void PrepareDockSpace();

    void LoadFont(std::string filePath);

public:
    UI(SDL_Window* sdlWindow, SDL_GLContext glContext, float mainScale);

    void ProcessSDLEvent(SDL_Event* sdlEvent);

    void Render();

    void Draw();

    ~UI();
};

} // namespace Psychosis::Editor
