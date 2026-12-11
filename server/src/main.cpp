#include "hotel/dto.hpp"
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
    std::cout << "Hotel API: http://127.0.0.1:8080\n" << std::flush;
    if (!server.listen("127.0.0.1", 8080)) {
        std::cerr << "Не удалось запустить сервер на порту 8080\n";
        return 1;
    }
}
