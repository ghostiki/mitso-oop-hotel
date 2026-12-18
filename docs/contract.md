# Контракт HTTP API

JSON, UTF-8. Ошибки содержат `code`, `message` и при наличии `fields` (поле → сообщение). Статусы приложения — 400, 404, 409 и 500.

| Метод и путь | Тело запроса | Успех |
| --- | --- | --- |
| GET /api/rooms | — | 200, массив номеров |
| GET /api/rooms/{id} | — | 200, номер |
| POST /api/rooms | id, name, kind, capacity, price | 201, номер, Location |
| PATCH /api/rooms/{id} | изменяемые поля из POST, кроме id | 200, номер |
| DELETE /api/rooms/{id} | — | 204, 404 или 409 при активной брони |
| GET /api/guests | — | 200, массив гостей |
| GET /api/guests/{id} | — | 200, гость |
| POST /api/guests | id, name | 201, гость, Location |
| PATCH /api/guests/{id} | name | 200, гость |
| GET /api/bookings | — | 200, массив броней |
| GET /api/bookings/{id} | — | 200, бронь |
| POST /api/bookings | roomId, guestId, arrival, departure | 201, бронь, Location |
| POST /api/bookings/{id}/cancel | — | 200, отменённая бронь |

`kind` принимает `standard`, `comfort`, `suite`. `capacity` — целое от 1 до 8. `price` — целое от 1 до 10 000 BYN за ночь. Номер в ответе дополнительно содержит `amenity`. Дубликат идентификатора возвращает 409. Локальные данные хранятся в памяти процесса сервера. В онлайн-версии клиент передаёт заголовок X-Hotel-Demo со случайным UUID каталога.

Бронь дополнительно содержит `id` и `cancelled`. Даты принимаются в формате YYYY-MM-DD. День выезда свободен для нового заезда. Пересечение двух активных броней одного номера и повторная отмена возвращают 409.

