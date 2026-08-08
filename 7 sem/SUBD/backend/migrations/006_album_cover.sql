-- Migration 006: add album cover image columns
BEGIN;

ALTER TABLE albums ADD COLUMN IF NOT EXISTS cover_image BYTEA;
ALTER TABLE albums ADD COLUMN IF NOT EXISTS cover_mime VARCHAR(100);

COMMIT;