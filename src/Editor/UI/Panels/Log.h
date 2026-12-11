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
template <typename mutex>
class LogSink final : public spdlog::sinks::base_sink<mutex>
{
    std::deque<spdlog::details::log_msg> m_Messages;

protected:
    virtual void sink_it_(const spdlog::details::log_msg& msg) override {
        m_Messages.push_back(msg);
    }

    void flush_() override { }

    friend void Log();

public:
    LogSink() = default;
};

void Log();
}
