-- Migration 005: Align existing DB (created from course.sql) with current code expectations
-- This migration is idempotent and safe to run multiple times. It performs schema updates and adds helper checks.
-- Run in pgAdmin or psql: paste and execute the whole file in a SQL query window.

BEGIN;

-- 1) Playlists: rename owner_id -> owner_user_id, title -> name; add is_default, created_at, and unique partial index
DO $$
BEGIN
  IF EXISTS (SELECT 1 FROM information_schema.columns WHERE table_name='playlists' AND column_name='owner_id') THEN
    ALTER TABLE playlists RENAME COLUMN owner_id TO owner_user_id;
  END IF;
  IF EXISTS (SELECT 1 FROM information_schema.columns WHERE table_name='playlists' AND column_name='title') THEN
    ALTER TABLE playlists RENAME COLUMN title TO name;
  END IF;
END$$;

ALTER TABLE playlists ADD COLUMN IF NOT EXISTS is_default BOOLEAN NOT NULL DEFAULT FALSE;
ALTER TABLE playlists ADD COLUMN IF NOT EXISTS created_at TIMESTAMP WITH TIME ZONE DEFAULT now();

DO $$ BEGIN
  IF NOT EXISTS (SELECT 1 FROM pg_indexes WHERE tablename='playlists' AND indexname='playlists_owner_default_idx') THEN
    CREATE UNIQUE INDEX playlists_owner_default_idx ON playlists(owner_user_id) WHERE is_default;
  END IF;
END$$;

-- 2) playlist_tracks: ensure added_at exists and set default for position
ALTER TABLE playlist_tracks ADD COLUMN IF NOT EXISTS added_at TIMESTAMP WITH TIME ZONE DEFAULT now();
DO $$ BEGIN
  IF EXISTS (SELECT 1 FROM information_schema.columns WHERE table_name='playlist_tracks' AND column_name='position') THEN
    ALTER TABLE playlist_tracks ALTER COLUMN position SET DEFAULT 0;
  END IF;
END$$;

-- 3) Albums: ensure description and created_at exist; update FK to use ON DELETE CASCADE and optionally set NOT NULL if safe
ALTER TABLE albums ADD COLUMN IF NOT EXISTS description TEXT;
ALTER TABLE albums ADD COLUMN IF NOT EXISTS created_at TIMESTAMP WITH TIME ZONE DEFAULT now();

-- Replace existing foreign key on albums.artist_id to have ON DELETE CASCADE (safe but we drop+recreate constraint)
DO $$
DECLARE fk text;
BEGIN
  SELECT tc.constraint_name INTO fk
  FROM information_schema.table_constraints tc
  JOIN information_schema.key_column_usage kcu ON tc.constraint_name = kcu.constraint_name
  WHERE tc.table_name = 'albums' AND tc.constraint_type = 'FOREIGN KEY' AND kcu.column_name = 'artist_id'
  LIMIT 1;
  IF fk IS NOT NULL THEN
    EXECUTE format('ALTER TABLE albums DROP CONSTRAINT %I', fk);
  END IF;
  -- add new constraint if not exists
  IF NOT EXISTS (
    SELECT 1 FROM information_schema.table_constraints tc
    JOIN information_schema.key_column_usage kcu ON tc.constraint_name = kcu.constraint_name
    WHERE tc.table_name='albums' AND tc.constraint_type='FOREIGN KEY' AND kcu.column_name='artist_id'
  ) THEN
    ALTER TABLE albums ADD CONSTRAINT fk_albums_artist FOREIGN KEY (artist_id) REFERENCES artists(artist_id) ON DELETE CASCADE;
  END IF;
END$$;

-- Only set NOT NULL on albums.artist_id when there are no NULL values
DO $$
DECLARE nulls INT;
BEGIN
  SELECT COUNT(*) INTO nulls FROM albums WHERE artist_id IS NULL;
  IF nulls = 0 THEN
    ALTER TABLE albums ALTER COLUMN artist_id SET NOT NULL;
  ELSE
    RAISE NOTICE 'albums.artist_id has % rows with NULL; NOT setting NOT NULL constraint. Consider fixing records before applying NOT NULL.', nulls;
  END IF;
END$$;

-- 4) Ensure album_tracks link table exists and has defaults consistent with code expectations
CREATE TABLE IF NOT EXISTS album_tracks (
  album_id INTEGER NOT NULL REFERENCES albums(album_id) ON DELETE CASCADE,
  track_id INTEGER NOT NULL REFERENCES tracks(track_id) ON DELETE CASCADE,
  track_number INTEGER NOT NULL DEFAULT 0,
  PRIMARY KEY (album_id, track_id)
);

-- 5) Ensure tracks.album_id column exists and FK is present (should already be in course.sql)
ALTER TABLE tracks ADD COLUMN IF NOT EXISTS album_id INTEGER;
DO $$
BEGIN
  IF EXISTS (SELECT 1 FROM information_schema.columns WHERE table_name='tracks' AND column_name='album_id') THEN
    -- ensure FK to albums exists; drop existing and recreate with ON DELETE SET NULL
    DECLARE fk2 text;
    BEGIN
      SELECT tc.constraint_name INTO fk2
      FROM information_schema.table_constraints tc
      JOIN information_schema.key_column_usage kcu ON tc.constraint_name = kcu.constraint_name
      WHERE tc.table_name = 'tracks' AND tc.constraint_type = 'FOREIGN KEY' AND kcu.column_name = 'album_id'
      LIMIT 1;
      IF fk2 IS NOT NULL THEN
        EXECUTE format('ALTER TABLE tracks DROP CONSTRAINT %I', fk2);
      END IF;
      IF NOT EXISTS (
        SELECT 1 FROM information_schema.table_constraints tc
        JOIN information_schema.key_column_usage kcu ON tc.constraint_name = kcu.constraint_name
        WHERE tc.table_name='tracks' AND tc.constraint_type='FOREIGN KEY' AND kcu.column_name='album_id'
      ) THEN
        ALTER TABLE tracks ADD CONSTRAINT fk_tracks_album FOREIGN KEY (album_id) REFERENCES albums(album_id) ON DELETE SET NULL;
      END IF;
    END;
  END IF;
END$$;

-- 6) Create default 'Favorites' playlist for users who lack one
INSERT INTO playlists (owner_user_id, name, is_default, created_at)
SELECT u.user_id, 'Favorites', TRUE, now()
FROM users u
WHERE NOT EXISTS (SELECT 1 FROM playlists p WHERE p.owner_user_id = u.user_id AND p.is_default = TRUE);

-- 7) Minor compatibility: keep older columns (is_public) if present but add helper view/indexes if needed
-- (No destructive changes to data are performed by this migration. Review notices in output.)

-- 8) Quick verification queries (run after migration to confirm)
-- SELECT table_name, column_name FROM information_schema.columns WHERE table_name IN ('playlists','playlist_tracks','albums','album_tracks','tracks');
-- SELECT * FROM playlists WHERE is_default = TRUE LIMIT 5;
-- SELECT * FROM albums LIMIT 5;

COMMIT;

-- If any step warns about NULLs or data problems, fix the data before re-running the parts that set NOT NULL constraints.
-- Manual steps you may want to run in pgAdmin (examples):
-- 1) To find albums without an artist: SELECT * FROM albums WHERE artist_id IS NULL;
-- 2) To assign missing artist_id values, inspect and update rows accordingly, or remove orphan albums.
-- 3) If you prefer to rename columns manually in pgAdmin GUI, use the UI to rename owner_id -> owner_user_id and title -> name in playlists table.

-- End of migration 005
