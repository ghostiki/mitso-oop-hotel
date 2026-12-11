import { expect, it, vi } from 'vitest';
import { ApiClient } from '../api/ApiClient';
import { HotelStore } from './HotelStore';

it('ignores a second submit while a reservation is pending', async () => {
  const draft = { roomId: '101', guestId: 'G1', arrival: '2027-01-10', departure: '2027-01-12' };
  const booking = { id: 'B1', cancelled: false, ...draft };
  let release: (response: Response) => void = () => { throw new Error('No request'); };
  const request = vi.fn<typeof fetch>().mockImplementation(
    () => new Promise(resolve => { release = resolve; }),
  );
  const store = new HotelStore(new ApiClient('', request));
  const pending = store.reserve(draft);
  expect(store.snapshot().pending).toBe(true);
  void store.reserve(draft);
  expect(request).toHaveBeenCalledTimes(1);
  release(new Response(JSON.stringify(booking), { status: 201 }));
  await pending;
  expect(store.snapshot().bookings).toEqual([booking]);
  expect(store.snapshot().pending).toBe(false);
});
it('exposes loading and updates subscribers on failure', async () => {
  const request = vi.fn<typeof fetch>().mockRejectedValue(new Error('offline'));
  const store = new HotelStore(new ApiClient('', request));
  const notify = vi.fn();
  const unsubscribe = store.subscribe(notify);
  const load = store.load();
  expect(store.snapshot().loading).toBe(true);
  await load;
  expect(store.snapshot()).toMatchObject({ loading: false, error: 'offline' });
  expect(notify).toHaveBeenCalledTimes(2);
  unsubscribe();
});
