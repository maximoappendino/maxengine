#pragma once

#include <iostream>
#include <string>

namespace MaxEngine {

class Log {
public:
    enum class Level {
        Info,
        Warn,
        Error
    };

    static void Info(const std::string& message) {
        std::cout << "[INFO] " << message << std::endl;
    }

    static void Warn(const std::string& message) {
        std::cout << "[WARN] " << message << std::endl;
    }

    static void Error(const std::string& message) {
        std::cerr << "[ERROR] " << message << std::endl;
    }
};

} // namespace MaxEngine

#define ME_LOG_INFO(msg) ::MaxEngine::Log::Info(msg)
#define ME_LOG_WARN(msg) ::MaxEngine::Log::Warn(msg)
#define ME_LOG_ERROR(msg) ::MaxEngine::Log::Error(msg)
