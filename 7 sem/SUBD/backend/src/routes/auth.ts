import { Router } from 'express';
import bcrypt from 'bcrypt';
import jwt from 'jsonwebtoken';
import pool from '../db';

const router = Router();
const JWT_SECRET = process.env.JWT_SECRET || 'change_me';

router.post('/register', async (req, res) => {
  const { email, password, display_name } = req.body;
  if (!email || !password) return res.status(400).json({ error: 'email and password required' });
  try {
    const exists = await pool.query('SELECT user_id FROM users WHERE email = $1', [email]);
    if (exists.rowCount > 0) return res.status(409).json({ error: 'email already in use' });
    const password_hash = await bcrypt.hash(password, 10);
    const result = await pool.query(`INSERT INTO users (email, password_hash, display_name, created_at) VALUES ($1,$2,$3,now()) RETURNING user_id, email, display_name`, [email, password_hash, display_name || null]);
    const user = result.rows[0];
    await pool.query('INSERT INTO token_accounts (user_id, balance, updated_at) VALUES ($1,0,now()) ON CONFLICT (user_id) DO NOTHING', [user.user_id]);
    // create default playlist for user
    try {
      await pool.query("INSERT INTO playlists (owner_user_id, name, is_default, created_at) SELECT $1, 'Favorites', TRUE, now() WHERE NOT EXISTS (SELECT 1 FROM playlists p WHERE p.owner_user_id = $1 AND p.is_default = TRUE)", [user.user_id]);
    } catch (e) { console.warn('failed to create default playlist', e); }
    // assign default role 'listener' if available
    try {
      const rrole = await pool.query("SELECT role_id FROM roles WHERE name = 'listener' LIMIT 1");
      if (rrole.rowCount > 0) {
        await pool.query('INSERT INTO user_roles (user_id, role_id) VALUES ($1,$2) ON CONFLICT DO NOTHING', [user.user_id, rrole.rows[0].role_id]);
      }
    } catch (e) { console.warn('failed to assign default role', e); }
    const token = jwt.sign({ user_id: user.user_id, email: user.email }, JWT_SECRET, { expiresIn: '7d' });
    res.json({ token, user });
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

router.post('/login', async (req, res) => {
  const { email, password } = req.body;
  if (!email || !password) return res.status(400).json({ error: 'email and password required' });
  try {
    const result = await pool.query('SELECT user_id, email, password_hash, display_name FROM users WHERE email = $1', [email]);
    if (result.rowCount === 0) return res.status(401).json({ error: 'invalid_credentials' });
    const user = result.rows[0];
    const ok = await bcrypt.compare(password, user.password_hash);
    if (!ok) return res.status(401).json({ error: 'invalid_credentials' });
    const token = jwt.sign({ user_id: user.user_id, email: user.email }, JWT_SECRET, { expiresIn: '7d' });
    res.json({ token, user: { user_id: user.user_id, email: user.email, display_name: user.display_name } });
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

export default router;