import { useState, type FormEvent } from 'react';
import { ApiError } from '../api/ApiClient';
import type { Booking, BookingDraft, Guest, Room } from '../types';

type Props = {
  rooms: readonly Room[]; guests: readonly Guest[]; bookings: readonly Booking[];
  pending: boolean; save: (draft: BookingDraft) => Promise<void>;
};

export function BookingForm({ rooms, guests, bookings, pending, save }: Props) {
  const [arrival, setArrival] = useState('');
  const [departure, setDeparture] = useState('');
  const [message, setMessage] = useState('');
  const available = rooms.filter(room => !bookings.some(booking =>
    !booking.cancelled && booking.roomId === room.id && arrival < departure &&
    arrival < booking.departure && booking.arrival < departure));
  async function submit(event: FormEvent<HTMLFormElement>) {
    event.preventDefault();
    const values = new FormData(event.currentTarget);
    setMessage('');
    if (arrival >= departure) {
      setMessage('Выезд должен быть позже заезда');
      return;
    }
    try {
      await save({ roomId: String(values.get('roomId')), guestId: String(values.get('guestId')), arrival, departure });
    } catch (error) {
      if (error instanceof ApiError && error.status === 409) setMessage(error.message);
      else setMessage(error instanceof Error ? error.message : 'Не удалось создать бронь');
    }
  }

  return <form onSubmit={submit} aria-label="Забронировать номер">
    <h2>Забронировать номер</h2>
    <div className="fields">
      <label>Заезд<input type="date" required value={arrival} onChange={event => setArrival(event.target.value)} /></label>
      <label>Выезд<input type="date" required value={departure} onChange={event => setDeparture(event.target.value)} /></label>
      <label>Номер<select name="roomId" required>{available.map(room =>
        <option key={room.id} value={room.id}>{room.id} · {room.name}</option>)}</select></label>
      <label>Гость<select name="guestId" required>{guests.map(guest =>
        <option key={guest.id} value={guest.id}>{guest.name}</option>)}</select></label>
    </div>
    {!available.length && <p>Нет свободных номеров на выбранные даты.</p>}
    {message && <p role="alert">{message}</p>}
    <button disabled={pending || !available.length || !guests.length}>{pending ? 'Обработка…' : 'Забронировать'}</button>
  </form>;
}
