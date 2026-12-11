#pragma once
#include "hotel/error.hpp"
#include <algorithm>
#include <chrono>
#include <string>
#include <vector>

namespace hotel {
inline std::chrono::sys_days parseDate(const std::string& value, const std::string& field) {
    const auto validFormat = value.size() == 10 && value[4] == '-' && value[7] == '-' &&
        std::all_of(value.begin(), value.begin() + 4, [](char c) { return c >= '0' && c <= '9'; }) &&
        value.substr(5, 2).find_first_not_of("0123456789") == std::string::npos &&
        value.substr(8, 2).find_first_not_of("0123456789") == std::string::npos;
    if (!validFormat) throw ValidationError("Проверьте даты", {{field, "Используйте формат ГГГГ-ММ-ДД"}});
    using namespace std::chrono;
    const auto date = year(std::stoi(value.substr(0, 4))) /
        month(std::stoi(value.substr(5, 2))) / day(std::stoi(value.substr(8, 2)));
    if (!date.ok() || date.year() < year(1))
        throw ValidationError("Проверьте даты", {{field, "Укажите существующую дату"}});
    return sys_days(date);
}

class Booking {
    std::string id_, roomId_, guestId_, arrival_, departure_;
    std::chrono::sys_days from_, to_;
    bool cancelled_ = false;
public:
    Booking(std::string id, std::string roomId, std::string guestId, std::string arrival, std::string departure)
        : id_(std::move(id)), roomId_(std::move(roomId)), guestId_(std::move(guestId)),
          arrival_(std::move(arrival)), departure_(std::move(departure)),
          from_(parseDate(arrival_, "arrival")), to_(parseDate(departure_, "departure")) {
        if (from_ >= to_) throw ValidationError("Проверьте даты", {{"departure", "Выезд должен быть позже заезда"}});
    }
    const auto& id() const { return id_; }
    const auto& roomId() const { return roomId_; }
    const auto& guestId() const { return guestId_; }
    const auto& arrival() const { return arrival_; }
    const auto& departure() const { return departure_; }
    bool cancelled() const { return cancelled_; }
    bool overlaps(const Booking& other) const { return from_ < other.to_ && other.from_ < to_; }
    void cancel() {
        if (cancelled_) throw ConflictError("Бронь уже отменена");
        cancelled_ = true;
    }
};

class BookingPolicy {
public:
    void validate(const Booking& candidate, const std::vector<Booking>& current) const {
        for (const auto& booking : current) {
            if (!booking.cancelled() && booking.roomId() == candidate.roomId() && booking.overlaps(candidate))
                throw ConflictError("Номер уже забронирован на часть выбранного периода");
        }
    }
};
}
