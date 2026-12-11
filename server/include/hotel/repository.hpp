#pragma once
#include "hotel/room.hpp"
#include <map>
#include <memory>
#include <vector>

namespace hotel {
using RoomPtr = std::shared_ptr<const Room>;
class IRoomRepository {
public:
    virtual ~IRoomRepository() = default;
    virtual std::vector<RoomPtr> all() const = 0;
    virtual RoomPtr find(const std::string& id) const = 0;
    virtual void save(RoomPtr room) = 0;
};

class InMemoryRoomRepository final : public IRoomRepository {
    std::map<std::string, RoomPtr> rooms_;
public:
    std::vector<RoomPtr> all() const override {
        std::vector<RoomPtr> rooms;
        for (const auto& entry : rooms_) rooms.push_back(entry.second);
        return rooms;
    }
    RoomPtr find(const std::string& id) const override {
        const auto found = rooms_.find(id);
        return found == rooms_.end() ? nullptr : found->second;
    }
    void save(RoomPtr room) override {
        const auto id = room->id();
        rooms_.insert_or_assign(id, std::move(room));
    }
};
}
