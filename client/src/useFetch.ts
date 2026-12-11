import { useEffect, useState } from 'react';
import { api } from './api/ApiClient';

export function useFetch<T>(path: string) {
  const [rooms, setRooms] = useState<T[]>([]);
  const [pending, setPending] = useState(true);
  const [error, setError] = useState('');
  useEffect(() => {
    const controller = new AbortController();
    api.get<T[]>(path, controller.signal).then(setRooms).catch(reason => {
      if (!controller.signal.aborted) setError(reason.message);
    }).finally(() => {
      if (!controller.signal.aborted) setPending(false);
    });
    return () => controller.abort();
  }, [path]);
  return { rooms, setRooms, pending, error };
}
