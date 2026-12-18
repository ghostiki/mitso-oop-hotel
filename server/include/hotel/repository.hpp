#pragma once
#include "hotel/room.hpp"
#include "hotel/error.hpp"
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
    virtual bool contains(const std::string& id) const = 0;
    virtual void remove(const std::string& id) = 0;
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
        if (found == rooms_.end()) throw NotFoundError("Номер не найден");
        return found->second;
    }
    bool contains(const std::string& id) const override {
        return rooms_.contains(id);
    }
    void remove(const std::string& id) override {
        if (!rooms_.erase(id)) throw NotFoundError("Номер не найден");
    }
    void save(RoomPtr room) override {
        const auto id = room->id();
        rooms_.insert_or_assign(id, std::move(room));
    }
};
}
