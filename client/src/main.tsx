import { createRoot } from 'react-dom/client';
import { RoomCard } from './components/RoomCard';
import { rooms } from './rooms';
import './style.css';

createRoot(document.getElementById('root')!).render(
  <main><h1>Номера гостиницы</h1><section className="catalog">
    {rooms.map(room => <RoomCard key={room.id} room={room} />)}
  </section></main>,
);
