#pragma once
#include "hotel/repository.hpp"
#include "hotel/guest.hpp"
#include "hotel/booking_policy.hpp"
#include <mutex>

namespace hotel {
class HotelService {
    IRoomRepository& rooms_;
    std::map<std::string, std::shared_ptr<const Guest>> guests_;
    std::vector<Booking> bookings_;
    const IBookingPolicy& policy_;
    mutable std::mutex mutex_;
public:
    HotelService(IRoomRepository& rooms, const IBookingPolicy& policy) : rooms_(rooms), policy_(policy) {}
    std::vector<Booking> bookings() const {
        std::lock_guard lock(mutex_);
        return bookings_;
    }
    Booking reserve(const std::string& roomId, const std::string& guestId,
                    const std::string& arrival, const std::string& departure) {
        std::lock_guard lock(mutex_);
        rooms_.find(roomId);
        findGuest(guestId);
        Booking booking("B" + std::to_string(bookings_.size() + 1), roomId, guestId, arrival, departure);
        policy_.validate(booking, bookings_);
        bookings_.push_back(booking);
        return booking;
    }
    Booking booking(const std::string& id) const {
        std::lock_guard lock(mutex_);
        const auto found = std::find_if(bookings_.begin(), bookings_.end(), [&](const auto& b) { return b.id() == id; });
        if (found == bookings_.end()) throw NotFoundError("Бронь не найдена");
        return *found;
    }
    Booking cancel(const std::string& id) {
        std::lock_guard lock(mutex_);
        const auto found = std::find_if(bookings_.begin(), bookings_.end(), [&](const auto& b) { return b.id() == id; });
        if (found == bookings_.end()) throw NotFoundError("Бронь не найдена");
        found->cancel();
        return *found;
    }
    auto rooms() const { std::lock_guard lock(mutex_); return rooms_.all(); }
    auto room(const std::string& id) const { std::lock_guard lock(mutex_); return rooms_.find(id); }
    void removeRoom(const std::string& id) {
        std::lock_guard lock(mutex_);
        rooms_.find(id);
        for (const auto& booking : bookings_) {
            if (booking.roomId() == id && !booking.cancelled())
                throw ConflictError("У номера есть активные бронирования");
        }
        rooms_.remove(id);
    }
    void addRoom(RoomPtr room) {
        std::lock_guard lock(mutex_);
        if (rooms_.contains(room->id())) throw ConflictError("Код номера уже существует");
        rooms_.save(std::move(room));
    }
    std::vector<std::shared_ptr<const Guest>> guests() const {
        std::lock_guard lock(mutex_);
        std::vector<std::shared_ptr<const Guest>> result;
        for (const auto& entry : guests_) result.push_back(entry.second);
        return result;
    }
    void addGuest(std::shared_ptr<const Guest> guest) {
        std::lock_guard lock(mutex_);
        if (!guests_.try_emplace(guest->id(), guest).second) throw ConflictError("Код гостя уже существует");
    }
    std::shared_ptr<const Guest> guest(const std::string& id) const {
        std::lock_guard lock(mutex_);
        return findGuest(id);
    }
    std::shared_ptr<const Guest> renameGuest(const std::string& id, const std::string& name) {
        std::lock_guard lock(mutex_);
        findGuest(id);
        auto guest = std::make_shared<const Guest>(id, name);
        guests_.insert_or_assign(id, guest);
        return guest;
    }

private:
    std::shared_ptr<const Guest> findGuest(const std::string& id) const {
        const auto found = guests_.find(id);
        if (found == guests_.end()) throw NotFoundError("Гость не найден");
        return found->second;
    }

public:
    template<class Change>
    RoomPtr updateRoom(const std::string& id, Change change) {
        std::lock_guard lock(mutex_);
        const auto room = change(*rooms_.find(id));
        if (room->id() != id) throw ValidationError("Код номера нельзя изменить");
        rooms_.save(room);
        return room;
    }
};
}
