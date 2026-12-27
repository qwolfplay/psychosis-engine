/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#include "Editor.h"

#include <iostream>

#include "SDL3/SDL_opengl.h"
#include "imgui.h"
#include "Psychosis/Utils/Random.h"
#include "spdlog/async.h"

namespace Psychosis::Editor
{
Editor* Editor::s_Instance = nullptr;

void Editor::Boot() {
    m_Logger->Info("Booting editor...");

    m_Logger->Debug("Iniializing SDL");
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        m_Logger->Critical(fmt::format("Error initalizng SDL\n{}", SDL_GetError()).c_str());
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error while initializing SDL", SDL_GetError(), NULL);
        throw std::runtime_error(SDL_GetError());
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, 0);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);

    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);


    m_Logger->Debug("Creating SDL_Window");
    SDL_WindowFlags windowFlags =
        SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIDDEN | SDL_WINDOW_HIGH_PIXEL_DENSITY;
    float displayScale = SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay());
    int   windowWidth  = static_cast<int>(1280 * displayScale);
    int   windowHeight = static_cast<int>(720 * displayScale);

    m_SdlWindow = SDL_CreateWindow("Psychosis Editor", windowWidth, windowHeight, windowFlags);
    if (m_SdlWindow == nullptr) {
        m_Logger->Error(fmt::format("Error creating SDL_Window\n{}", SDL_GetError()).c_str());
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error creating SDL_Window", SDL_GetError(), NULL);
        throw std::runtime_error(SDL_GetError());
    }

    m_Logger->Debug("Creating OpenGL context");
    m_GlContext = SDL_GL_CreateContext(m_SdlWindow);
    if (m_GlContext == nullptr) {
        m_Logger->Error(fmt::format("Error creating OpenGL context\n{}", SDL_GetError()).c_str());
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error creating OpenGL context", SDL_GetError(), NULL);
        throw std::runtime_error(SDL_GetError());
    }

    SDL_GL_MakeCurrent(m_SdlWindow, m_GlContext);
    SDL_GL_SetSwapInterval(0);
    SDL_SetWindowPosition(m_SdlWindow, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    SDL_ShowWindow(m_SdlWindow);
}

void Editor::Shutdown() {
    m_Logger->Info("Shutting down...");

    m_Logger->Debug("Destroying OpenGL context");
    SDL_GL_DestroyContext(m_GlContext);

    m_Logger->Debug("Destroying SDL_Window");
    SDL_DestroyWindow(m_SdlWindow);

    m_Logger->Debug("Shuting down SDL");
    SDL_Quit();
}

Editor::Editor() {
    if (s_Instance != nullptr) {
        throw std::runtime_error("Editor instace already exists!");
    }

    spdlog::init_thread_pool(10240, 2);
    m_Logger = new Logger("Editor");
    m_Logger->MakeDefault();

    m_ResourceManager = new ResourceManager();

    // Random();

    Boot();

    assert(m_SdlWindow != nullptr);
    assert(m_GlContext != nullptr);

    m_UI = new UI(m_SdlWindow, m_GlContext, SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay()));

    m_ResourceManager->Load<ASSET_TYPE::FONT>("assets/fonts/JetBrainsMono-Regular.ttf");
    m_ResourceManager->Load<ASSET_TYPE::FONT>("assets/fonts/Phosphor.ttf");

    s_Instance = this;
}

Editor* Editor::GetInstance() {
    assert(Editor::s_Instance != nullptr);

    return s_Instance;
}

Editor::~Editor() {
    Shutdown();

    m_Logger->Info("Goodbye.");

    delete m_Logger;
}

void Editor::Run() {
    m_shouldRun = true;

    do {
        SDL_Event sdlEvent;

        while (SDL_PollEvent(&sdlEvent)) {
            m_UI->ProcessSDLEvent(&sdlEvent);

            if (sdlEvent.type == SDL_EVENT_QUIT) {
                m_shouldRun = false;
            }
            if (sdlEvent.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED &&
                sdlEvent.window.windowID == SDL_GetWindowID(m_SdlWindow)) {
                m_shouldRun = false;
            }
        }

        m_UI->Render();

        glViewport(
            0, 0, static_cast<int>(ImGui::GetIO().DisplaySize.x), static_cast<int>(ImGui::GetIO().DisplaySize.y));
        glClearColor(0.09f, 0.09f, 0.09f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        m_UI->Draw();

        SDL_GL_SwapWindow(m_SdlWindow);
    } while (m_shouldRun);
}


void Editor::Quit() {
    m_shouldRun = false;
}
} // namespace Psychosis::Editor
