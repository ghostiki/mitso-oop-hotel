import { useEffect, useRef, useState, useSyncExternalStore, type FormEvent } from 'react';
import { createRoot } from 'react-dom/client';
import { RoomList } from './components/RoomList';
import { RoomForm } from './components/RoomForm';
import { BookingForm } from './components/BookingForm';
import { ErrorBoundary } from './components/ErrorBoundary';
import { store } from './store/HotelStore';
import './style.css';

type Panel = 'room' | 'guest' | 'booking';
const tabs = ['Номера', 'Гости', 'Бронирования'];
const labels = ['Добавить номер', 'Добавить гостя', 'Новая бронь'];
const panels: Panel[] = ['room', 'guest', 'booking'];

function App() {
  const state = useSyncExternalStore(store.subscribe, store.snapshot);
  const [tab, setTab] = useState(0);
  const [panel, setPanel] = useState<Panel>();
  const [roomId, setRoomId] = useState('');
  const [query, setQuery] = useState('');
  const [category, setCategory] = useState('Все');
  const [message, setMessage] = useState('');
  const [savingGuest, setSavingGuest] = useState(false);
  const dialog = useRef<HTMLDialogElement>(null);
  useEffect(() => { void store.load(); }, []);
  const visible = state.rooms.filter(room =>
    (category === 'Все' || category === room.kind) &&
    (room.name + ' ' + room.id).toLowerCase().includes(query.trim().toLowerCase()));

  function open(type: Panel, selected = '') {
    setRoomId(selected);
    setMessage('');
    setPanel(type);
    dialog.current?.showModal();
  }
  function finish(nextTab: number) {
    dialog.current?.close();
    setTab(nextTab);
    setMessage('');
    setQuery('');
    setCategory('Все');
  }
  async function addGuest(event: FormEvent<HTMLFormElement>) {
    event.preventDefault();
    const values = new FormData(event.currentTarget);
    setSavingGuest(true);
    try {
      await store.saveGuest({ id: String(values.get('guestId')).trim(), name: String(values.get('guestName')).trim() });
      finish(1);
    } catch (error) {
      setMessage(error instanceof Error ? error.message : 'Не удалось добавить гостя');
    } finally { setSavingGuest(false); }
  }
  async function cancel(id: string) {
    setMessage('');
    try { await store.cancel(id); }
    catch (error) { setMessage(error instanceof Error ? error.message : 'Не удалось отменить бронь'); }
  }

  return <>
    <header><div className="bar">
      <strong>Сосны</strong>
      <nav>{tabs.map((name, index) => <button key={name} aria-pressed={tab === index}
        onClick={() => { setTab(index); setMessage(''); }}>{name}</button>)}</nav>
    </div></header>
    <main>
      <div className="title"><h1>{tabs[tab]}</h1>
        <button disabled={state.loading || !!state.error} onClick={() => open(panels[tab])}>＋ {labels[tab]}</button>
      </div>
      {state.loading ? <p role="status">Загрузка…</p> : state.error
        ? <div role="alert">{state.error} <button onClick={() => store.load()}>Повторить</button></div>
        : <>
          {tab === 0 && <>
            <div className="filters">
              <input type="search" aria-label="Поиск номера" placeholder="Название или номер" value={query} onChange={event => setQuery(event.target.value)} />
              <select aria-label="Категория номера" value={category} onChange={event => setCategory(event.target.value)}>
                <option value="Все">Все категории</option><option value="standard">Стандарт</option>
                <option value="comfort">Комфорт</option><option value="suite">Люкс</option>
              </select>
            </div>
            <RoomList>
              {visible.length ? <RoomList.Grid>{visible.map(room =>
                <RoomList.Item key={room.id} room={room} onBook={id => open('booking', id)} />)}</RoomList.Grid>
                : <RoomList.Empty>{state.rooms.length ? 'По этому запросу ничего не найдено.' : 'Каталог пуст. Добавьте первый номер.'}</RoomList.Empty>}
            </RoomList>
          </>}
          {tab === 1 && (state.guests.length ? <ul>{state.guests.map(guest =>
            <li key={guest.id}><b>{guest.name}</b><span>{guest.id}</span></li>)}</ul> : <p>Добавьте первого гостя.</p>)}
          {tab === 2 && (state.bookings.length ? <ul>{[...state.bookings].reverse().map(booking =>
            <li key={booking.id}>
              <b>№ {booking.roomId} · {state.guests.find(guest => guest.id === booking.guestId)?.name}</b>
              <span>{booking.arrival} — {booking.departure}</span>
              {booking.cancelled ? <span>Отменена</span>
                : <button className="outline" disabled={state.pending} onClick={() => cancel(booking.id)}>Отменить</button>}
            </li>)}</ul> : <p>Бронирований пока нет. Выберите «Новая бронь».</p>)}
          {!panel && message && <p role="alert">{message}</p>}
        </>}
    </main>
    <dialog ref={dialog} onClose={() => { setPanel(undefined); setMessage(''); }}>
      <button className="close" aria-label="Закрыть" onClick={() => dialog.current?.close()}>×</button>
      {panel === 'room' && <RoomForm save={async draft => { await store.saveRoom(draft); finish(0); }} />}
      {panel === 'guest' && <form onSubmit={addGuest}>
        <h2>Добавить гостя</h2>
        <div className="fields"><label>Код гостя<input name="guestId" required pattern="[A-Za-z0-9\-]+" /></label>
        <label>Имя гостя<input name="guestName" required /></label></div>
        <button disabled={savingGuest}>Добавить гостя</button>
      </form>}
      {panel === 'booking' && <BookingForm {...state} initialRoom={roomId}
        save={async draft => { await store.reserve(draft); finish(2); }} />}
      {panel && message && <p role="alert">{message}</p>}
    </dialog>
  </>;
}

createRoot(document.getElementById('root')!).render(<ErrorBoundary><App /></ErrorBoundary>);
