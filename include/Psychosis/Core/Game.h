/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#pragma once

namespace Psychosis
{
class Game final
{
public:
    Game();

    Game(Game&) = delete;

    void Run();

    void operator=(const Game&) = delete;

    static Game* GetInstance();
};
} // Psychosis
