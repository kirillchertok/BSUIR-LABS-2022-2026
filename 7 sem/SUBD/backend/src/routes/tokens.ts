import { Router } from 'express';
import jwtAuth from '../middleware/jwtAuth';
import pool from '../db';

const router = Router();

router.get('/balance', jwtAuth, async (req, res) => {
  const user = (req as any).user;
  try {
    const result = await pool.query('SELECT COALESCE(balance,0) AS balance FROM token_accounts WHERE user_id = $1', [user.user_id]);
    res.json({ balance: result.rows[0] ? result.rows[0].balance : '0' });
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

router.get('/transactions', jwtAuth, async (req, res) => {
  const user = (req as any).user;
  try {
    const acctRes = await pool.query('SELECT account_id FROM token_accounts WHERE user_id = $1', [user.user_id]);
    if (acctRes.rowCount === 0) return res.json({ transactions: [] });
    const acctId = acctRes.rows[0].account_id;
    const txRes = await pool.query('SELECT tx_id, amount, type, status, description, created_at FROM token_transactions WHERE account_id = $1 ORDER BY created_at DESC LIMIT 100', [acctId]);
    res.json({ transactions: txRes.rows });
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

export default router;