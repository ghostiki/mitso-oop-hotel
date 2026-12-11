#include "hotel/room.hpp"
#include <iostream>
#include <vector>

int main() {
    using hotel::Room;
    const std::vector<Room> rooms{
        {"101", "Утренний двор", 1, 75},
        {"102", "Садовый", 2, 120},
        {"201", "Терраса", 2, 160},
        {"202", "Семейный", 4, 195},
        {"301", "Панорама", 4, 280},
    };
    for (const auto& room : rooms)
        std::cout << room.id() << " — " << room.name() << ", гостей: "
                  << room.capacity() << ", BYN за ночь: " << room.price() << '\n';
    try {
        Room invalid("999", " ", 1, 100);
    } catch (const std::invalid_argument& error) {
        std::cout << "Ожидаемая ошибка: " << error.what() << '\n';
        return 0;
    }
    return 1;
}
