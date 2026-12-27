/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#include "Game.h"

#include <stdexcept>

// #include "glad/gl.h"
#include "SDL3/SDL.h"
// #include "SDL3/SDL_opengl.h"
#include "spdlog/async.h"

Psychosis::ShaderID vertexShader   = 0;
Psychosis::ShaderID fragmentShader = 0;

// const char* vertexShaderSrc = "#version 330 core\n" "layout (location = 0) in vec3 aPos;\n" "void main()\n" "{\n"
//     "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n" "}\0";
//
// const char* fragmentShaderSrc = "#version 330 core\n" "out vec4 FragColor;\n" "void main()\n" "{\n"
//     "   FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n" "}\0";

namespace Psychosis
{
Game* Game::s_Instance = nullptr;

void Game::Boot() {
    m_Logger->Info("Booting game...");

    m_Logger->Debug("Initializing SDL");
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

    // m_Logger->Info("Loading OpenGL");
    // int openglVersion = gladLoadGL(SDL_GL_GetProcAddress);
    //
    // m_Logger->Debug(
    //                 fmt::format(
    //                             "OpenGL version: {}.{}",
    //                             GLAD_VERSION_MAJOR(openglVersion),
    //                             GLAD_VERSION_MINOR(openglVersion)
    //                            )
    //                );

    SDL_GL_MakeCurrent(m_SdlWindow, m_GlContext);
    SDL_GL_SetSwapInterval(0);
    SDL_SetWindowPosition(m_SdlWindow, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    SDL_ShowWindow(m_SdlWindow);
}

void Game::Shutdown() {
    m_Logger->Info("Shutting down...");

    m_Logger->Debug("Destroying OpenGL context");
    if (m_GlContext == nullptr) {
        m_Logger->Error("Game::Shutdown() was called but SDL_GLContext is NULL. Check if Game::m_GlContext is valid.");
        throw std::runtime_error("Game::m_GlContext was NULL when shutting down");
    }
    SDL_GL_DestroyContext(m_GlContext);

    m_Logger->Debug("Destroying SDL_Window");
    if (m_SdlWindow == nullptr) {
        m_Logger->Error("Game::Shutdown() was called but SDL_Window is NULL. Check if Game::m_SdlWindow is valid.");
        throw std::runtime_error("Game::m_SdlWindow was NULL when shutting down");
    }
    SDL_DestroyWindow(m_SdlWindow);

    m_Logger->Debug("Shutting down SDL");
    SDL_Quit();
}

// void Game::TestCompileShaders() {
//     vertexShader = glCreateShader(GL_VERTEX_SHADER);
//     fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
//
//     glShaderSource();
// }

// void Game::TestDraw() {
//     glBegin(GL_TRIANGLES);
//     glVertex2f(-0.5f, -0.5f);
//     glVertex2f(0.0f, 0.5f);
//     glVertex2f(0.5f, -0.5f);
//     glEnd();
// }

Game::~Game() {
    Shutdown();

    m_Logger->Info("Goodbye.");

    delete m_Logger;
}

Game::Game() {
    if (s_Instance != nullptr) {
        throw std::runtime_error("Game instance already exists!");
    }
    spdlog::init_thread_pool(10240, 2);
    m_Logger = new Logger("Game");

    Boot();

    assert(m_SdlWindow != nullptr);
    assert(m_GlContext != nullptr);

    s_Instance = this;
}

void Game::Run() {
    m_ShouldRun = true;

    do {
        SDL_Event sdlEvent;

        while (SDL_PollEvent(&sdlEvent)) {
            // TODO: Process input here

            if (sdlEvent.type == SDL_EVENT_QUIT) {
                Quit();
                break;
            }

            if (sdlEvent.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED && sdlEvent.window.windowID ==
                SDL_GetWindowID(m_SdlWindow)) {
                Quit();
                break;
            }

            // const SDL_Surface* sdlSurface = SDL_GetWindowSurface(m_SdlWindow);
            // glViewport(0, 0, sdlSurface->w, sdlSurface->h);
            // glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
            // glClear(GL_COLOR_BUFFER_BIT);

            // Draw shit here
            // TestDraw();

            SDL_GL_SwapWindow(m_SdlWindow);
        }
    } while (m_ShouldRun);
}

void Game::Quit() {
    m_ShouldRun = false;
}

Game* Game::GetInstance() {
    if (s_Instance == nullptr) {
        s_Instance = new Game();
    }

    return s_Instance;
}
} // Psychosis
