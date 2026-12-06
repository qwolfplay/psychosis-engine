/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Development Team. All right reserved
 */

#include "UI.h"

#include "../Editor.h"
#include "imgui_impl_opengl3.h"
#include "imgui_impl_sdl3.h"

namespace Psychosis
{
namespace Editor
{

    UI::UI(SDL_Window* sdlWindow, SDL_GLContext glContext, float mainScale) {
        IMGUI_CHECKVERSION();

        m_ImGuiContext = ImGui::CreateContext();
        ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_DockingEnable;

        ImGuiStyle style = ImGui::GetStyle();
        ImGui::StyleColorsDark();

        style.FrameRounding = 3.0f;
        style.GrabRounding  = 3.0f;
        style.ScaleAllSizes(mainScale);
        style.FontScaleDpi = mainScale;

        ImGui_ImplSDL3_InitForOpenGL(sdlWindow, glContext);
        ImGui_ImplOpenGL3_Init();
    }

    void UI::ProcessSDLEvent(SDL_Event* sdlEvent) const {
        ImGui::SetCurrentContext(m_ImGuiContext);

        ImGui_ImplSDL3_ProcessEvent(sdlEvent);
    }
    void UI::Render() const {
        ImGui::SetCurrentContext(m_ImGuiContext);

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        ImGui::DockSpaceOverViewport();

        bool   showWindow = true;
        ImVec4 color      = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);

        {
            static float f       = 0.0f;
            static int   counter = 0;

            if (ImGui::BeginMainMenuBar()) {
                using namespace ImGui;

                if (BeginMenu("File")) {
                    MenuItem("New project");
                    MenuItem("Open project");
                    MenuItem("Save", "Ctrl+S");

                    Separator();

                    MenuItem("Settings", "Ctrl+Alt+S");

                    Separator();

                    if (MenuItem("Quit")) {
                        Editor::GetInstance()->Quit();
                    }
                    EndMenu();
                }
                EndMainMenuBar();
            }

            ImGui::Begin("Hello, world!"); // Create a window called "Hello, world!" and append into it.

            ImGui::Text("This is some useful text."); // Display some text (you can use a format strings too)
            ImGui::Checkbox("Another Window", &showWindow);

            ImGui::SliderFloat("float", &f, 0.0f, 1.0f);      // Edit 1 float using a slider from 0.0f to 1.0f
            ImGui::ColorEdit3("clear color", (float*)&color); // Edit 3 floats representing a color

            if (ImGui::Button(
                    "Button")) // Buttons return true when clicked (most widgets return true when edited/activated)
                counter++;
            ImGui::SameLine();
            ImGui::Text("counter = %d", counter);

            ImGui::Text(
                "Application average %.3f ms/frame (%.1f FPS)",
                1000.0f / ImGui::GetIO().Framerate,
                ImGui::GetIO().Framerate);
            ImGui::End();
        }

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::Render();
    }

    void UI::Draw() const {
        ImGui::SetCurrentContext(m_ImGuiContext);

        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    }

    UI::~UI() {
        ImGui::SetCurrentContext(m_ImGuiContext);

        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext();
    }
} // namespace Editor
} // namespace Psychosis
