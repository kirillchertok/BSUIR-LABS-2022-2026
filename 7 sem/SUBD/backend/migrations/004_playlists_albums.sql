-- Migration 004: playlists, playlist_tracks, albums, album_tracks
BEGIN;

-- playlists table
CREATE TABLE IF NOT EXISTS playlists (
  playlist_id SERIAL PRIMARY KEY,
  owner_user_id INTEGER NOT NULL REFERENCES users(user_id) ON DELETE CASCADE,
  name TEXT NOT NULL,
  is_default BOOLEAN NOT NULL DEFAULT FALSE,
  created_at TIMESTAMP WITH TIME ZONE DEFAULT now()
);

CREATE UNIQUE INDEX IF NOT EXISTS playlists_owner_default_idx ON playlists(owner_user_id) WHERE is_default;

-- playlist_tracks link table
CREATE TABLE IF NOT EXISTS playlist_tracks (
  playlist_id INTEGER NOT NULL REFERENCES playlists(playlist_id) ON DELETE CASCADE,
  track_id INTEGER NOT NULL REFERENCES tracks(track_id) ON DELETE CASCADE,
  position INTEGER NOT NULL DEFAULT 0,
  added_at TIMESTAMP WITH TIME ZONE DEFAULT now(),
  PRIMARY KEY (playlist_id, track_id)
);

-- albums table
CREATE TABLE IF NOT EXISTS albums (
  album_id SERIAL PRIMARY KEY,
  artist_id INTEGER NOT NULL REFERENCES artists(artist_id) ON DELETE CASCADE,
  title TEXT NOT NULL,
  description TEXT,
  release_date DATE,
  created_at TIMESTAMP WITH TIME ZONE DEFAULT now()
);

-- album_tracks link table (album owns the tracks; tracks.album_id will also be set)
CREATE TABLE IF NOT EXISTS album_tracks (
  album_id INTEGER NOT NULL REFERENCES albums(album_id) ON DELETE CASCADE,
  track_id INTEGER NOT NULL REFERENCES tracks(track_id) ON DELETE CASCADE,
  track_number INTEGER NOT NULL DEFAULT 0,
  PRIMARY KEY (album_id, track_id)
);

-- add nullable album_id to tracks
ALTER TABLE tracks
  ADD COLUMN IF NOT EXISTS album_id INTEGER REFERENCES albums(album_id) ON DELETE SET NULL;

-- For existing users, create a default "Favorites" playlist if they don't have one
INSERT INTO playlists (owner_user_id, name, is_default)
SELECT u.user_id, 'Favorites', TRUE
FROM users u
WHERE NOT EXISTS (
  SELECT 1 FROM playlists p WHERE p.owner_user_id = u.user_id AND p.is_default = TRUE
);

COMMIT;
