#pragma once

#include <chrono>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

namespace drone_mst {

// Bo dem thoi gian do phan giai cao (< 1 micro-giay tren Windows MinGW bang QueryPerformanceCounter)
// Tranh sai so 1-15ms cua steady_clock tren GCC 6.3 MinGW Windows
class HighResTimer {
public:
    void start() {
#ifdef _WIN32
        QueryPerformanceCounter(&t0_);
#else
        t0_ = std::chrono::steady_clock::now();
#endif
    }

    double elapsed_ms() const {
#ifdef _WIN32
        LARGE_INTEGER t1, freq;
        QueryPerformanceCounter(&t1);
        QueryPerformanceFrequency(&freq);
        return static_cast<double>(t1.QuadPart - t0_.QuadPart) * 1000.0 /
               static_cast<double>(freq.QuadPart);
#else
        auto t1 = std::chrono::steady_clock::now();
        return std::chrono::duration<double, std::milli>(t1 - t0_).count();
#endif
    }

private:
#ifdef _WIN32
    LARGE_INTEGER t0_{};
#else
    std::chrono::steady_clock::time_point t0_{};
#endif
};

}  // namespace drone_mst
