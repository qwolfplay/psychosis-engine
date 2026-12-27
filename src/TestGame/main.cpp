/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#include "Psychosis/Core/Game.h"

int main() {
    Psychosis::Game *game = new Psychosis::Game();
    game->Run();

    delete game;

    return 0;
}
