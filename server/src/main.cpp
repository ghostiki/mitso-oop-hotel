#include "hotel/service.hpp"
#include <iostream>

template<class Action>
void atBoundary(Action action) {
    try {
        action();
    } catch (const hotel::HotelError& error) {
        std::cout << error.status() << " " << error.code() << " — " << error.what() << '\n';
    }
}

int main() {
    hotel::InMemoryRoomRepository repository;
    hotel::HotelService service(repository);
    auto room = std::make_shared<hotel::StandardRoom>("101", "Утренний двор", 1, 75);
    service.addRoom(room);
    atBoundary([] { hotel::StandardRoom invalid("102", "", 4, 75); });
    atBoundary([&] { service.room("missing"); });
    atBoundary([&] { service.addRoom(room); });
}
