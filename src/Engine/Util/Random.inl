/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#include <type_traits>

#define INT_CHECK \
    (\
        std::is_integral_v<T> && \
        !std::is_same_v<std::remove_cv_t<T>, bool> && \
        !std::is_same_v<std::remove_cv_t<T>, char> && \
        !std::is_same_v<std::remove_cv_t<T>, signed char> && \
        !std::is_same_v<std::remove_cv_t<T>, unsigned char> && \
        !std::is_same_v<std::remove_cv_t<T>, wchar_t> && \
        !std::is_same_v<std::remove_cv_t<T>, char16_t> && \
        !std::is_same_v<std::remove_cv_t<T>, char32_t> \
    )

#define FLOAT_CHECK \
        (std::is_floating_point_v<T>)

namespace Psychosis
{
template <typename T>
T Random::Rand() {
    static_assert(INT_CHECK || FLOAT_CHECK, "Type must either a whole number or floating-point number");

    if (INT_CHECK) {
        return GetInstance()->RandomInt<T>();
    }

    if (FLOAT_CHECK) {
        return GetInstance()->RandomReal<T>();
    }

    return 0;
}

template <typename T>
T Random::RandomInt() {
    static_assert(INT_CHECK, "Type must be a whole number (int, long, etc.)");

    T min = std::numeric_limits<T>::min();
    T max = std::numeric_limits<T>::max();

    auto distrib = std::uniform_int_distribution<T>(min, max);

    return m_Generator(distrib);
}

template <typename T>
T Random::RandomInt(T min, T max) {
    INT_CHECK;

    auto distrib = std::uniform_int_distribution<T>(min, max);

    return m_Generator(distrib);
}
} // Psychosis
