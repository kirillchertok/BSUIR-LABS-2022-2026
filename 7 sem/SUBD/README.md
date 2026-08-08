# Music Streaming MVP (scaffold)

Минимальный каркас проекта для Music Streaming MVP.

Структура создана по `PROJECT_PLAN.md`:

- `backend/` — TypeScript + Express, содержит миграции
- `frontend/` — Vite + React + TypeScript

Как запустить (локально):

1. Открыть терминал и перейти в `backend`:

   - npm install
   - cp .env.example .env (установить DATABASE_URL)
   - npm run dev

2. В другом терминале — `frontend`:
   - npm install
   - npm run dev

Я добавил начальные файлы и миграцию `001_init.sql` (скопировал `course.sql`). Следующий шаг — создать backend-скелет и миграции.
