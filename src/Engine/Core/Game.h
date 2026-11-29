/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Developement Team. All rights reserved.
 */

#pragma once

#include "SDL3/SDL_video.h"

#include "Logger/Logger.h"

namespace Psychosis
{
class Game final
{
    static Game* s_Instance;

    Logger*     m_Logger;
    SDL_Window* m_SdlWindow;

    ~Game();

public:
    Game();

    Game(Game&) = delete;

    void operator=(const Game&) = delete;

    static Game* GetInstance();
};
} // Psychosis
