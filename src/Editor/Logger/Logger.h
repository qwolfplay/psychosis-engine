/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

// TODO: Make Psychosis::Logger be importable from the Psychosis::Enginge targer from public headers
// (or some other that it can be included from the Engine target)

#pragma once

#include <memory>

#include "spdlog/async_logger.h"

namespace Psychosis
{
class Logger
{
    std::shared_ptr<spdlog::async_logger> m_AsyncLogger;
    std::string                           m_Name;

public:
    Logger();

    explicit Logger(const std::string& name);

    ~Logger();

    void SetLoggingLevel(spdlog::level::level_enum level);

    [[nodiscard]] spdlog::level::level_enum GetLoggingLevel() const;

    void AddSink(const spdlog::sink_ptr& sinkPtr) const;

    void MakeDefault() const;

    void Trace(const std::string& message) const;
    void Debug(const std::string& message) const;
    void Info(const std::string& message) const;
    void Warn(const std::string& message) const;
    void Error(const std::string& message) const;
    void Critical(const std::string& message) const;
};
} // namespace Psychosis
