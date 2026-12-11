#pragma once
#include "hotel/error.hpp"
#include <stdexcept>
#include <ostream>
#include <tuple>
#include <string>
#include <utility>

namespace hotel {
class Room {
    std::string id_, name_;
    int capacity_, price_;

protected:
    Room(std::string id, std::string name, int capacity, int price)
        : id_(std::move(id)), name_(std::move(name)), capacity_(capacity), price_(price) {
        if (id_.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-") != std::string::npos || id_.empty())
            throw ValidationError("Код номера должен состоять из букв, цифр или дефисов");
        if (name_.find_first_not_of(" \t\r\n") == std::string::npos)
            throw ValidationError("Укажите название номера");
        if (capacity_ < 1 || capacity_ > 8)
            throw ValidationError("Вместимость должна быть от 1 до 8");
        if (price_ < 1 || price_ > 10000)
            throw ValidationError("Стоимость должна быть от 1 до 10000");
    }
public:
    virtual ~Room() = default;
    virtual std::string kind() const = 0;
    virtual std::string amenity() const = 0;
    virtual std::string describe() const {
        return id_ + " — " + name_ + " · " + amenity();
    }
    const std::string& id() const { return id_; }
    const std::string& name() const { return name_; }
    int capacity() const { return capacity_; }
    int price() const { return price_; }
    bool operator<(const Room& other) const { return std::tie(name_, id_) < std::tie(other.name_, other.id_); }
    bool operator==(const Room& other) const { return name_ == other.name_ && id_ == other.id_; }
    friend std::ostream& operator<<(std::ostream& out, const Room& room) { return out << room.describe(); }
};

class StandardRoom final : public Room {
    bool singleBed_;
public:
    StandardRoom(std::string id, std::string name, int capacity, int price, bool singleBed = true)
        : Room(std::move(id), std::move(name), capacity, price), singleBed_(singleBed) {}
    std::string kind() const override { return "standard"; }
    std::string amenity() const override { return singleBed_ ? "Односпальная кровать" : "Двуспальная кровать"; }
};

class ComfortRoom final : public Room {
    bool balcony_;
public:
    ComfortRoom(std::string id, std::string name, int capacity, int price, bool balcony = true)
        : Room(std::move(id), std::move(name), capacity, price), balcony_(balcony) {}
    std::string kind() const override { return "comfort"; }
    std::string amenity() const override { return balcony_ ? "Балкон" : "Вид во двор"; }
};

class SuiteRoom final : public Room {
    bool livingRoom_;
public:
    SuiteRoom(std::string id, std::string name, int capacity, int price, bool livingRoom = true)
        : Room(std::move(id), std::move(name), capacity, price), livingRoom_(livingRoom) {}
    std::string kind() const override { return "suite"; }
    std::string amenity() const override { return livingRoom_ ? "Гостиная" : "Зона отдыха"; }
};
}
