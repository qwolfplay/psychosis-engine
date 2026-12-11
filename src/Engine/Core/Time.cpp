/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#include "Time.h"

namespace Psychosis
{

std::chrono::steady_clock Time::m_SteadyClock = std::chrono::steady_clock();

} // namespace Psychosis
