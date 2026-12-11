/*
 * This file is a part of Psychosis Engine and is distributed under the GNU Affero General Public License.
 *
 * Copyright (c) 2026 Psychosis Engine Development Team. All rights reserved.
 */

namespace Psychosis::Buffers
{
template <typename T, std::size_t size>
RingBuffer<T, size>::RingBuffer()
    : m_Data(std::array<T, size>()),
      m_Read(0),
      m_Write(0),
      m_IsFull(false) { }

template <typename T, std::size_t size>
T& RingBuffer<T, size>::operator[](std::size_t index) {
    // NOTE: `% size` can be replaced with this:
    //  if (actualIndex >= Capacity) {
    //      actualIndex -= Capacity;
    //  }
    // for a bit faster execution if the compiler doesn't optimize modulo for small constants
    // (but most likely when using -O3 the compiler will optimize it anyway)
    std::size_t realIndex = (index + m_Read) % size;

    return m_Data[realIndex];
}

template <typename T, std::size_t size>
const T& RingBuffer<T, size>::operator[](std::size_t index) const {
    std::size_t realIndex = (index + m_Read) % size; // NOTE @ Line 18

    return m_Data[realIndex];
}

template <typename T, std::size_t size>
void RingBuffer<T, size>::Push(const T& data) {
    m_Data[m_Write] = data;
    m_Write         = (m_Write + 1) % size;

    if (m_IsFull) {
        m_Read = (m_Read + 1) % size;
    } else if (m_Write == m_Read) {
        m_IsFull = true;
    }
}

template <typename T, std::size_t size>
std::size_t RingBuffer<T, size>::Size() const {
    return size;
}

template <typename T, std::size_t size>
bool RingBuffer<T, size>::Full() const {
    return m_IsFull;
}
} // Psychosis::Buffers
