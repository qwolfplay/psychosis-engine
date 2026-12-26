/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#pragma once

#include <random>

namespace Psychosis
{
class Random
{
    static Random* s_Instance;

    std::random_device m_RandomDevice;
    std::mt19937_64    m_Generator;

public:
    Random();

    ~Random() = default;

    Random(Random&) = delete;

    void operator=(Random&) = delete;

    static Random* GetInstance();

    template <typename T>
    static T Rand();

    template <typename T>
    T RandomInt();

    template <typename T>
    T RandomInt(T min, T max);

    template <typename T>
    T RandomReal();

    template <typename T>
    T RandomReal(T min, T max);
};
} // Psychosis

#include "Random.inl"