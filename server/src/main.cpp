#include "hotel/service.hpp"
#include <iostream>

class FakeRepository final : public hotel::IRoomRepository {
    hotel::RoomPtr room_;
public:
    std::vector<hotel::RoomPtr> all() const override { return room_ ? std::vector{room_} : std::vector<hotel::RoomPtr>{}; }
    hotel::RoomPtr find(const std::string& id) const override { return room_ && room_->id() == id ? room_ : nullptr; }
    void save(hotel::RoomPtr room) override { room_ = std::move(room); }
};

void demo(hotel::IRoomRepository& repository) {
    hotel::HotelService service(repository);
    service.addRoom(std::make_shared<hotel::StandardRoom>("101", "Утренний двор", 1, 75));
    std::cout << service.rooms().at(0)->describe() << '\n';
}

int main() {
    hotel::InMemoryRoomRepository real;
    FakeRepository fake;
    demo(real);
    demo(fake);
}
