#include "hotel/dto.hpp"
#include "hotel/room_input.hpp"
#include "hotel/service.hpp"
#include <httplib.h>
#include <iostream>

using namespace hotel;

void reply(httplib::Response& response, int status, const Json& body) {
    response.status = status;
    response.set_content(body.dump(), "application/json; charset=utf-8");
}

int main() {
    InMemoryRoomRepository repository;
    HotelService service(repository);
    service.addRoom(std::make_shared<StandardRoom>("101", "Утренний двор", 1, 75));
    service.addRoom(std::make_shared<ComfortRoom>("102", "Садовый", 2, 120));
    service.addRoom(std::make_shared<SuiteRoom>("201", "Терраса", 2, 160));
    httplib::Server server;
    server.set_exception_handler([](const auto&, auto& response, std::exception_ptr failure) {
        try {
            std::rethrow_exception(failure);
        } catch (const HotelError& error) {
            reply(response, error.status(), {{"code", error.code()}, {"message", error.what()}, {"fields", error.fields()}});
        } catch (const Json::exception&) {
            reply(response, 400, {{"code", "validation"}, {"message", "Некорректный JSON"}});
        } catch (const std::exception& error) {
            std::cerr << error.what() << '\n';
            reply(response, 500, {{"code", "internal"}, {"message", "Ошибка сервера"}});
        }
    });
    server.set_error_handler([](const auto&, auto& response) {
        if (response.body.empty()) reply(response, response.status,
            {{"code", "http_error"}, {"message", "Маршрут или метод недоступен"}});
    });
    server.Get("/api/rooms", [&](const auto&, auto& response) {
        Json body = Json::array();
        for (const auto& room : service.rooms()) body.push_back(dto(*room));
        reply(response, 200, body);
    });
    server.Get(R"(/api/rooms/([A-Za-z0-9-]+))", [&](const auto& request, auto& response) {
        reply(response, 200, dto(*service.room(request.matches[1])));
    });
    server.Post("/api/rooms", [&](const auto& request, auto& response) {
        const auto room = parseRoom(Json::parse(request.body));
        service.addRoom(room);
        response.set_header("Location", "/api/rooms/" + room->id());
        reply(response, 201, dto(*room));
    });
    server.Patch(R"(/api/rooms/([A-Za-z0-9-]+))", [&](const auto& request, auto& response) {
        const auto body = Json::parse(request.body);
        const auto room = service.updateRoom(request.matches[1], [&](const Room& current) {
            return parseRoom(body, &current);
        });
        reply(response, 200, dto(*room));
    });
    const auto guestDto = [](const Guest& guest) { return Json{{"id", guest.id()}, {"name", guest.name()}}; };
    const auto guestText = [](const Json& body, const char* field) {
        if (!body.contains(field) || !body[field].is_string())
            throw ValidationError("Проверьте данные гостя", {{field, "Ожидается строка"}});
        return body[field].get<std::string>();
    };
    server.Get("/api/guests", [&](const auto&, auto& response) {
        Json body = Json::array();
        for (const auto& guest : service.guests()) body.push_back(guestDto(*guest));
        reply(response, 200, body);
    });
    server.Get(R"(/api/guests/([A-Za-z0-9-]+))", [&](const auto& request, auto& response) {
        reply(response, 200, guestDto(*service.guest(request.matches[1])));
    });
    server.Post("/api/guests", [&](const auto& request, auto& response) {
        const auto body = Json::parse(request.body);
        const auto guest = std::make_shared<const Guest>(guestText(body, "id"), guestText(body, "name"));
        service.addGuest(guest);
        response.set_header("Location", "/api/guests/" + guest->id());
        reply(response, 201, guestDto(*guest));
    });
    server.Patch(R"(/api/guests/([A-Za-z0-9-]+))", [&](const auto& request, auto& response) {
        const auto body = Json::parse(request.body);
        if (body.contains("id")) throw ValidationError("Код гостя нельзя изменить", {{"id", "Поле неизменяемо"}});
        reply(response, 200, guestDto(*service.renameGuest(request.matches[1], guestText(body, "name"))));
    });
    std::cout << "Hotel API: http://127.0.0.1:8080\n" << std::flush;
    if (!server.listen("127.0.0.1", 8080)) {
        std::cerr << "Не удалось запустить сервер на порту 8080\n";
        return 1;
    }
}
