/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#pragma once

#include <chrono>

namespace Psychosis
{

class Time
{
public:
    static double s_Time;

    static double s_DeltaTime;

private:
    static std::chrono::steady_clock m_SteadyClock;

    static void ComputeDeltaTime();
};

} // namespace Psychosis
