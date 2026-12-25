#include "timer.h"

#include <windows.h>

Timer::Timer() {
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    start = now.QuadPart;
}

double Timer::ms() const {
    LARGE_INTEGER now, frequency;
    QueryPerformanceCounter(&now);
    QueryPerformanceFrequency(&frequency);
    return (now.QuadPart - start) * 1000.0 / frequency.QuadPart;
}
