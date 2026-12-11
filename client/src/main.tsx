import { createRoot } from 'react-dom/client';
import rooms from './rooms.json';
import './style.css';

createRoot(document.getElementById('root')!).render(
  <main><h1>Номера гостиницы</h1><section className="catalog">
    {rooms.map(room => <article key={room.id}><h2>{room.id} · {room.name}</h2>
      <p>Гостей: {room.capacity}</p><p>{room.price} BYN за ночь</p></article>)}
  </section></main>,
);
