#pragma once
#include "hotel/repository.hpp"

namespace hotel {
class HotelService {
    IRoomRepository& rooms_;
public:
    explicit HotelService(IRoomRepository& rooms) : rooms_(rooms) {}
    auto rooms() const { return rooms_.all(); }
    void addRoom(RoomPtr room) {
        if (rooms_.find(room->id())) throw std::invalid_argument("Код номера уже существует");
        rooms_.save(std::move(room));
    }
};
}
