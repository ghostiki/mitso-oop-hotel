#pragma once
#include "hotel/dto.hpp"
#include "hotel/repository.hpp"

namespace hotel {
inline RoomPtr parseRoom(const Json& body, const Room* current = nullptr) {
    if (!body.is_object()) throw ValidationError("Ожидается объект JSON");
    Fields errors;
    const auto text = [&](const char* key, std::string fallback) {
        if (!body.contains(key) && current) return fallback;
        if (body.contains(key) && body[key].is_string()) {
            auto value = body[key].get<std::string>();
            const auto first = value.find_first_not_of(" \t\r\n");
            if (first != std::string::npos) return value.substr(first, value.find_last_not_of(" \t\r\n") - first + 1);
        }
        errors[key] = "Заполните поле";
        return std::string{};
    };
    const auto number = [&](const char* key, int fallback, int maximum) {
        if (!body.contains(key) && current) return fallback;
        if (body.contains(key) && body[key].is_number_integer() && body[key] >= 1 && body[key] <= maximum)
            return body[key].get<int>();
        errors[key] = "Введите целое число от 1 до " + std::to_string(maximum);
        return 0;
    };
    const auto id = current ? current->id() : text("id", {});
    if (current && body.contains("id")) errors["id"] = "Код номера нельзя изменить";
    if (!id.empty() && id.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-") != std::string::npos)
        errors["id"] = "Допустимы буквы, цифры и дефисы";
    const auto name = text("name", current ? current->name() : "");
    const auto kind = text("kind", current ? current->kind() : "");
    const auto capacity = number("capacity", current ? current->capacity() : 0, 8);
    const auto price = number("price", current ? current->price() : 0, 10000);
    if (kind != "standard" && kind != "comfort" && kind != "suite") errors["kind"] = "Выберите категорию";
    if (!errors.empty()) throw ValidationError("Проверьте поля номера", std::move(errors));
    if (kind == "standard") return std::make_shared<StandardRoom>(id, name, capacity, price);
    if (kind == "comfort") return std::make_shared<ComfortRoom>(id, name, capacity, price);
    return std::make_shared<SuiteRoom>(id, name, capacity, price);
}
}
