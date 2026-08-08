# Music Streaming MVP
React + Express + PostgreSQL (TypeScript)

---

## 1. Purpose

Build a local MVP music streaming application that demonstrates:
- User authentication
- Music playback
- Listening tracking
- Automatic token rewards (database-driven)
- Playlists
- Test-only subscriptions

Blockchain logic, real payments, and production deployment are explicitly out of scope.

---

## 2. Tech Stack

### Frontend
- React
- TypeScript
- Vite
- React Router
- Axios
- HTML5 Audio API

### Backend
- Node.js
- Express.js
- TypeScript
- PostgreSQL
- pg
- bcrypt
- jsonwebtoken
- multer
- dotenv
- cors

---

## 3. Repository Structure

music-mvp/
├── PROJECT_PLAN.md
├── backend/
│ ├── src/
│ │ ├── app.ts
│ │ ├── server.ts
│ │ ├── db.ts
│ │ ├── routes/
│ │ ├── controllers/
│ │ ├── middleware/
│ │ ├── services/
│ │ └── types/
│ └── tsconfig.json
│
└── frontend/
├── src/
│ ├── api/
│ ├── pages/
│ ├── components/
│ ├── hooks/
│ ├── context/
│ └── types/
└── tsconfig.json

---

## 4. Architecture Overview

[ React (localhost:5173) ]
|
| REST API (JWT)
v
[ Express (localhost:3000) ]
|
v
[ PostgreSQL ]

- Stateless backend
- JWT-based authentication
- All token rewards handled by DB triggers

---

## 5. Authentication

### Requirements
- Email + password login
- JWT access token
- No refresh tokens (MVP simplification)

### Backend Endpoints

#### POST /auth/register
Input:
- email
- password
- display_name

Logic:
- Hash password
- Insert into users
- Create token_accounts row

#### POST /auth/login
Input:
- email
- password

Output:
- JWT token

---

## 6. Authorization

- JWT middleware required for protected routes
- req.user contains:
  - user_id
  - email

Roles exist in DB but are not actively enforced in MVP.

---

## 7. User Profile

### Features
- View own profile
- Edit profile data

### Endpoints

#### GET /users/me
Returns:
- user info
- profile info
- token balance

#### PUT /users/me
Editable fields:
- display_name
- bio
- country
- birthdate

---

## 8. Artists

### Features
- Browse artists
- View artist page
- Follow artist

### Endpoints

- GET /artists
- GET /artists/:artistId
- POST /artists/:artistId/follow

---

## 9. Tracks & Audio

### Features
- Browse tracks
- Filter by artist
- Stream audio
- Only public tracks are visible

### Endpoints

- GET /tracks
- GET /tracks?artist_id=
- GET /tracks/:trackId/audio

Audio is streamed from the `track_audio` table.

---

## 10. Listening & Rewards

### Core Rule
Listening rewards are granted automatically by PostgreSQL triggers.

### Backend Responsibility
- Insert listen record
- Do NOT calculate rewards manually

### Endpoint

#### POST /listens
Input:
- track_id
- duration_listened
- completed (boolean)

Result:
- tokens are awarded automatically
- balance is updated in DB

---

## 11. Token System (Read Only)

### Features
- View balance
- View transaction history

### Endpoints

- GET /tokens/balance
- GET /tokens/transactions

No manual token changes allowed.

---

## 12. Playlists

### Features
- Create playlists
- Add/remove tracks
- Public or private playlists

### Endpoints

- POST /playlists
- GET /playlists/:id
- POST /playlists/:id/tracks
- DELETE /playlists/:id/tracks/:trackId

---

## 13. Subscriptions (Test Only)

### Rules
- No real payments
- Fake card data
- Just store subscription state

### Endpoints

#### POST /subscriptions
Input:
- plan
- fake_card_number
- fake_expiry

Action:
- Insert into subscriptions
- status = active

#### GET /subscriptions/me

---

## 14. Frontend Pages

/login
/register
/home
/artists
/artists/:id
/tracks
/playlists
/playlists/:id
/profile
/subscription

---

## 15. Frontend Components

- AuthForm
- ArtistCard
- TrackCard
- AudioPlayer
- PlaylistEditor
- TokenBalance
- SubscriptionForm

---

## 16. Development Order

1. Backend project setup (TypeScript + Express)
2. Database connection
3. Auth (register/login)
4. Track listing
5. Audio streaming
6. Listening logic
7. Token balance UI
8. Playlists
9. Subscriptions (mock)

---

## 17. Environment Variables

### Backend
DATABASE_URL=
JWT_SECRET=
PORT=3000

### Frontend
VITE_API_URL=http://localhost:3000

---

## 18. MVP Boundaries

### Included
- Core streaming
- Token rewards
- Playlists
- Test subscriptions

### Excluded
- Real payments
- Blockchain execution
- Admin panel
- Automated tests

---

## 19. MVP Success Criteria

- App runs locally
- User can listen to music
- Tokens are awarded
- Balance updates correctly
- No critical crashes