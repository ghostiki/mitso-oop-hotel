#include "hotel/dto.hpp"
#include "hotel/room_input.hpp"
#include "hotel/seed.hpp"
#include <string_view>
#include <httplib.h>
#include <iostream>

using namespace hotel;

void reply(httplib::Response& response, int status, const Json& body) {
    response.status = status;
    response.set_content(body.dump(), "application/json; charset=utf-8");
}

int main(int argc, char** argv) {
    if (argc > 2 || (argc == 2 && std::string_view(argv[1]) != "--demo")) {
        std::cerr << "Использование: hotel [--demo]\n";
        return 2;
    }
    InMemoryRoomRepository repository;
    NoOverlapPolicy policy;
    HotelService service(repository, policy);
    if (argc == 2) seed(service);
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
    server.Delete(R"(/api/rooms/([A-Za-z0-9-]+))", [&](const auto& request, auto& response) {
        service.removeRoom(request.matches[1]);
        response.status = 204;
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
    const auto readText = [](const Json& body, const char* field) {
        if (!body.contains(field) || !body[field].is_string())
            throw ValidationError("Проверьте данные формы", {{field, "Ожидается строка"}});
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
        const auto guest = std::make_shared<const Guest>(readText(body, "id"), readText(body, "name"));
        service.addGuest(guest);
        response.set_header("Location", "/api/guests/" + guest->id());
        reply(response, 201, guestDto(*guest));
    });
    server.Patch(R"(/api/guests/([A-Za-z0-9-]+))", [&](const auto& request, auto& response) {
        const auto body = Json::parse(request.body);
        if (body.contains("id")) throw ValidationError("Код гостя нельзя изменить", {{"id", "Поле неизменяемо"}});
        reply(response, 200, guestDto(*service.renameGuest(request.matches[1], readText(body, "name"))));
    });
    const auto bookingDto = [](const Booking& booking) {
        return Json{{"id", booking.id()}, {"roomId", booking.roomId()}, {"guestId", booking.guestId()},
            {"arrival", booking.arrival()}, {"departure", booking.departure()}, {"cancelled", booking.cancelled()}};
    };
    server.Get("/api/bookings", [&](const auto&, auto& response) {
        Json body = Json::array();
        for (const auto& booking : service.bookings()) body.push_back(bookingDto(booking));
        reply(response, 200, body);
    });
    server.Get(R"(/api/bookings/(B[0-9]+))", [&](const auto& request, auto& response) {
        reply(response, 200, bookingDto(service.booking(request.matches[1])));
    });
    server.Post("/api/bookings", [&](const auto& request, auto& response) {
        const auto body = Json::parse(request.body);
        const auto booking = service.reserve(readText(body, "roomId"), readText(body, "guestId"),
            readText(body, "arrival"), readText(body, "departure"));
        response.set_header("Location", "/api/bookings/" + booking.id());
        reply(response, 201, bookingDto(booking));
    });
    server.Post(R"(/api/bookings/(B[0-9]+)/cancel)", [&](const auto& request, auto& response) {
        reply(response, 200, bookingDto(service.cancel(request.matches[1])));
    });
    std::cout << "Hotel API: http://127.0.0.1:8080\n" << std::flush;
    if (!server.listen("127.0.0.1", 8080)) {
        std::cerr << "Не удалось запустить сервер на порту 8080\n";
        return 1;
    }
}
