export class ApiError extends Error {
  constructor(public readonly status: number, public readonly code: string,
    message: string, public readonly fields: Record<string, unknown> = {}) {
    super(message);
    this.name = 'ApiError';
  }
}

function isRecord(value: unknown): value is Record<string, unknown> {
  return typeof value === 'object' && value !== null && !Array.isArray(value);
}

export class ApiClient {
  #base: string;
  #request: typeof fetch;
  constructor(base = '', request: typeof fetch = (...args) => globalThis.fetch(...args)) {
    this.#base = base;
    this.#request = request;
  }

  async get<T>(path: string, signal?: AbortSignal): Promise<T> {
    const response = await this.#request(this.#base + path, { signal });
    if (!response.ok) {
      const body: unknown = await response.json().catch(() => null);
      const messages: Record<number, string> = {
        400: 'Проверьте данные', 404: 'Ресурс не найден',
        409: 'Данные конфликтуют с существующей записью', 500: 'Ошибка сервера',
      };
      const fallback = messages[response.status] || 'Запрос не выполнен';
      throw new ApiError(response.status,
        isRecord(body) && typeof body.code === 'string' ? body.code : 'http_error',
        isRecord(body) && typeof body.message === 'string' ? body.message : fallback,
        isRecord(body) && isRecord(body.fields) ? body.fields : {});
    }
    return response.json();
  }
}
export const api = new ApiClient();
