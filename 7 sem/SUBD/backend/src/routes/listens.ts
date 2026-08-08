import { Router } from 'express';
import jwtAuth from '../middleware/jwtAuth';
import pool from '../db';

const router = Router();

router.post('/', jwtAuth, async (req, res) => {
  const user = (req as any).user;
  const { track_id, duration_listened, completed } = req.body;
  if (!track_id || duration_listened === undefined) return res.status(400).json({ error: 'track_id and duration_listened required' });
  try {
    const result = await pool.query('INSERT INTO listens (user_id, track_id, device_id, started_at, duration_listened, completed) VALUES ($1,$2,NULL,now(),$3,$4) RETURNING listen_id', [user.user_id, track_id, duration_listened, completed || false]);
    res.json({ listen_id: result.rows[0].listen_id });
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

export default router;