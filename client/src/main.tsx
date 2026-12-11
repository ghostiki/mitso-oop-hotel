import { useState } from 'react';
import { createRoot } from 'react-dom/client';
import { RoomCard } from './components/RoomCard';
import { RoomForm, type RoomDraft } from './components/RoomForm';
import { rooms } from './rooms';
import './style.css';

function App() {
  const [catalog, setCatalog] = useState(rooms);
  function save(draft: RoomDraft) {
    if (catalog.some(room => room.id === draft.id)) throw new Error('Код номера уже существует');
    const amenity = { standard: 'Односпальная кровать', comfort: 'Балкон', suite: 'Гостиная' }[draft.kind];
    setCatalog(previous => [...previous, { ...draft, amenity }]);
  }
  return <main><h1>Номера гостиницы</h1><section className="catalog">
    {catalog.map(room => <RoomCard key={room.id} room={room} />)}
  </section><RoomForm save={save} /></main>;
}

createRoot(document.getElementById('root')!).render(<App />);
