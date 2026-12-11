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

export type Guest = { id: string; name: string };
export type BookingDraft = { roomId: string; guestId: string; arrival: string; departure: string };
export type Booking = BookingDraft & { id: string; cancelled: boolean };
