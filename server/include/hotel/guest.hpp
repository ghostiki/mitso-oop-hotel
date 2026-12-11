#pragma once
#include "hotel/error.hpp"
#include <memory>
#include <string>
#include <utility>

namespace hotel {
class Guest {
    std::string id_, name_;
public:
    Guest(std::string id, std::string name) : id_(std::move(id)), name_(std::move(name)) {
        Fields errors;
        if (id_.empty() || id_.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-") != std::string::npos)
            errors["id"] = "Укажите код из букв, цифр или дефисов";
        if (name_.find_first_not_of(" \t\r\n") == std::string::npos) errors["name"] = "Укажите имя гостя";
        if (!errors.empty()) throw ValidationError("Проверьте данные гостя", std::move(errors));
    }
    const std::string& id() const { return id_; }
    const std::string& name() const { return name_; }
};

class BookingLink {
    std::weak_ptr<const Guest> guest_;
public:
    explicit BookingLink(const std::shared_ptr<const Guest>& guest) : guest_(guest) {}
    auto guest() const { return guest_.lock(); }
};
}
