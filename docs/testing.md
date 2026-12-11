# ЛР 11. Проверка тестов

Сервер проверяется через GoogleTest и CTest, клиент через Vitest, jsdom и Testing Library. Юнит-тесты используют заданные даты и подставной fetch.

| Проверка | Мутация | Тест, который обнаруживает изменение |
| --- | --- | --- |
| C++ | В условии пересечения интервалов `&&` заменён на `\|\|` | BookingServiceTest.AcceptsAdjacentAndDifferentRoom |
| TypeScript | Пропущен ранний выход из reserve при pending | ignores a second submit while a reservation is pending |

Скрипт server/tests/mutation_check.py проверяет падение выбранных тестов и восстанавливает файлы в finally. После восстановления оба полных набора должны проходить.
