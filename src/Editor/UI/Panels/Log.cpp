/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#include "Log.h"

#include <mutex>

#include "spdlog/spdlog.h"
#include "misc/cpp/imgui_stdlib.h"

namespace Psychosis::Editor::UIPanels
{
void Log() {
    static auto logSink        = std::make_shared<LogSink<std::mutex>>();
    static bool wasAlredyAdded = false;

    if (!wasAlredyAdded) {
        spdlog::default_logger()->sinks().push_back(logSink);
        wasAlredyAdded = true;
    }

    using namespace ImGui;

    Begin("Log");
    if (Button("Test")) {
        auto logLevel = spdlog::get_level();

        spdlog::critical("Critical");
        spdlog::error("Error");
        spdlog::warn("Warn");
        spdlog::info("Info");
        spdlog::debug("Debug");
        spdlog::trace("Trace");

        spdlog::set_level(logLevel);
    }

    for (const auto msg : logSink->m_Messages) {
        Text(std::string(msg.payload.data()).c_str());
    }
    End();
}
} // Psychosis::Editor::UIPanels