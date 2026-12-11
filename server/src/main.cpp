#include "hotel/guest.hpp"
#include "hotel/room.hpp"
#include "hotel/value_repository.hpp"
#include <algorithm>
#include <iostream>
#include <ranges>

static_assert(!hotel::Identifiable<int>);
int main() {
    using namespace hotel;
    Repository<StandardRoom> rooms;
    Repository<Guest> guests;
    rooms.save(StandardRoom("102", "Садовый", 2, 120));
    rooms.save(StandardRoom("101", "Утренний двор", 1, 75));
    rooms.save(StandardRoom("201", "Терраса", 2, 160));
    guests.save(Guest("G1", "Анна"));
    auto catalog = rooms.all();
    std::ranges::sort(catalog, [](const auto& a, const auto& b) { return a < b; });
    for (const auto& room : catalog | std::views::filter([](const auto& r) { return r.price() <= 160; }))
        std::cout << room << '\n';
    std::cout << "Гость: " << guests.all().at(0).name() << '\n';
}
