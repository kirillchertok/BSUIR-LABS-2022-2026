import { Router } from 'express';
import jwtAuth from '../middleware/jwtAuth';
import pool from '../db';

const router = Router();

async function isAdmin(userId: number) {
  const r = await pool.query("SELECT 1 FROM user_roles ur JOIN roles r ON ur.role_id = r.role_id WHERE ur.user_id = $1 AND (r.name ILIKE 'admin' OR r.name ILIKE 'administrator') LIMIT 1", [userId]);
  return r.rowCount > 0;
}

// Middleware to enforce admin
async function requireAdmin(req: any, res: any, next: any) {
  try {
    const user = req.user as any;
    if (!user) return res.status(401).json({ error: 'Unauthorized' });
    const ok = await isAdmin(user.user_id);
    if (!ok) return res.status(403).json({ error: 'forbidden' });
    next();
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
}

// GET /admin/audit?limit=100
router.get('/audit', jwtAuth, requireAdmin, async (req, res) => {
  const limit = Math.min(1000, Number(req.query.limit) || 200);
  try {
    const r = await pool.query('SELECT audit_id, user_id, action, target_type, target_id, description, created_at FROM audit_logs ORDER BY created_at DESC LIMIT $1', [limit]);
    res.json({ logs: r.rows });
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

// GET /admin/users?limit=200
router.get('/users', jwtAuth, requireAdmin, async (req, res) => {
  const limit = Math.min(1000, Number(req.query.limit) || 200);
  const offset = Number(req.query.offset) || 0;
  try {
    const r = await pool.query(`SELECT u.user_id, u.email, u.display_name, u.is_active, u.created_at, COALESCE(array_agg(r.name) FILTER (WHERE r.name IS NOT NULL), '{}') AS roles
      FROM users u LEFT JOIN user_roles ur ON u.user_id = ur.user_id LEFT JOIN roles r ON ur.role_id = r.role_id
      GROUP BY u.user_id ORDER BY u.created_at DESC LIMIT $1 OFFSET $2`, [limit, offset]);
    res.json({ users: r.rows });
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

// POST /admin/users/:id/ban  body: { ban: true | false }
router.post('/users/:id/ban', jwtAuth, requireAdmin, async (req: any, res: any) => {
  const targetId = Number(req.params.id);
  const ban = req.body?.ban === true;
  try {    // disallow banning admins
    const targetIsAdmin = await isAdmin(targetId);
    if (targetIsAdmin) return res.status(403).json({ error: 'cannot_modify_admin' });
    await pool.query('UPDATE users SET is_active = $1 WHERE user_id = $2', [!ban ? true : false, targetId]);
    // insert audit log
    await pool.query('INSERT INTO audit_logs (user_id, action, target_type, target_id, description, created_at) VALUES ($1,$2,$3,$4,$5,now())', [req.user.user_id, ban ? 'admin_ban_user' : 'admin_unban_user', 'user', targetId, JSON.stringify({ by: req.user.user_id, ban })]);
    res.json({ success: true });
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

// POST /admin/users/:id/role  body: { role: 'admin' }
router.post('/users/:id/role', jwtAuth, requireAdmin, async (req: any, res: any) => {
  const targetId = Number(req.params.id);
  const roleName = (req.body?.role || '').toString();
  if (!roleName) return res.status(400).json({ error: 'role_required' });
  try {
    // disallow changing roles of admins
    const targetIsAdmin = await isAdmin(targetId);
    if (targetIsAdmin) return res.status(403).json({ error: 'cannot_modify_admin' });
    
    // find role id
    const rr = await pool.query('SELECT role_id FROM roles WHERE name ILIKE $1 LIMIT 1', [roleName]);
    if (rr.rowCount === 0) return res.status(404).json({ error: 'role_not_found' });
    const roleId = rr.rows[0].role_id;
    // replace roles: remove all roles and add specified
    await pool.query('DELETE FROM user_roles WHERE user_id = $1', [targetId]);
    await pool.query('INSERT INTO user_roles (user_id, role_id) VALUES ($1,$2)', [targetId, roleId]);
    // audit
    await pool.query('INSERT INTO audit_logs (user_id, action, target_type, target_id, description, created_at) VALUES ($1,$2,$3,$4,$5,now())', [req.user.user_id, 'admin_set_role', 'user', targetId, JSON.stringify({ by: req.user.user_id, role: roleName })]);
    res.json({ success: true });
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

export default router;
