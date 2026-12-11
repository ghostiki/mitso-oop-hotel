#pragma once
#include <map>
#include <stdexcept>
#include <string>
#include <utility>

namespace hotel {
using Fields = std::map<std::string, std::string>;
class HotelError : public std::invalid_argument {
    int status_;
    std::string code_;
    Fields fields_;
public:
    HotelError(int status, std::string code, std::string message, Fields fields = {})
        : std::invalid_argument(std::move(message)), status_(status), code_(std::move(code)), fields_(std::move(fields)) {}
    int status() const { return status_; }
    const auto& code() const { return code_; }
    const auto& fields() const { return fields_; }
};
struct ValidationError : HotelError {
    explicit ValidationError(std::string message, Fields fields = {})
        : HotelError(400, "validation", std::move(message), std::move(fields)) {}
};
struct NotFoundError : HotelError {
    explicit NotFoundError(std::string message) : HotelError(404, "not_found", std::move(message)) {}
};
struct ConflictError : HotelError {
    explicit ConflictError(std::string message) : HotelError(409, "conflict", std::move(message)) {}
};
}
