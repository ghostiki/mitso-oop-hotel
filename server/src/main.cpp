#include "hotel/room.hpp"
#include <iostream>
#include <memory>
#include <type_traits>
#include <vector>

struct BaseValue { int id; };
struct DetailedValue : BaseValue { int capacity; };
static_assert(std::is_abstract_v<hotel::Room>);

int main() {
    using namespace hotel;
    std::vector<std::unique_ptr<Room>> rooms;
    rooms.push_back(std::make_unique<StandardRoom>("101", "Утренний двор", 1, 75));
    rooms.push_back(std::make_unique<ComfortRoom>("102", "Садовый", 2, 120));
    rooms.push_back(std::make_unique<SuiteRoom>("201", "Терраса", 2, 160));
    for (const auto& room : rooms)
        std::cout << room->describe() << '\n';
    const DetailedValue detailed{{101}, 1};
    const BaseValue sliced = detailed;
    std::cout << "После срезки остался код: " << sliced.id << '\n';
}
