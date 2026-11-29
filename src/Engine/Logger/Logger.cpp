/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Developement Team. All rights reserved.
 */

#include "Logger.h"

#include <filesystem>

#include "spdlog/async.h"
#include "spdlog/pattern_formatter.h"
#include "spdlog/spdlog.h"
#include "spdlog/fmt/chrono.h"
#include "spdlog/sinks/basic_file_sink.h"
#include "spdlog/sinks/stdout_color_sinks.h"

#define LOGGER_PATTERN "[%T:%f] [p:%P/t:%t] [%n] [%^%l%$]: %v"

namespace Psychosis
{
Logger::Logger()
    : m_Name("Main") {
    auto                          t = std::chrono::system_clock::now();
    std::vector<spdlog::sink_ptr> sinks;

    const auto stdoutSinkSharedPtr = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
    stdoutSinkSharedPtr->set_pattern(LOGGER_PATTERN);
    sinks.push_back(stdoutSinkSharedPtr);

    if (!std::filesystem::exists("logs")) {
        std::filesystem::create_directory("logs");
    }

    const auto fileSinkSharedPtr = std::make_shared<spdlog::sinks::basic_file_sink_mt>(
         fmt::format("logs/{:%F_%H-%M-%S}.log", t)
        );
    fileSinkSharedPtr->set_pattern(LOGGER_PATTERN);
    sinks.push_back(fileSinkSharedPtr);

    spdlog::init_thread_pool(10240, 2);
    m_AsyncLogger = std::make_shared<spdlog::async_logger>(
                                                           m_Name,
                                                           begin(sinks),
                                                           end(sinks),
                                                           spdlog::thread_pool(),
                                                           spdlog::async_overflow_policy::block
                                                          );

    m_AsyncLogger->flush_on(spdlog::level::info);
    m_AsyncLogger->set_level(spdlog::level::debug);

    set_default_logger(m_AsyncLogger);
}

Logger::Logger(const std::string& name)
    : m_Name(name) {
    std::vector<spdlog::sink_ptr> sinks;

    const auto stdoutSinkSharedPtr = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
    stdoutSinkSharedPtr->set_pattern(LOGGER_PATTERN);
    sinks.push_back(stdoutSinkSharedPtr);

    if (!std::filesystem::exists("logs")) {
        std::filesystem::create_directory("logs");
    }

    const auto fileSinkSharedPtr = std::make_shared<spdlog::sinks::basic_file_sink_mt>(
         fmt::format("logs/{}_{:%F_%H-%M-%S}.log", m_Name, std::chrono::system_clock::now())
        );
    fileSinkSharedPtr->set_pattern(LOGGER_PATTERN);
    sinks.push_back(fileSinkSharedPtr);

    m_AsyncLogger = std::make_shared<spdlog::async_logger>(
                                                           m_Name,
                                                           begin(sinks),
                                                           end(sinks),
                                                           spdlog::thread_pool(),
                                                           spdlog::async_overflow_policy::block
                                                          );

    m_AsyncLogger->flush_on(spdlog::level::info);
    m_AsyncLogger->set_level(spdlog::level::debug);

    spdlog::register_logger(m_AsyncLogger);
}

Logger::~Logger() {
    m_AsyncLogger->flush();
}

void Logger::SetLoggingLevel(spdlog::level::level_enum level) {
    m_AsyncLogger->set_level(level);
}

spdlog::level::level_enum Logger::GetLoggingLevel() const {
    return m_AsyncLogger->level();
}

void Logger::AddSink(const spdlog::sink_ptr& sinkPtr) const {
    m_AsyncLogger->sinks().push_back(sinkPtr);
}

void Logger::Trace(const std::string& message) const {
    m_AsyncLogger->trace(message);
}

void Logger::Debug(const std::string& message) const {
    m_AsyncLogger->debug(message);
}

void Logger::Info(const std::string& message) const {
    m_AsyncLogger->info(message);
}

void Logger::Warn(const std::string& message) const {
    m_AsyncLogger->warn(message);
}

void Logger::Error(const std::string& message) const {
    m_AsyncLogger->error(message);
}

void Logger::Critical(const std::string& message) const {
    m_AsyncLogger->critical(message);
}
} // Psychosis
