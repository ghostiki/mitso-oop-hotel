#pragma once
#include <fstream>
#include <stdexcept>
#include <string_view>

namespace hotel {
class Journal {
    std::ofstream file_;
public:
    explicit Journal(const char* path) : file_(path, std::ios::app) {
        if (!file_) throw std::runtime_error("Не удалось открыть журнал");
        file_.exceptions(std::ios::badbit | std::ios::failbit);
    }
    void write(std::string_view message) {
        file_ << message << '\n';
        file_.flush();
    }
};
}
