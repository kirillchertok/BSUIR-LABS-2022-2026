import { Router } from 'express';
import jwtAuth from '../middleware/jwtAuth';
import pool from '../db';

const router = Router();

// Create a playlist (any authenticated user)
router.post('/', jwtAuth, async (req, res) => {
  const user = (req as any).user;
  const { name } = req.body;
  if (!name) return res.status(400).json({ error: 'name required' });
  try {
    const ins = await pool.query('INSERT INTO playlists (owner_user_id, name, is_default, created_at) VALUES ($1,$2,false,now()) RETURNING playlist_id, owner_user_id, name, is_default, created_at', [user.user_id, name]);
    res.json({ playlist: ins.rows[0] });
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

// Get playlist by id with tracks
router.get('/:id', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  try {
    const p = await pool.query('SELECT playlist_id, owner_user_id, name, is_default, created_at FROM playlists WHERE playlist_id = $1', [id]);
    if (p.rowCount === 0) return res.status(404).json({ error: 'not_found' });
    const tracks = await pool.query(`SELECT t.track_id, t.title, t.duration_seconds, t.genre, t.artist_id, a.name as artist_name, pt.position, pt.added_at
      FROM playlist_tracks pt JOIN tracks t ON pt.track_id = t.track_id LEFT JOIN artists a ON t.artist_id = a.artist_id
      WHERE pt.playlist_id = $1 ORDER BY pt.position ASC, pt.added_at ASC`, [id]);
    res.json({ playlist: p.rows[0], tracks: tracks.rows });
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

// Get current user's playlists
router.get('/', jwtAuth, async (req, res) => {
  const user = (req as any).user;
  try {
    const pls = await pool.query('SELECT playlist_id, owner_user_id, name, is_default, created_at FROM playlists WHERE owner_user_id = $1 ORDER BY is_default DESC, created_at DESC', [user.user_id]);
    res.json(pls.rows);
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

// Add existing track to playlist (only owner)
router.post('/:id/tracks', jwtAuth, async (req, res) => {
  const user = (req as any).user;
  const playlistId = parseInt(req.params.id, 10);
  const { track_id } = req.body;
  if (!track_id) return res.status(400).json({ error: 'track_id required' });
  try {
    const p = await pool.query('SELECT owner_user_id FROM playlists WHERE playlist_id = $1', [playlistId]);
    if (p.rowCount === 0) return res.status(404).json({ error: 'not_found' });
    if (p.rows[0].owner_user_id !== user.user_id) return res.status(403).json({ error: 'forbidden' });
    // ensure track exists
    const t = await pool.query('SELECT track_id FROM tracks WHERE track_id = $1', [track_id]);
    if (t.rowCount === 0) return res.status(404).json({ error: 'track_not_found' });
    // compute next position
    const posR = await pool.query('SELECT COALESCE(MAX(position),-1) + 1 AS nextpos FROM playlist_tracks WHERE playlist_id = $1', [playlistId]);
    const nextpos = posR.rows[0].nextpos;
    await pool.query('INSERT INTO playlist_tracks (playlist_id, track_id, position, added_at) VALUES ($1,$2,$3,now()) ON CONFLICT DO NOTHING', [playlistId, track_id, nextpos]);
    res.json({ success: true });
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

// Remove track from playlist (only owner)
router.delete('/:id/tracks/:trackId', jwtAuth, async (req, res) => {
  const user = (req as any).user;
  const playlistId = parseInt(req.params.id, 10);
  const trackId = parseInt(req.params.trackId, 10);
  try {
    const p = await pool.query('SELECT owner_user_id FROM playlists WHERE playlist_id = $1', [playlistId]);
    if (p.rowCount === 0) return res.status(404).json({ error: 'not_found' });
    if (p.rows[0].owner_user_id !== user.user_id) return res.status(403).json({ error: 'forbidden' });
    await pool.query('DELETE FROM playlist_tracks WHERE playlist_id = $1 AND track_id = $2', [playlistId, trackId]);
    res.json({ success: true });
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

export default router;