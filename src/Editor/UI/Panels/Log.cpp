/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#include "Log.h"

#include <mutex>

#include "spdlog/spdlog.h"
#include "imgui.h"

namespace Psychosis::Editor::UIPanels
{
LogMessage::LogMessage(const spdlog::details::log_msg& msg) {
    loggerName = {msg.logger_name.data(), msg.logger_name.size()};
    level      = msg.level;
    timePoint  = msg.time;
    threadId   = msg.thread_id;

    color_range_start = msg.color_range_start;
    color_range_end   = msg.color_range_end;

    message        = std::string(msg.payload.data(), msg.payload.size());
    sourceLocation = msg.source;
}

void Log() {
    static auto logSink      = std::make_shared<LogSink<std::mutex>>();
    static bool alreadyAdded = false;

    if (!alreadyAdded) {
        spdlog::default_logger()->sinks().push_back(logSink);
        alreadyAdded = true;
    }

    using namespace ImGui;

    Begin("Log");
    if (Button("Clear")) {
        logSink->m_Messages.clear();
    }
    SameLine();

    if (Button("Test")) {
        const auto logLevel = spdlog::get_level();
        spdlog::set_level(spdlog::level::trace);

        spdlog::critical("Critical");
        spdlog::error("Error");
        spdlog::warn("Warn");
        spdlog::info("Info");
        spdlog::debug("Debug");
        spdlog::trace("Trace");

        spdlog::set_level(logLevel);
    }

    for (const auto _ : logSink->m_Messages) {
        ImVec4      textColor;
        std::string icon = "";

        switch (_.level) {
                using namespace spdlog::level;

            case critical:
                textColor = ImVec4(1.0f, 0.0f, 1.0f, 1.0f);
                icon = "";
                break;
            case err:
                textColor = ImVec4(1.0f, 0.0f, 0.0f, 1.0f);
                icon = "";
                break;
            case warn:
                textColor = ImVec4(1.0f, 1.0f, 0.0f, 1.0f);
                icon = "";
                break;
            case info:
                textColor = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
                icon = "";
                break;
            case debug:
                textColor = ImVec4(0.0f, 1.0f, 1.0f, 1.0f);
                icon = "";
                break;
            case trace:
                textColor = ImVec4(0.75f, 0.75f, 0.75f, 0.75f);
                icon = "";
                break;
            default:
                textColor = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
                icon = "";
                break;
        }

        PushStyleColor(ImGuiCol_Text, textColor);

        PushFont(GetIO().Fonts->Fonts[1]);
        Text(icon.c_str());
        PopFont();

        SameLine();

        PushFont(GetIO().Fonts->Fonts[0]);
        Text("%s", _.message.c_str());
        PopFont();

        PopStyleColor();

        // PushStyleVar(ImGuiStyleVar)
    }
    End();
}
} // Psychosis::Editor::UIPanels
