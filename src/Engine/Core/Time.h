//
// Created by wolfplay on 12/1/26.
//

#ifndef PSYCHOSIS_ENGINE_TIME_H
#define PSYCHOSIS_ENGINE_TIME_H
#include <chrono>

namespace Psychosis
{

class Time
{
public:
    static double s_Time;

    static double s_DeltaTime;

private:
    static std::chrono::steady_clock m_SteadyClock;

    static void ComputeDeltaTime();
};

} // namespace Psychosis

#endif // PSYCHOSIS_ENGINE_TIME_H
