/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#pragma once

#include "Core/ResourceManager.h"
#include "SDL3/SDL.h"

#include "Logger/Logger.h"
#include "UI/UI.h"

namespace Psychosis::Editor
{
class Editor
{
    static Editor* s_Instance;
    Logger*        m_Logger;

    ResourceManager m_ResourceManager;

    SDL_Window*   m_SdlWindow = nullptr;
    SDL_GLContext m_GlContext = nullptr;

    bool m_shouldRun = false;

    UI* m_UI;

    void Boot();

    void Shutdown();

public:
    Editor();

    ~Editor();

    void Run();

    void Quit();

    static Editor* GetInstance();

    Editor(Editor&) = delete;

    void operator=(const Editor&) = delete;
};

} // namespace Psychosis::Editor
