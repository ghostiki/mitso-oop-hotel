import { useEffect, useState } from 'react';
import { api } from './api/ApiClient';
import type { Room } from './types';

export function useRooms() {
  const [rooms, setRooms] = useState<Room[]>([]);
  const [pending, setPending] = useState(true);
  const [error, setError] = useState('');
  useEffect(() => {
    const controller = new AbortController();
    api.get<Room[]>('/rooms.json', controller.signal).then(setRooms).catch(reason => {
      if (!controller.signal.aborted) setError(reason.message);
    }).finally(() => {
      if (!controller.signal.aborted) setPending(false);
    });
    return () => controller.abort();
  }, []);
  return { rooms, setRooms, pending, error };
}
