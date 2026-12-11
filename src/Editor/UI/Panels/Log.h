/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#pragma once

#include <deque>

#include "spdlog/sinks/base_sink.h"

namespace Psychosis::Editor::UIPanels
{
struct LogMessage
{
    LogMessage(const spdlog::details::log_msg& msg);

    std::string                   loggerName;
    spdlog::level::level_enum     level{spdlog::level::off};
    spdlog::log_clock::time_point timePoint;
    size_t                        threadId;

    mutable size_t color_range_start{0};
    mutable size_t color_range_end{0};

    std::string        message;
    spdlog::source_loc sourceLocation;
};

template <typename mutex>
class LogSink final : public spdlog::sinks::base_sink<mutex>
{
    std::deque<LogMessage> m_Messages;

protected:
    virtual void sink_it_(const spdlog::details::log_msg& msg) override {
        m_Messages.emplace_back(msg);
    }

    void flush_() override { }

    friend void Log();

public:
    LogSink() = default;
};

void Log();
}
