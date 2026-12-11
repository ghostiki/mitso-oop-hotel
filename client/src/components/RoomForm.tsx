import { useState, type FormEvent } from 'react';
import { ApiError } from '../api/ApiClient';
import { kindLabel, type RoomKind } from '../types';

export type RoomDraft = { id: string; name: string; kind: RoomKind; capacity: number; price: number };
export type FieldErrors = Partial<Record<keyof RoomDraft, string>>;

export function RoomForm({ save }: { save: (room: RoomDraft) => void | Promise<void> }) {
  const [kind, setKind] = useState<RoomKind>('standard');
  const [errors, setErrors] = useState<FieldErrors>({});
  const [sending, setSending] = useState(false);
  const [message, setMessage] = useState('');
  async function submit(event: FormEvent<HTMLFormElement>) {
    event.preventDefault();
    if (sending) return;
    const form = event.currentTarget;
    const values = new FormData(form);
    const draft = { id: String(values.get('id')).trim(), name: String(values.get('name')).trim(),
      kind, capacity: Number(values.get('capacity')), price: Number(values.get('price')) };
    const next: FieldErrors = {};
    if (!/^[a-zA-Z0-9-]+$/.test(draft.id)) next.id = 'Укажите код из букв, цифр или дефисов';
    if (!draft.name) next.name = 'Укажите название';
    if (!Number.isInteger(draft.capacity) || draft.capacity < 1 || draft.capacity > 8) next.capacity = 'Введите целое число от 1 до 8';
    if (!Number.isInteger(draft.price) || draft.price < 1 || draft.price > 10000) next.price = 'Введите целое число от 1 до 10000';
    setErrors(next);
    setMessage('');
    if (Object.keys(next).length) return;
    setSending(true);
    try {
      await save(draft);
      form.reset();
      setKind('standard');
    } catch (error) {
      if (error instanceof ApiError && error.status === 400) {
        for (const key of ['id', 'name', 'capacity', 'price', 'kind'] as const) {
          const field = error.fields[key];
          if (typeof field === 'string') next[key] = field;
        }
        setErrors({ ...next });
      }
      if (error instanceof ApiError && error.status === 409) setErrors({ id: error.message });
      else if (!Object.keys(next).length) setMessage(error instanceof Error ? error.message : 'Не удалось сохранить номер');
    } finally {
      setSending(false);
    }
  }
  return <form onSubmit={submit} noValidate aria-label="Добавить номер">
    <h2>Добавить номер</h2>
    <div className="fields">
      {([{ key: 'id', label: 'Код номера' }, { key: 'name', label: 'Название' },
        { key: 'capacity', label: 'Вместимость' }, { key: 'price', label: 'Цена за ночь' }] satisfies
        { key: keyof FieldErrors; label: string }[]).map(({ key, label }) => <label key={key}>{label}
          <input name={key} aria-invalid={Boolean(errors[key])} aria-describedby={errors[key] ? 'error-' + key : undefined} />
          {errors[key] && <small id={'error-' + key}>{errors[key]}</small>}
        </label>)}
      <label>Категория<select value={kind} onChange={event => {
        const value = event.target.value;
        if (value === 'standard' || value === 'comfort' || value === 'suite') setKind(value);
      }}>{(['standard', 'comfort', 'suite'] satisfies RoomKind[]).map(value =>
        <option value={value} key={value}>{kindLabel(value)}</option>)}</select>{errors.kind && <small>{errors.kind}</small>}</label>
    </div>
    {message && <p role="alert">{message}</p>}
    <button disabled={sending}>{sending ? 'Сохранение…' : 'Добавить'}</button>
  </form>;
}
