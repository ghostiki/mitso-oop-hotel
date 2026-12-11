import { createRoot } from 'react-dom/client';
import { RoomCard } from './components/RoomCard';
import { RoomForm, type RoomDraft } from './components/RoomForm';
import { useRooms } from './useRooms';
import './style.css';

function App() {
  const { rooms: catalog, setRooms: setCatalog, pending, error } = useRooms();
  function save(draft: RoomDraft) {
    if (catalog.some(room => room.id === draft.id)) throw new Error('Код номера уже существует');
    const amenity = { standard: 'Односпальная кровать', comfort: 'Балкон', suite: 'Гостиная' }[draft.kind];
    setCatalog(previous => [...previous, { ...draft, amenity }]);
  }
  return <main><h1>Номера гостиницы</h1>{pending && <p role="status">Загрузка…</p>}{error && <p role="alert">{error}</p>}<section className="catalog">
    {catalog.map(room => <RoomCard key={room.id} room={room} />)}
  </section><RoomForm save={save} /></main>;
}

createRoot(document.getElementById('root')!).render(<App />);
