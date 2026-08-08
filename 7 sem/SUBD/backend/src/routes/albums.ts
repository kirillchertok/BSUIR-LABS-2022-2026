import { Router } from 'express';
import jwtAuth from '../middleware/jwtAuth';
import pool from '../db';
import multer from 'multer';
import crypto from 'crypto';

const upload = multer({ storage: multer.memoryStorage() });
const router = Router();

// GET /albums?artist_id=&q=
router.get('/', async (req, res) => {
  const { artist_id, q } = req.query;
  try {
    // include has_cover boolean to allow frontend to show cover images when present
    if (artist_id) {
      const r = await pool.query('SELECT album_id, artist_id, title, description, release_date, created_at, (cover_image IS NOT NULL) AS has_cover FROM albums WHERE artist_id = $1 ORDER BY created_at DESC', [artist_id]);
      return res.json(r.rows);
    }
    if (q) {
      const term = `%${String(q)}%`;
      const r = await pool.query('SELECT album_id, artist_id, title, description, release_date, created_at, (cover_image IS NOT NULL) AS has_cover FROM albums WHERE title ILIKE $1 ORDER BY created_at DESC', [term]);
      return res.json(r.rows);
    }
    const r = await pool.query('SELECT album_id, artist_id, title, description, release_date, created_at, (cover_image IS NOT NULL) AS has_cover FROM albums ORDER BY created_at DESC');
    res.json(r.rows);
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

// GET /albums/:id
router.get('/:id', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  try {
    const a = await pool.query('SELECT album_id, artist_id, title, description, release_date, created_at, (cover_image IS NOT NULL) AS has_cover FROM albums WHERE album_id = $1', [id]);
    if (a.rowCount === 0) return res.status(404).json({ error: 'not_found' });
    const tracks = await pool.query('SELECT t.track_id, t.title, t.duration_seconds, t.genre, t.is_public, t.created_at, ar.name AS artist_name, at.track_number FROM album_tracks at JOIN tracks t ON at.track_id = t.track_id LEFT JOIN artists ar ON t.artist_id = ar.artist_id WHERE at.album_id = $1 ORDER BY at.track_number ASC, t.created_at ASC', [id]);
    res.json({ album: a.rows[0], tracks: tracks.rows });
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

// Create album (artist only) and upload tracks + optional cover image
router.post('/', jwtAuth, upload.fields([{ name: 'tracks' }, { name: 'cover', maxCount: 1 }]), async (req: any, res: any) => {
  const user = req.user;
  const { title, description, release_date } = req.body;
  if (!title) return res.status(400).json({ error: 'title required' });
  try {
    const roleRes = await pool.query("SELECT r.name FROM roles r JOIN user_roles ur ON ur.role_id = r.role_id WHERE ur.user_id = $1", [user.user_id]);
    const roleNames = roleRes.rows.map((r: any) => r.name);
    if (!roleNames.includes('artist')) return res.status(403).json({ error: 'forbidden' });
    const artRes = await pool.query('SELECT artist_id FROM artists WHERE user_id = $1 LIMIT 1', [user.user_id]);
    let artist_id: number;
    if (artRes.rowCount === 0) {
      const uRes = await pool.query('SELECT display_name, email FROM users WHERE user_id = $1', [user.user_id]);
      const name = uRes.rows[0].display_name || uRes.rows[0].email;
      const ins = await pool.query('INSERT INTO artists (user_id, name, bio, created_at) VALUES ($1,$2,$3,now()) RETURNING artist_id', [user.user_id, name, null]);
      artist_id = ins.rows[0].artist_id;
    } else {
      artist_id = artRes.rows[0].artist_id;
    }

    const insAlb = await pool.query('INSERT INTO albums (artist_id, title, description, release_date, created_at) VALUES ($1,$2,$3,$4,now()) RETURNING album_id, artist_id, title, description, release_date', [artist_id, title, description || null, release_date || null]);
    const album = insAlb.rows[0];

    // handle cover image if provided
    if (req.files && req.files.cover && req.files.cover.length > 0) {
      const c = req.files.cover[0];
      const buf: Buffer = c.buffer;
      const mime = c.mimetype || 'application/octet-stream';
      await pool.query('UPDATE albums SET cover_image = $1, cover_mime = $2 WHERE album_id = $3', [buf, mime, album.album_id]);
      album.has_cover = true;
    }

    // files in req.files.tracks: may include multiple tracks; optional metadata in req.body.tracks_meta (JSON array in same order)
    if (req.files && Array.isArray(req.files.tracks) && req.files.tracks.length > 0) {
      const metas = req.body.tracks_meta ? JSON.parse(req.body.tracks_meta) : [];
      let trackNumber = 1;
      for (let i = 0; i < req.files.tracks.length; i++) {
        const f = req.files.tracks[i];
        const meta = metas[i] || {};
        const ttitle = (meta.title) || (f.originalname && f.originalname.replace(/\.[^/.]+$/, '')) || `Track ${trackNumber}`;
        const duration_seconds = (meta.duration_seconds !== undefined && meta.duration_seconds !== null && meta.duration_seconds !== '') ? parseInt(meta.duration_seconds, 10) : null;
        if (duration_seconds === null || Number.isNaN(duration_seconds)) {
          return res.status(400).json({ error: `duration_seconds required for track ${ttitle}` });
        }
        const genre = meta.genre || null;
        const is_public = (meta.is_public === false) ? false : true;
        const insTr = await pool.query('INSERT INTO tracks (album_id, artist_id, title, duration_seconds, genre, is_public, created_at) VALUES ($1,$2,$3,$4,$5,$6,now()) RETURNING track_id, title, duration_seconds, genre, artist_id', [album.album_id, artist_id, ttitle, duration_seconds, genre, is_public]);
        const track = insTr.rows[0];
        const buf: Buffer = f.buffer;
        const mime = f.mimetype || 'application/octet-stream';
        const size = buf.length;
        const checksum = crypto.createHash('sha256').update(buf).digest('hex');
        await pool.query('INSERT INTO track_audio (track_id, audio_data, mime_type, size_bytes, checksum, uploaded_at) VALUES ($1,$2,$3,$4,$5,now())', [track.track_id, buf, mime, size, checksum]);
        await pool.query('INSERT INTO album_tracks (album_id, track_id, track_number) VALUES ($1,$2,$3)', [album.album_id, track.track_id, trackNumber]);
        trackNumber++;
      }
    }

    res.json({ album });
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

// Add one or more tracks to existing album (artist only and must own album)
router.post('/:id/tracks', jwtAuth, upload.array('tracks'), async (req: any, res: any) => {
  const user = req.user;
  const albumId = parseInt(req.params.id, 10);
  try {
    const a = await pool.query('SELECT album_id, artist_id FROM albums WHERE album_id = $1', [albumId]);
    if (a.rowCount === 0) return res.status(404).json({ error: 'not_found' });
    const album = a.rows[0];
    const artRes = await pool.query('SELECT artist_id FROM artists WHERE user_id = $1 LIMIT 1', [user.user_id]);
    if (artRes.rowCount === 0 || artRes.rows[0].artist_id !== album.artist_id) return res.status(403).json({ error: 'forbidden' });

    if (!req.files || !Array.isArray(req.files) || req.files.length === 0) return res.status(400).json({ error: 'track files required' });
    const metas = req.body.tracks_meta ? JSON.parse(req.body.tracks_meta) : [];
    const posR = await pool.query('SELECT COALESCE(MAX(track_number),0) AS maxtrack FROM album_tracks WHERE album_id = $1', [albumId]);
    let trackNumber = posR.rows[0].maxtrack || 0;
    const created: any[] = [];
    for (let i = 0; i < req.files.length; i++) {
      const f = req.files[i];
      const meta = metas[i] || {};
      const ttitle = meta.title || (f.originalname && f.originalname.replace(/\.[^/.]+$/, '')) || `Track ${trackNumber + 1}`;
      const duration_seconds = (meta.duration_seconds !== undefined && meta.duration_seconds !== null && meta.duration_seconds !== '') ? parseInt(meta.duration_seconds, 10) : null;
      if (duration_seconds === null || Number.isNaN(duration_seconds)) {
        return res.status(400).json({ error: `duration_seconds required for track ${ttitle}` });
      }
      const genre = meta.genre || null;
      const is_public = (meta.is_public === false) ? false : true;
      const insTr = await pool.query('INSERT INTO tracks (album_id, artist_id, title, duration_seconds, genre, is_public, created_at) VALUES ($1,$2,$3,$4,$5,$6,now()) RETURNING track_id, title', [albumId, album.artist_id, ttitle, duration_seconds, genre, is_public]);
      const track = insTr.rows[0];
      const buf: Buffer = f.buffer;
      const mime = f.mimetype || 'application/octet-stream';
      const size = buf.length;
      const checksum = crypto.createHash('sha256').update(buf).digest('hex');
      await pool.query('INSERT INTO track_audio (track_id, audio_data, mime_type, size_bytes, checksum, uploaded_at) VALUES ($1,$2,$3,$4,$5,now())', [track.track_id, buf, mime, size, checksum]);
      trackNumber++;
      await pool.query('INSERT INTO album_tracks (album_id, track_id, track_number) VALUES ($1,$2,$3)', [albumId, track.track_id, trackNumber]);
      created.push(track);
    }
    res.json({ created });
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

// GET album cover
router.get('/:id/cover', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  try {
    const r = await pool.query('SELECT cover_image, cover_mime FROM albums WHERE album_id = $1', [id]);
    if (r.rowCount === 0) return res.status(404).json({ error: 'not_found' });
    const row = r.rows[0];
    if (!row.cover_image) return res.status(404).json({ error: 'not_found' });
    const buffer: Buffer = row.cover_image;
    const mime = row.cover_mime || 'image/png';
    res.setHeader('Content-Type', mime);
    res.setHeader('Content-Length', buffer.length);
    res.send(buffer);
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

export default router;
