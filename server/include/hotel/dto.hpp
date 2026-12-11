#pragma once
#include "hotel/room.hpp"
#include <nlohmann/json.hpp>

namespace hotel {
using Json = nlohmann::json;

struct RoomDto {
    std::string id, name, kind, amenity;
    int capacity, price;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(RoomDto, id, name, kind, amenity, capacity, price)

inline RoomDto dto(const Room& room) {
    return {room.id(), room.name(), room.kind(), room.amenity(), room.capacity(), room.price()};
}
}
