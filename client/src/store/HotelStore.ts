import { api, type ApiClient } from '../api/ApiClient';
import type { RoomDraft } from '../components/RoomForm';
import type { Booking, BookingDraft, Guest, Room } from '../types';

type State = Readonly<{
  rooms: readonly Room[]; guests: readonly Guest[]; bookings: readonly Booking[];
  loading: boolean; pending: boolean; error: string;
}>;

export class HotelStore {
  #state: State = { rooms: [], guests: [], bookings: [], loading: true, pending: false, error: '' };
  #listeners = new Set<() => void>();
  #load = 0;
  constructor(private readonly client: ApiClient = api) {}
  snapshot = () => this.#state;
  subscribe = (listener: () => void) => {
    this.#listeners.add(listener);
    return () => { this.#listeners.delete(listener); };
  };
  #set(change: Partial<State>) {
    this.#state = { ...this.#state, ...change };
    this.#listeners.forEach(listener => listener());
  }
  async load() {
    const version = ++this.#load;
    this.#set({ loading: true, error: '' });
    try {
      const [rooms, guests, bookings] = await Promise.all([
        this.client.get<Room[]>('/api/rooms'),
        this.client.get<Guest[]>('/api/guests'),
        this.client.get<Booking[]>('/api/bookings'),
      ]);
      if (version === this.#load) this.#set({ rooms, guests, bookings, loading: false });
    } catch (error) {
      if (version === this.#load) this.#set({
        loading: false, error: error instanceof Error ? error.message : 'Не удалось загрузить данные',
      });
    }
  }
  async saveRoom(draft: RoomDraft) {
    const room = await this.client.create<Room>('/api/rooms', draft);
    this.#set({ rooms: [...this.#state.rooms, room] });
  }
  async saveGuest(draft: Guest) {
    const guest = await this.client.create<Guest>('/api/guests', draft);
    this.#set({ guests: [...this.#state.guests, guest] });
  }
  async reserve(draft: BookingDraft) {
    if (this.#state.pending) return;
    this.#set({ pending: true });
    try {
      const booking = await this.client.create<Booking>('/api/bookings', draft);
      this.#set({ bookings: [...this.#state.bookings, booking] });
    } finally {
      this.#set({ pending: false });
    }
  }
  async cancel(id: string) {
    if (this.#state.pending) return;
    this.#set({ pending: true });
    try {
      const booking = await this.client.create<Booking>('/api/bookings/' + encodeURIComponent(id) + '/cancel', {});
      this.#set({ bookings: this.#state.bookings.map(value => value.id === id ? booking : value) });
    } finally {
      this.#set({ pending: false });
    }
  }
}

export const store = new HotelStore();
