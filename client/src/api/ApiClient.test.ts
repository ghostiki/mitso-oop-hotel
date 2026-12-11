import { describe, expect, it, vi } from 'vitest';
import { ApiClient } from './ApiClient';

describe('ApiClient', () => {
  it('sends JSON and returns the DTO', async () => {
    const request = vi.fn<typeof fetch>().mockResolvedValue(new Response('{"id":"101"}', { status: 201 }));
    const client = new ApiClient('/backend', request);
    await expect(client.create('/api/rooms', { id: '101' })).resolves.toEqual({ id: '101' });
    expect(request).toHaveBeenCalledWith('/backend/api/rooms', {
      method: 'POST', headers: { 'Content-Type': 'application/json' }, body: '{"id":"101"}',
    });
  });
  it('preserves details from a field error', async () => {
    const request = vi.fn<typeof fetch>().mockResolvedValue(new Response(
      '{"code":"validation","message":"Проверьте поля","fields":{"name":"Обязательное поле"}}', { status: 400 },
    ));
    await expect(new ApiClient('', request).get('/api/rooms')).rejects.toMatchObject({
      status: 400, code: 'validation', fields: { name: 'Обязательное поле' },
    });
  });
  it('handles a non-JSON upstream error', async () => {
    const request = vi.fn<typeof fetch>().mockResolvedValue(new Response('offline', { status: 500 }));
    await expect(new ApiClient('', request).get('/api/rooms')).rejects.toMatchObject({
      status: 500, message: 'Ошибка сервера',
    });
  });
});
