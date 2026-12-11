/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#include "UI.h"

#include <imgui_impl_opengl3.h>
#include <imgui_impl_sdl3.h>
#include <imgui_internal.h>
#include <spdlog/spdlog.h>

#include "Editor.h"
#include "Panels/Inspector.h"
#include "Panels/Log.h"
#include "Panels/SceneTree.h"

namespace Psychosis::Editor
{
void UI::PrepareDockSpace() {
    using namespace ImGui;

    SetCurrentContext(m_ImGuiContext);
    ImGuiID dockspace = GetID("EditorDockspace");

    if (DockBuilderGetNode(dockspace) != nullptr) {
        return;
    }

    DockBuilderRemoveNode(dockspace);
    DockBuilderAddNode(dockspace, ImGuiDockNodeFlags_DockSpace);
    DockBuilderSetNodeSize(dockspace, GetMainViewport()->WorkSize);

    ImGuiID mainDock = dockspace, rightDock, bottomDock, leftDock;

    DockBuilderSplitNode(mainDock, ImGuiDir_Right, 0.25f, &rightDock, &mainDock);
    DockBuilderSplitNode(mainDock, ImGuiDir_Down, 0.25f, &bottomDock, &mainDock);
    DockBuilderSplitNode(mainDock, ImGuiDir_Left, 0.25f, &leftDock, &mainDock);

    DockBuilderDockWindow("Inspector", rightDock);
    DockBuilderDockWindow("Log", bottomDock);
    DockBuilderDockWindow("Scene Tree", leftDock);

    DockBuilderFinish(dockspace);

    m_Dockspace = dockspace;
}

void UI::LoadFont(std::string filePath) {
    const auto start = std::chrono::steady_clock::now();
    ImGui::GetIO().Fonts->AddFontFromFileTTF(filePath.c_str());
    auto end = std::chrono::steady_clock::now();

    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    spdlog::debug(fmt::format("Font loaded: {} (took {}us)", filePath, ms));
}

UI::UI(SDL_Window* sdlWindow, SDL_GLContext glContext, float mainScale) {
    IMGUI_CHECKVERSION();

    m_ImGuiContext             = ImGui::CreateContext();
    ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_DockingEnable;
    ImGui::GetIO().IniFilename = nullptr;

    spdlog::info("Loading fonts");
    LoadFont("assets/fonts/JetBrainsMono-Regular.ttf");
    LoadFont("assets/fonts/Phosphor.ttf");

    ImGuiStyle style = ImGui::GetStyle();
    ImGui::StyleColorsDark();

    style.FrameRounding = 3.0f;
    style.GrabRounding  = 3.0f;
    style.ScaleAllSizes(mainScale);
    style.FontScaleDpi = mainScale;

    ImGui_ImplSDL3_InitForOpenGL(sdlWindow, glContext);
    ImGui_ImplOpenGL3_Init();
}

void UI::ProcessSDLEvent(SDL_Event* sdlEvent) {
    ImGui::SetCurrentContext(m_ImGuiContext);

    ImGui_ImplSDL3_ProcessEvent(sdlEvent);
}

void UI::Render() {
    ImGui::SetCurrentContext(m_ImGuiContext);

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    bool   showWindow = true;
    ImVec4 color      = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);

    {
        using namespace ImGui;

        static float f       = 0.0f;
        static int   counter = 0;

        static bool quitModalOpen = false;

        if (BeginMainMenuBar()) {
            if (BeginMenu("File")) {
                MenuItem("New project");
                MenuItem("Open project");
                MenuItem("Save", "Ctrl+S");

                Separator();

                MenuItem("Settings", "Ctrl+Alt+S");

                Separator();

                if (MenuItem("Quit")) {
                    spdlog::debug("Hit");
                    // OpenPopup("Confirm quit");
                    quitModalOpen = true;
                }

                EndMenu();
            }
            EndMainMenuBar();
        }

        PrepareDockSpace();
        DockSpaceOverViewport(m_Dockspace, GetMainViewport(), ImGuiDockNodeFlags_PassthruCentralNode);

        if (quitModalOpen) {
            OpenPopup("Confirm quit");
            quitModalOpen = false;
        }

        SetNextWindowPos(GetMainViewport()->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
        if (BeginPopupModal(
                            "Confirm quit",
                            nullptr,
                            ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove
                           )) {
            Text("Are you sure you want to quit?");
            Separator();
            if (Button("Quit", ImVec2(120, 0))) {
                Editor::GetInstance()->Quit();
            }
            SameLine();
            if (Button("Cancel", ImVec2(120, 0))) {
                CloseCurrentPopup();
            }
            SetItemDefaultFocus();

            EndPopup();
        }

        ShowDemoWindow();

        // {
        //     Begin("Hello, world!");
        //
        //     Text("This is some useful text."); // Display some text (you can use a format strings too)
        //     Checkbox("Another Window", &showWindow);
        //
        //     SliderFloat("float", &f, 0.0f, 1.0f);      // Edit 1 float using a slider from 0.0f to 1.0f
        //     ColorEdit3("clear color", (float*)&color); // Edit 3 floats representing a color
        //
        //     if (Button("Button"))
        //         // Buttons return true when clicked (most widgets return true when edited/activated)
        //         counter++;
        //     SameLine();
        //     Text("counter = %d", counter);
        //
        //     Text(
        //          "Application average %.3f ms/frame (%.1f FPS)",
        //          1000.0f / GetIO().Framerate,
        //          GetIO().Framerate
        //         );
        //     End();
        // }

        UIPanels::SceneTree();
        UIPanels::Inspector();
        UIPanels::Log();
    }

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::Render();
}

void UI::Draw() {
    ImGui::SetCurrentContext(m_ImGuiContext);

    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

UI::~UI() {
    ImGui::SetCurrentContext(m_ImGuiContext);

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
}
} // namespace Psychosis::Editor
