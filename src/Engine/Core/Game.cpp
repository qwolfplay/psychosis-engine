/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#include "Game.h"

#include <stdexcept>

#include "SDL3/SDL.h"

namespace Psychosis
{
Game* Game::s_Instance = nullptr;

Game::~Game() {
    if (!m_SdlWindow) {
        m_Logger->Error("~Game() was called but SDL_Window is NULL. Check if Game::m_SdlWindow is valid.");
    } else {
        SDL_DestroyWindow(m_SdlWindow);
    }

    delete m_Logger;

    SDL_Quit();
}

Game::Game() {
    if (s_Instance != nullptr) {
        throw std::runtime_error("Game instance already exists!");
    }

    m_Logger = new Logger("Game");

    m_Logger->Info("Initializing SDL");
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        m_Logger->Critical(fmt::format("Error initalizng SDL\n{}", SDL_GetError()).c_str());
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error while initializing SDL", SDL_GetError(), NULL);
        throw std::runtime_error(SDL_GetError());
    }

    m_Logger->Debug("Creating SDL_Window");
    m_SdlWindow = SDL_CreateWindow("", 800, 600, SDL_WINDOW_RESIZABLE);
    if (!m_SdlWindow) {
        m_Logger->Error(fmt::format("Error creating SDL_Window\n{}", SDL_GetError()).c_str());
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error creating SDL_Window", SDL_GetError(), NULL);
        throw std::runtime_error(SDL_GetError());
    }

    s_Instance = this;
}

Game* Game::GetInstance() {
    if (s_Instance == nullptr) {
        s_Instance = new Game();
    }

    return s_Instance;
}
} // Psychosis
