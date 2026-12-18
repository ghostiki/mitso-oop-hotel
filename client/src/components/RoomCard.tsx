import { kindLabel, type Room } from '../types';

const photos = new Map([
  ['101', '/rooms/1611892440504-42a792e24d32.jpg'],
  ['102', '/rooms/1566665797739-1674de7a421a.jpg'],
  ['201', '/rooms/1582719478250-c89cae4dc85b.jpg'],
  ['202', '/rooms/1618773928121-c32242e63f39.jpg'],
  ['301', '/rooms/1590490360182-c33d57733427.jpg'],
]);

export function RoomCard({ room, onBook }: { room: Room; onBook: (id: string) => void }) {
  const capacity = room.capacity === 1 ? '1 гость' : room.capacity + (room.capacity < 5 ? ' гостя' : ' гостей');
  return <article>
    <div className="photo">
      {photos.has(room.id) && <img alt="" src={photos.get(room.id)} />}
      <span>№ {room.id}</span>
    </div>
    <div className="info">
      <small>{kindLabel(room.kind)}</small>
      <h2>{room.name}</h2>
      <p>{capacity} · {room.amenity}</p>
      <footer><span><b>{room.price} BYN</b> / ночь</span>
        <button className="outline" onClick={() => onBook(room.id)}>Забронировать</button>
      </footer>
    </div>
  </article>;
}
