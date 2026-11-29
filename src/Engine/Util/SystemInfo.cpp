/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Developement Team. All rights reserved.
 */

#include "SystemInfo.h"

#include "SDL3/SDL_cpuinfo.h"

namespace Psychosis
{
static SystemInfo::T_ISExtensions GetInstructionSetExtensions() {
    return SystemInfo::T_ISExtensions{
        .HasAVX     = SDL_HasAVX(),
        .HasAVX2    = SDL_HasAVX2(),
        .HasAVX512F = SDL_HasAVX512F(),
        .HasLASX    = SDL_HasLASX(),
        .HasLSX     = SDL_HasLSX(),
        .HasMMX     = SDL_HasMMX(),
        .HasNEON    = SDL_HasNEON(),
        .HasSSE     = SDL_HasSSE(),
        .HasSSE2    = SDL_HasSSE2(),
        .HasSSE3    = SDL_HasSSE3(),
        .HasSSE41   = SDL_HasSSE41(),
        .HasSSE42   = SDL_HasSSE42(),
    };
}
} // Psychosis
