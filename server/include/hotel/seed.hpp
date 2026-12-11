#pragma once
#include "hotel/room_factory.hpp"
#include "hotel/service.hpp"

namespace hotel {
inline void seed(HotelService& service) {
    service.addRoom(RoomFactory::create("standard", "101", "Утренний двор", 1, 75));
    service.addRoom(RoomFactory::create("comfort", "102", "Садовый", 2, 120));
    service.addRoom(RoomFactory::create("suite", "201", "Терраса", 2, 160));
    service.addRoom(RoomFactory::create("comfort", "202", "Семейный", 4, 195));
    service.addRoom(RoomFactory::create("suite", "301", "Панорама", 4, 280));
    service.addGuest(std::make_shared<const Guest>("G1", "Анна Романова"));
    service.addGuest(std::make_shared<const Guest>("G2", "Максим Орлов"));
}
}
