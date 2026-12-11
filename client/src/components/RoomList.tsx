import type { ReactNode } from 'react';
import { RoomCard } from './RoomCard';

function Root({ children }: { children: ReactNode }) {
  return <section aria-label="Номера">{children}</section>;
}
function Grid({ children }: { children: ReactNode }) {
  return <div className="catalog">{children}</div>;
}
function Empty({ children }: { children: ReactNode }) {
  return <p role="status">{children}</p>;
}
export const RoomList = Object.assign(Root, { Grid, Item: RoomCard, Empty });
