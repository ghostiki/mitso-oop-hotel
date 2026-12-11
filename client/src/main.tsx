import { createRoot } from 'react-dom/client';
import { RoomCard } from './components/RoomCard';
import { RoomForm, type RoomDraft } from './components/RoomForm';
import { useState } from 'react';
import { useFetch } from './useFetch';
import type { Room } from './types';
import './style.css';

function App() {
  const { rooms: catalog, setRooms: setCatalog, pending, error } = useFetch<Room>('/rooms.json');
  const [query, setQuery] = useState('');
  const visible = catalog.filter(room => room.name.toLowerCase().includes(query.trim().toLowerCase()))
    .sort((left, right) => left.name.localeCompare(right.name, 'ru') || left.id.localeCompare(right.id));
  function save(draft: RoomDraft) {
    if (catalog.some(room => room.id === draft.id)) throw new Error('Код номера уже существует');
    const amenity = { standard: 'Односпальная кровать', comfort: 'Балкон', suite: 'Гостиная' }[draft.kind];
    setCatalog(previous => [...previous, { ...draft, amenity }]);
  }
  return <main><h1>Номера гостиницы</h1>{pending && <p role="status">Загрузка…</p>}{error && <p role="alert">{error}</p>}<label className="search">Поиск по названию<input value={query} onChange={event => setQuery(event.target.value)} /></label><section className="catalog">
    {visible.map(room => <RoomCard key={room.id} room={room} />)}
  </section><RoomForm save={save} /></main>;
}

createRoot(document.getElementById('root')!).render(<App />);
