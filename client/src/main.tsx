import { useEffect, useState, useSyncExternalStore, type FormEvent } from 'react';
import { createRoot } from 'react-dom/client';
import { RoomList } from './components/RoomList';
import { RoomForm } from './components/RoomForm';
import { BookingForm } from './components/BookingForm';
import { ErrorBoundary } from './components/ErrorBoundary';
import { store } from './store/HotelStore';
import './style.css';

function App() {
  const state = useSyncExternalStore(store.subscribe, store.snapshot);
  const [query, setQuery] = useState('');
  const [message, setMessage] = useState('');
  useEffect(() => { void store.load(); }, []);
  const visible = state.rooms.filter(room => room.name.toLowerCase().includes(query.trim().toLowerCase()))
    .sort((left, right) => left.name.localeCompare(right.name, 'ru') || left.id.localeCompare(right.id));

  async function addGuest(event: FormEvent<HTMLFormElement>) {
    event.preventDefault();
    const form = event.currentTarget;
    const values = new FormData(form);
    setMessage('');
    try {
      await store.saveGuest({ id: String(values.get('guestId')).trim(), name: String(values.get('guestName')).trim() });
      form.reset();
    } catch (error) {
      setMessage(error instanceof Error ? error.message : 'Не удалось добавить гостя');
    }
  }

  async function cancel(id: string) {
    setMessage('');
    try { await store.cancel(id); }
    catch (error) { setMessage(error instanceof Error ? error.message : 'Не удалось отменить бронь'); }
  }

  return <main>
    <header><h1>Гостиница</h1></header>
    {state.loading ? <p role="status">Загрузка…</p> : state.error
      ? <div role="alert">{state.error} <button onClick={() => store.load()}>Повторить</button></div>
      : <>
        <label className="search">Поиск по названию<input value={query} onChange={event => setQuery(event.target.value)} /></label>
        <RoomList>
          {visible.length ? <RoomList.Grid>{visible.map(room =>
            <RoomList.Item key={room.id} room={room} />)}</RoomList.Grid>
            : <RoomList.Empty>{state.rooms.length ? 'По этому запросу ничего не найдено.' : 'Каталог пуст. Добавьте первый номер.'}</RoomList.Empty>}
        </RoomList>
        <div className="forms">
          <RoomForm save={draft => store.saveRoom(draft)} />
          <form onSubmit={addGuest}>
            <h2>Добавить гостя</h2>
            <div className="fields"><label>Код гостя<input name="guestId" required /></label>
            <label>Имя гостя<input name="guestName" required /></label></div>
            <button>Добавить гостя</button>
          </form>
          <BookingForm {...state} save={draft => store.reserve(draft)} />
        </div>
        {message && <p role="alert">{message}</p>}
        <section className="bookings">
          <h2>Бронирования</h2>
          {state.bookings.length ? <ul>{state.bookings.map(booking => <li key={booking.id}>
            <span>{booking.id} · № {booking.roomId} · {state.guests.find(guest => guest.id === booking.guestId)?.name}
              {' · '}{booking.arrival} — {booking.departure}</span>
            {booking.cancelled ? <span>Отменена</span>
              : <button disabled={state.pending} onClick={() => cancel(booking.id)}>Отменить</button>}
          </li>)}</ul> : <p>Пока нет бронирований. Выберите номер, гостя и даты в форме выше.</p>}
        </section>
      </>}
  </main>;
}

createRoot(document.getElementById('root')!).render(<ErrorBoundary><App /></ErrorBoundary>);
