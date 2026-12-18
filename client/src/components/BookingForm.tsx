import { useState, type FormEvent } from 'react';
import type { Booking, BookingDraft, Guest, Room } from '../types';

type Props = {
  initialRoom?: string;
  rooms: readonly Room[]; guests: readonly Guest[]; bookings: readonly Booking[];
  pending: boolean; save: (draft: BookingDraft) => Promise<void>;
};

export function BookingForm({ initialRoom, rooms, guests, bookings, pending, save }: Props) {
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
      setMessage(error instanceof Error ? error.message : 'Не удалось создать бронь');
    }
  }

  return <form onSubmit={submit} aria-label="Забронировать номер">
    <h2>Забронировать номер</h2>
    <div className="fields">
      <label>Заезд<input type="date" required value={arrival} onChange={event => setArrival(event.target.value)} /></label>
      <label>Выезд<input type="date" required value={departure} onChange={event => setDeparture(event.target.value)} /></label>
      <label>Номер<select defaultValue={initialRoom} name="roomId" required>{available.map(room =>
        <option key={room.id} value={room.id}>{room.id} · {room.name}</option>)}</select></label>
      <label>Гость<select name="guestId" required>{guests.map(guest =>
        <option key={guest.id} value={guest.id}>{guest.name}</option>)}</select></label>
    </div>
    {!rooms.length ? <p>Сначала добавьте номер.</p> : !available.length && <p>Нет свободных номеров на выбранные даты.</p>}
    {!guests.length && <p>Сначала добавьте гостя.</p>}
    {message && <p role="alert">{message}</p>}
    <button disabled={pending || !available.length || !guests.length}>{pending ? 'Обработка…' : 'Забронировать'}</button>
  </form>;
}

