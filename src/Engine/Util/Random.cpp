/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#include "Random.h"

namespace Psychosis
{
Random* Random::s_Instance = nullptr;

Random::Random()
    : m_Generator(std::random_device{}()) {
    s_Instance = this;
}

Random* Random::GetInstance() {
    if (s_Instance == nullptr) {
        Random();
    }

    return s_Instance;
}
}
