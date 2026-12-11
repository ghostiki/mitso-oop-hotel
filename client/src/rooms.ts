import type { Room } from './types';
export const rooms: Room[] = [
  {
    "id": "101",
    "name": "Утренний двор",
    "capacity": 1,
    "price": 75,
    "kind": "standard",
    "amenity": "Односпальная кровать"
  },
  {
    "id": "102",
    "name": "Садовый",
    "capacity": 2,
    "price": 120,
    "kind": "comfort",
    "amenity": "Балкон"
  },
  {
    "id": "201",
    "name": "Терраса",
    "capacity": 2,
    "price": 160,
    "kind": "suite",
    "amenity": "Гостиная"
  }
];
