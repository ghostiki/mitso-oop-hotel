import { DurableObject } from 'cloudflare:workers';

const amenities = new Map([
  ['standard', 'Односпальная кровать'], ['comfort', 'Балкон'], ['suite', 'Гостиная'],
]);

function initialData() {
  const rooms = [
    ['101', 'Утренний двор', 'standard', 1, 75],
    ['102', 'Садовый', 'comfort', 2, 120],
    ['201', 'Терраса', 'suite', 2, 160],
    ['202', 'Семейный', 'comfort', 4, 195],
    ['301', 'Панорама', 'suite', 4, 280],
  ].map(([id, name, kind, capacity, price]) => ({ id, name, kind, capacity, price, amenity: amenities.get(kind) }));
  return { rooms, guests: [{ id: 'G1', name: 'Анна Романова' }, { id: 'G2', name: 'Максим Орлов' }], bookings: [] };
}

function error(status, message, fields = {}) {
  const code = { 400: 'validation', 404: 'not_found', 409: 'conflict' }[status];
  return Response.json({ code, message, fields }, { status });
}

function validDate(value) {
  if (typeof value !== 'string' || !/^\d{4}-\d{2}-\d{2}$/.test(value) || value.startsWith('0000')) return false;
  const date = new Date(value);
  return Number.isFinite(date.getTime()) && date.toISOString().slice(0, 10) === value;
}

function apply(data, method, path, body) {
  const match = /^\/api\/(rooms|guests|bookings)(?:\/([a-zA-Z0-9-]+))?(\/cancel)?$/.exec(path);
  const missing = () => error(404, 'Запись не найдена');
  if (!match) return missing();
  const [, resource, id, cancel] = match;
  const rows = data[resource];
  const row = rows.find(item => item.id === id);
  if (id && !row) return missing();
  if (cancel) {
    if (method !== 'POST' || resource !== 'bookings') return missing();
    if (row.cancelled) return error(409, 'Бронь уже отменена');
    row.cancelled = true;
    return Response.json(row);
  }
  if (method === 'GET') return Response.json(row ?? rows);
  if (method === 'DELETE' && resource === 'rooms' && row) {
    if (data.bookings.some(b => b.roomId === id && !b.cancelled))
      return error(409, 'У номера есть активные бронирования');
    data.rooms = rows.filter(item => item.id !== id);
    return new Response(null, { status: 204 });
  }
  const create = method === 'POST' && !id;
  if (!create && !(method === 'PATCH' && row && resource !== 'bookings')) return missing();
  if (!body || typeof body !== 'object' || Array.isArray(body)) return error(400, 'Ожидается объект JSON');
  if (create && rows.length >= 100) return error(409, 'Достигнут лимит демонстрационного каталога');
  let value;
  if (resource === 'bookings') {
    const { guestId, roomId, arrival, departure } = body;
    if (!data.guests.some(g => g.id === guestId) || !data.rooms.some(r => r.id === roomId)) return missing();
    if (!validDate(arrival) || !validDate(departure) || arrival >= departure)
      return error(400, 'Проверьте даты заезда и выезда');
    if (rows.some(b => !b.cancelled && b.roomId === roomId && arrival < b.departure && b.arrival < departure))
      return error(409, 'Номер уже забронирован на выбранные даты');
    value = { id: 'B' + (rows.length + 1), guestId, roomId, arrival, departure, cancelled: false };
  } else {
    const fields = {};
    const item = { ...row, ...body };
    if (typeof item.id !== 'string' || !/^[a-zA-Z0-9-]{1,32}$/.test(item.id)) fields.id = 'Проверьте код';
    if (row && 'id' in body) fields.id = 'Код нельзя изменить';
    if (typeof item.name !== 'string' || !item.name.trim() || item.name.length > 100) fields.name = 'Укажите имя до 100 символов';
    value = { id: item.id, name: item.name };
    if (resource === 'rooms') {
      const { capacity, price, kind } = item;
      if (!amenities.has(kind)) fields.kind = 'Выберите категорию';
      if (!Number.isInteger(capacity) || capacity < 1 || capacity > 8) fields.capacity = 'От 1 до 8 гостей';
      if (!Number.isInteger(price) || price < 1 || price > 10000) fields.price = 'От 1 до 10 000 BYN';
      Object.assign(value, { capacity, price, kind, amenity: amenities.get(kind) });
    }
    if (Object.keys(fields).length) return error(400, 'Проверьте поля', fields);
    value.name = value.name.trim();
    if (create && rows.some(item => item.id === value.id))
      return error(409, resource === 'rooms' ? 'Код номера уже существует' : 'Код гостя уже существует');
  }
  if (row) {
    Object.assign(row, value);
    return Response.json(row);
  }
  rows.push(value);
  return Response.json(value, { status: 201, headers: { Location: path + '/' + value.id } });
}

export class Hotel extends DurableObject {
  async fetch(request) {
    const { method } = request;
    const path = new URL(request.url).pathname;
    let body;
    if (method === 'POST' || method === 'PATCH') {
      const text = await request.text();
      if (text.length > 4096) return error(400, 'Слишком большой запрос');
      try { body = JSON.parse(text || '{}'); }
      catch { return error(400, 'Некорректный JSON'); }
    }
    // Read, validate and write in one synchronous transaction per demo.
    const storage = this.ctx.storage;
    return storage.transactionSync(() => {
      const data = storage.kv.get('catalog') ?? initialData();
      const response = apply(data, method, path, body);
      if (method !== 'GET' && response.ok) storage.kv.put('catalog', data);
      return response;
    });
  }
}

export default {
  async fetch(request, env) {
    const key = request.headers.get('X-Hotel-Demo');
    if (!key || !/^[a-f0-9-]{36}$/.test(key)) return error(400, 'Откройте демо в браузере');
    return env.HOTELS.getByName(key).fetch(request);
  },
};
