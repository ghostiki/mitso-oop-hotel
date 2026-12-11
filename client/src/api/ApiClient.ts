export class ApiClient {
  #base: string;
  #request: typeof fetch;
  constructor(base = '', request: typeof fetch = (...args) => globalThis.fetch(...args)) {
    this.#base = base;
    this.#request = request;
  }

  async get<T>(path: string, signal?: AbortSignal): Promise<T> {
    const response = await this.#request(this.#base + path, { signal });
    if (!response.ok) throw new Error('Не удалось загрузить данные');
    return response.json();
  }
}
export const api = new ApiClient();
