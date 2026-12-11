/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

#pragma once


#include <array>

namespace Psychosis::Buffers
{
template <typename T, std::size_t size>
class RingBuffer final
{
    // static_assert(std::is_trivially_copyable_v<T>, "RingBuffer only supports trivially copyable types");
    static_assert(size > 0, "RingBuffer size must be greater than 0");

    std::array<T, size> m_Data;

    std::size_t m_Read;
    std::size_t m_Write;
    bool        m_IsFull;

public:
    RingBuffer();

    T& operator[](std::size_t index);

    [[nodiscard]] const T& operator[](std::size_t index) const;

    void Push(const T& data);

    [[nodiscard]] std::size_t Size() const;

    [[nodiscard]] bool Full() const;
};
} // Psychosis:Buffers

#include "RingBuffer.inl"
