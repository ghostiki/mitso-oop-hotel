export type RoomKind = 'standard' | 'comfort' | 'suite';
export type Room = { id: string; name: string; capacity: number; price: number } & (
  | { kind: 'standard'; amenity: string }
  | { kind: 'comfort'; amenity: string }
  | { kind: 'suite'; amenity: string }
);

export function kindLabel(kind: RoomKind): string {
  switch (kind) {
    case 'standard': return 'Стандарт';
    case 'comfort': return 'Комфорт';
    case 'suite': return 'Люкс';
  }
}
