/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#include <type_traits>

#define INT_CHECK \
    static_assert( \
            std::is_integral_v<T> && \
            !std::is_same_v<std::remove_cv_t<T>, bool> && \
            !std::is_same_v<std::remove_cv_t<T>, char> && \
            !std::is_same_v<std::remove_cv_t<T>, signed char> && \
            !std::is_same_v<std::remove_cv_t<T>, unsigned char> && \
            !std::is_same_v<std::remove_cv_t<T>, wchar_t> && \
            !std::is_same_v<std::remove_cv_t<T>, char16_t> && \
            !std::is_same_v<std::remove_cv_t<T>, char32_t>, \
            "Type must be a whole number (int, long, etc.)" \
        )

#define FLOAT_CHECK \
    static_assert( \
        std::is_floating_point_v<T>, \
        "Type must be a floating-point number (float, double, long double)" \
    )

namespace Psychosis
{
template <typename T>
T Random::RandomInt() {
    INT_CHECK;

    T min = std::numeric_limits<T>::min();
    T max = std::numeric_limits<T>::max();

    auto distrib = std::uniform_int_distribution<T>(min, max);

    return GetInstance()->m_Generator(distrib);
}

template <typename T>
T Random::RandomInt(T min, T max) {
    INT_CHECK;

    auto distrib = std::uniform_int_distribution<T>(min, max);

    return GetInstance()->m_Generator(distrib);
}
} // Psychosis
