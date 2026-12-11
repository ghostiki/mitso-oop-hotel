#pragma once
#include <memory>
#include <string>
#include <utility>
#include <stdexcept>

namespace hotel {
class Guest {
    std::string id_, name_;
public:
    Guest(std::string id, std::string name) : id_(std::move(id)), name_(std::move(name)) {
        if (id_.empty() || name_.find_first_not_of(" \t\r\n") == std::string::npos)
            throw std::invalid_argument("Укажите код и имя гостя");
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
