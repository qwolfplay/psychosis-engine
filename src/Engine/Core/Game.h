/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#pragma once

#include "SDL3/SDL_video.h"

#include "Logger.h"

namespace Psychosis
{

typedef uint ShaderID;

class Game final
{
    static Game* s_Instance;

    Logger* m_Logger;

    SDL_Window*   m_SdlWindow = nullptr;
    SDL_GLContext m_GlContext = nullptr;

    bool m_ShouldRun = false;

    void Boot();

    void Shutdown();

    void TestCompileShaders();

    void TestDraw();

public:
    Game();

    ~Game();

    Game(Game&) = delete;

    void Run();

    void Quit();

    void operator=(const Game&) = delete;

    static Game* GetInstance();
};
} // Psychosis
