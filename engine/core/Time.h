#pragma once

#include <chrono>

namespace MaxEngine {

class Time {
public:
    static float DeltaTime() { return m_DeltaTime; }
    static float TotalTime() { return m_TotalTime; }

    static void Update() {
        auto currentTime = std::chrono::high_resolution_clock::now();
        m_DeltaTime = std::chrono::duration<float, std::chrono::seconds::period>(currentTime - m_LastTime).count();
        m_LastTime = currentTime;
        m_TotalTime += m_DeltaTime;
    }

private:
    static inline float m_DeltaTime = 0.0f;
    static inline float m_TotalTime = 0.0f;
    static inline std::chrono::high_resolution_clock::time_point m_LastTime = std::chrono::high_resolution_clock::now();
};

} // namespace MaxEngine
