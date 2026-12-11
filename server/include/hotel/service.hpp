#pragma once
#include "hotel/repository.hpp"

namespace hotel {
class HotelService {
    IRoomRepository& rooms_;
public:
    explicit HotelService(IRoomRepository& rooms) : rooms_(rooms) {}
    auto rooms() const { return rooms_.all(); }
    auto room(const std::string& id) const { return rooms_.find(id); }
    void addRoom(RoomPtr room) {
        if (rooms_.contains(room->id())) throw ConflictError("Код номера уже существует");
        rooms_.save(std::move(room));
    }
};
}
