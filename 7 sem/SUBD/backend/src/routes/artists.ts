import { Router } from 'express';
import pool from '../db';
import jwt from 'jsonwebtoken';

const router = Router();
const JWT_SECRET = process.env.JWT_SECRET || 'change_me';

function tryGetUser(req: any) {
  const auth = req.headers.authorization;
  if (!auth || !auth.startsWith('Bearer ')) return null;
  const token = auth.slice(7);
  try {
    const payload = jwt.verify(token, JWT_SECRET) as any;
    return payload;
  } catch (err) {
    return null;
  }
}

// GET /artists?q=...  - public listing
router.get('/', async (req, res) => {
  const q = (req.query.q || '').toString();
  try {
    if (q.length > 0) {
      const r = await pool.query("SELECT artist_id, name, bio, created_at FROM artists WHERE name ILIKE $1 ORDER BY name LIMIT 100", [`%${q}%`]);
      return res.json(r.rows);
    }
    const r = await pool.query('SELECT artist_id, name, bio, created_at FROM artists ORDER BY created_at DESC LIMIT 200');
    res.json(r.rows);
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

// GET /artists/following - current user's followed artists
router.get('/following/list', async (req, res) => {
  const auth = req.headers.authorization;
  if (!auth || !auth.startsWith('Bearer ')) return res.status(401).json({ error: 'Unauthorized' });
  const token = auth.slice(7);
  let payload: any;
  try { payload = jwt.verify(token, JWT_SECRET) as any; } catch (e) { return res.status(401).json({ error: 'Invalid token' }); }
  const userId = payload.user_id;
  try {
    const r = await pool.query('SELECT a.artist_id, a.name, a.bio FROM follows f JOIN artists a ON f.artist_id = a.artist_id WHERE f.follower_id = $1 ORDER BY f.created_at DESC', [userId]);
    res.json(r.rows);
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

// GET /artists/:id - artist page with albums and tracks
router.get('/:id', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  try {
    const ar = await pool.query('SELECT artist_id, name, bio, created_at FROM artists WHERE artist_id = $1', [id]);
    if (ar.rowCount === 0) return res.status(404).json({ error: 'not_found' });
    const artist = ar.rows[0];

    const albums = (await pool.query('SELECT album_id, title, description, release_date, (cover_image IS NOT NULL) AS has_cover FROM albums WHERE artist_id = $1 ORDER BY created_at DESC', [id])).rows;

    const tracks = (await pool.query('SELECT t.track_id, t.title, t.duration_seconds, t.genre, t.is_public, t.created_at FROM tracks t WHERE t.artist_id = $1 ORDER BY t.created_at DESC', [id])).rows;

    // determine if current user follows this artist
    const user = tryGetUser(req as any);
    let is_followed = false;
    if (user) {
      const f = await pool.query('SELECT 1 FROM follows WHERE follower_id = $1 AND artist_id = $2', [user.user_id, id]);
      is_followed = f.rowCount > 0;
    }

    res.json({ artist, albums, tracks, is_followed });
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

// POST /artists/:id/follow
router.post('/:id/follow', async (req, res) => {
  const auth = req.headers.authorization;
  if (!auth || !auth.startsWith('Bearer ')) return res.status(401).json({ error: 'Unauthorized' });
  const token = auth.slice(7);
  let payload: any;
  try { payload = jwt.verify(token, JWT_SECRET) as any; } catch (e) { return res.status(401).json({ error: 'Invalid token' }); }
  const userId = payload.user_id;
  const artistId = parseInt(req.params.id, 10);
  try {
    const ar = await pool.query('SELECT artist_id FROM artists WHERE artist_id = $1', [artistId]);
    if (ar.rowCount === 0) return res.status(404).json({ error: 'artist_not_found' });
    await pool.query('INSERT INTO follows (follower_id, artist_id, created_at) VALUES ($1,$2,now()) ON CONFLICT DO NOTHING', [userId, artistId]);
    res.json({ success: true });
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

// DELETE /artists/:id/follow
router.delete('/:id/follow', async (req, res) => {
  const auth = req.headers.authorization;
  if (!auth || !auth.startsWith('Bearer ')) return res.status(401).json({ error: 'Unauthorized' });
  const token = auth.slice(7);
  let payload: any;
  try { payload = jwt.verify(token, JWT_SECRET) as any; } catch (e) { return res.status(401).json({ error: 'Invalid token' }); }
  const userId = payload.user_id;
  const artistId = parseInt(req.params.id, 10);
  try {
    await pool.query('DELETE FROM follows WHERE follower_id = $1 AND artist_id = $2', [userId, artistId]);
    res.json({ success: true });
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

export default router;