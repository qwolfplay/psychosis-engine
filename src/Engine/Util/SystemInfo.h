/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Developement Team. All rights reserved.
 */

#pragma once
#include <string>

#include "SDL3/SDL_cpuinfo.h"
#include "SDL3/SDL_platform.h"

namespace Psychosis
{
class SystemInfo final
{
public:
    struct T_ISExtensions
    {
        bool HasAVX    : 1 = false;
        bool HasAVX2   : 1 = false;
        bool HasAVX512F: 1 = false;
        bool HasLASX   : 1 = false;
        bool HasLSX    : 1 = false;
        bool HasMMX    : 1 = false;
        bool HasNEON   : 1 = false;
        bool HasSSE    : 1 = false;
        bool HasSSE2   : 1 = false;
        bool HasSSE3   : 1 = false;
        bool HasSSE41  : 1 = false;
        bool HasSSE42  : 1 = false;
    };

    std::string    Platform;
    int            LogicalCoreCount;
    T_ISExtensions ISExtenions;

private:
    static T_ISExtensions GetInstructionSetExtensions();

public:
    SystemInfo() {
        Platform         = SDL_GetPlatform();
        LogicalCoreCount = SDL_GetNumLogicalCPUCores();
        ISExtenions      = GetInstructionSetExtensions();
    }
};
} // Psychosis
