import { kindLabel, type Room } from '../types';

export function RoomCard({ room }: { room: Room }) {
  return <article>
    <p>{kindLabel(room.kind)} · {room.id}</p>
    <h2>{room.name}</h2>
    <p>{room.amenity} · до {room.capacity} гостей</p>
    <p>{room.price} BYN за ночь</p>
  </article>;
}
