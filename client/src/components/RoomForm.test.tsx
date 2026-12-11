import { cleanup, fireEvent, render, screen, waitFor } from '@testing-library/react';
import { afterEach, expect, it, vi } from 'vitest';
import { ApiError } from '../api/ApiClient';
import { RoomForm } from './RoomForm';

afterEach(cleanup);

function fill() {
  fireEvent.change(screen.getByLabelText('Код номера'), { target: { value: '101' } });
  fireEvent.change(screen.getByLabelText('Название'), { target: { value: 'Липовая' } });
  fireEvent.change(screen.getByLabelText('Вместимость'), { target: { value: '2' } });
  fireEvent.change(screen.getByLabelText('Цена за ночь'), { target: { value: '95' } });
}
function submit() { fireEvent.click(screen.getByRole('button', { name: 'Добавить' })); }

it('blocks incomplete data', () => {
  const save = vi.fn();
  render(<RoomForm save={save} />);
  submit();
  expect(screen.getByText('Укажите название')).toBeTruthy();
  expect(save).not.toHaveBeenCalled();
});
it('sends typed data and resets after success', async () => {
  const save = vi.fn().mockResolvedValue(undefined);
  render(<RoomForm save={save} />);
  fill();
  submit();
  expect(save).toHaveBeenCalledWith({ id: '101', name: 'Липовая', capacity: 2, price: 95, kind: 'standard' });
  await waitFor(() => expect(screen.queryByDisplayValue('Липовая')).toBeNull());
});
it('puts the server validation error under the field', async () => {
  const save = vi.fn().mockRejectedValue(new ApiError(400, 'validation', 'Проверьте поля', { capacity: 'Ошибка вместимости' }));
  render(<RoomForm save={save} />);
  fill();
  submit();
  expect(await screen.findByText('Ошибка вместимости')).toBeTruthy();
});
