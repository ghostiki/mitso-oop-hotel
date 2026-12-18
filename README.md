# Гостиница «Сосны»

[Открыть сайт](https://mitso-hotel-oop.lera-znak.workers.dev) · [Все версии лабораторных](https://github.com/ghostiki/mitso-oop-hotel/tags) · [Контракт API](docs/contract.md) · [Отчёт](docs/report.md)

Объектно-ориентированное программирование, вариант № 5. Приложение хранит номера, гостей и бронирования. Для одного номера допускаются только непересекающиеся периоды проживания. День выезда может быть днём заезда следующего гостя.

## Лабораторные работы

| Версия | Тема |
| --- | --- |
| [ЛР 1](https://github.com/ghostiki/mitso-oop-hotel/tree/lab-01) | Класс Room, инкапсуляция, каталог из пяти номеров |
| [ЛР 2](https://github.com/ghostiki/mitso-oop-hotel/tree/lab-02) | Наследование и полиморфизм |
| [ЛР 3](https://github.com/ghostiki/mitso-oop-hotel/tree/lab-03) | Интерфейс репозитория и форма добавления |
| [ЛР 4](https://github.com/ghostiki/mitso-oop-hotel/tree/lab-04) | Умные указатели, RAII и загрузка данных |
| [ЛР 5](https://github.com/ghostiki/mitso-oop-hotel/tree/lab-05) | Шаблоны, concepts и поиск |
| [ЛР 6](https://github.com/ghostiki/mitso-oop-hotel/tree/lab-06) | Исключения и обработка ошибок |
| [ЛР 7](https://github.com/ghostiki/mitso-oop-hotel/tree/lab-07) | HTTP-сервер и клиент API |
| [ЛР 8](https://github.com/ghostiki/mitso-oop-hotel/tree/lab-08) | Создание и частичное обновление записей |
| [ЛР 9](https://github.com/ghostiki/mitso-oop-hotel/tree/lab-09) | Политика бронирования и состояние React |
| [ЛР 10](https://github.com/ghostiki/mitso-oop-hotel/tree/lab-10) | SOLID, фабрика, стратегия и композиция |
| [ЛР 11](https://github.com/ghostiki/mitso-oop-hotel/tree/lab-11) | GoogleTest, Vitest и мутационная проверка |
| [ЛР 12](https://github.com/ghostiki/mitso-oop-hotel/tree/lab-12) | Сборка, деморежим и итоговое приложение |

## Два режима запуска

Локально React обращается через Vite к серверу C++20 с cpp-httplib и nlohmann/json. Данные расположены в памяти процесса. Запуск с `--demo` создаёт пять номеров и двух гостей. Без флага каталог пуст.

На сайте работает тот же клиент и отдельная реализация API на JavaScript в Cloudflare Workers. Durable Objects хранит изолированный каталог каждого браузера. Случайный ключ каталога сохраняется в localStorage. При очистке данных сайта откроется новый каталог. Используйте вымышленные данные. Демоверсия ограничена 100 записями каждого типа.

## Локальная сборка в Windows

Требуются Git, GCC с поддержкой C++20, CMake 3.24+, Ninja, Node.js 22.12, 24 или 26 и npm. Архивы зависимостей C++ включены в проект. Для установки пакетов клиента нужен интернет.

```powershell
git clone https://github.com/ghostiki/mitso-oop-hotel.git
Set-Location mitso-oop-hotel
cmake -S server -B server/build-ninja -G Ninja
cmake --build server/build-ninja
.\server\build-ninja\hotel.exe --demo
```

Во втором терминале откройте корневую папку проекта.

```powershell
npm.cmd --prefix client ci
npm.cmd --prefix client run dev -- --host 127.0.0.1 --port 5173 --strictPort
```

Откройте http://127.0.0.1:5173. Vite направляет запросы с префиксом /api на порт 8080.

## Проверки

```powershell
ctest --test-dir server/build-ninja --output-on-failure
npm.cmd --prefix client test
npm.cmd --prefix client run build
```

Дополнительные проверки используют Python 3 и запускаются из корня при свободном порте 8080.

```powershell
python server/tests/http_smoke.py
python server/tests/mutation_check.py
```

[Архитектура](docs/review.md) · [Проверка тестов](docs/testing.md) · [Демонстрационный сценарий](docs/scenario.md)

Фотографии интерьеров — Unsplash. [№ 101](https://images.unsplash.com/photo-1611892440504-42a792e24d32) · [№ 102](https://images.unsplash.com/photo-1566665797739-1674de7a421a) · [№ 201](https://images.unsplash.com/photo-1582719478250-c89cae4dc85b) · [№ 202](https://images.unsplash.com/photo-1618773928121-c32242e63f39) · [№ 301](https://images.unsplash.com/photo-1590490360182-c33d57733427)

