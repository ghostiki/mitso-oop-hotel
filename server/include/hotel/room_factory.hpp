#pragma once
#include "hotel/repository.hpp"

namespace hotel {
class RoomFactory {
public:
    static RoomPtr create(const std::string& kind, const std::string& id, const std::string& name, int capacity, int price) {
        if (kind == "standard") return std::make_shared<StandardRoom>(id, name, capacity, price);
        if (kind == "comfort") return std::make_shared<ComfortRoom>(id, name, capacity, price);
        if (kind == "suite") return std::make_shared<SuiteRoom>(id, name, capacity, price);
        throw ValidationError("Проверьте категорию номера", {{"kind", "Выберите категорию"}});
    }
};
}
