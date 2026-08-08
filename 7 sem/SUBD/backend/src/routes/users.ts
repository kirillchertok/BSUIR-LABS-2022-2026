import { Router } from 'express';
import jwtAuth from '../middleware/jwtAuth';
import pool from '../db';

const router = Router();

router.get('/me', jwtAuth, async (req, res) => {
  const user = (req as any).user;
  try {
    const userRes = await pool.query('SELECT user_id, email, display_name, wallet_address, is_active, created_at FROM users WHERE user_id = $1', [user.user_id]);
    if (userRes.rowCount === 0) return res.status(404).json({ error: 'not_found' });
    const profileRes = await pool.query("SELECT profile_id, bio, country, to_char(birthdate, 'YYYY-MM-DD') AS birthdate FROM profiles WHERE user_id = $1", [user.user_id]);
    const balanceRes = await pool.query('SELECT COALESCE(balance,0) AS balance FROM token_accounts WHERE user_id = $1', [user.user_id]);
    const rolesRes = await pool.query('SELECT r.name FROM roles r JOIN user_roles ur ON ur.role_id = r.role_id WHERE ur.user_id = $1', [user.user_id]);
    const roleNames = rolesRes.rows.map((r: any) => r.name);
    const artistRes = await pool.query('SELECT artist_id, name FROM artists WHERE user_id = $1', [user.user_id]);

    // include music-related data: for artists -> tracks & albums, for listeners -> playlists
    let musicData: any = null;
    if (roleNames.includes('artist') && artistRes.rowCount > 0) {
      const artistId = artistRes.rows[0].artist_id;
      const myTracks = await pool.query(`SELECT t.track_id, t.title, t.duration_seconds, t.genre, t.is_public, t.created_at, t.album_id
        FROM tracks t WHERE t.artist_id = $1 ORDER BY t.created_at DESC`, [artistId]);
      const myAlbums = await pool.query(`SELECT album_id, title, description, release_date, created_at, (cover_image IS NOT NULL) AS has_cover FROM albums WHERE artist_id = $1 ORDER BY created_at DESC`, [artistId]);
      musicData = { tracks: myTracks.rows, albums: myAlbums.rows };
    } else {
      const pls = await pool.query('SELECT playlist_id, name, is_default, created_at FROM playlists WHERE owner_user_id = $1 ORDER BY is_default DESC, created_at DESC', [user.user_id]);
      musicData = { playlists: pls.rows };
    }

    res.json({ user: userRes.rows[0], profile: profileRes.rows[0] || null, balance: balanceRes.rows[0] ? balanceRes.rows[0].balance : '0', roles: roleNames, is_artist: roleNames.includes('artist'), artist: artistRes.rows[0] || null, music: musicData });
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

router.put('/me', jwtAuth, async (req, res) => {
  const user = (req as any).user;
  const { display_name, bio, country, birthdate } = req.body;
  try {
    if (display_name !== undefined) {
      await pool.query('UPDATE users SET display_name = $1 WHERE user_id = $2', [display_name, user.user_id]);
    }
    // upsert profile
    await pool.query(`INSERT INTO profiles (user_id, bio, country, birthdate) VALUES ($1,$2,$3,$4)
      ON CONFLICT (user_id) DO UPDATE SET bio = EXCLUDED.bio, country = EXCLUDED.country, birthdate = EXCLUDED.birthdate`, [user.user_id, bio || null, country || null, birthdate || null]);

    // return updated data
    const userRes = await pool.query('SELECT user_id, email, display_name, wallet_address, is_active, created_at FROM users WHERE user_id = $1', [user.user_id]);
    const profileRes = await pool.query("SELECT profile_id, bio, country, to_char(birthdate, 'YYYY-MM-DD') AS birthdate FROM profiles WHERE user_id = $1", [user.user_id]);
    const balanceRes = await pool.query('SELECT COALESCE(balance,0) AS balance FROM token_accounts WHERE user_id = $1', [user.user_id]);

    res.json({ user: userRes.rows[0], profile: profileRes.rows[0] || null, balance: balanceRes.rows[0] ? balanceRes.rows[0].balance : '0' });
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

router.post('/be-artist', jwtAuth, async (req, res) => {
  const user = (req as any).user;
  try {
    // find role ids
    const artistR = await pool.query("SELECT role_id FROM roles WHERE name = 'artist' LIMIT 1");
    if (artistR.rowCount === 0) return res.status(500).json({ error: 'artist_role_missing' });
    const artistRoleId = artistR.rows[0].role_id;

    // insert artist role
    await pool.query('INSERT INTO user_roles (user_id, role_id) VALUES ($1,$2) ON CONFLICT DO NOTHING', [user.user_id, artistRoleId]);
    // remove listener role if present
    const listenerR = await pool.query("SELECT role_id FROM roles WHERE name = 'listener' LIMIT 1");
    if (listenerR.rowCount > 0) {
      await pool.query('DELETE FROM user_roles WHERE user_id = $1 AND role_id = $2', [user.user_id, listenerR.rows[0].role_id]);
    }
    // create artists entry if not exists
    const artRes = await pool.query('SELECT artist_id FROM artists WHERE user_id = $1 LIMIT 1', [user.user_id]);
    if (artRes.rowCount === 0) {
      const uRes = await pool.query('SELECT display_name, email FROM users WHERE user_id = $1', [user.user_id]);
      const name = uRes.rows[0].display_name || uRes.rows[0].email;
      await pool.query('INSERT INTO artists (user_id, name, bio, created_at) VALUES ($1,$2,$3,now())', [user.user_id, name, null]);
    }

    // return refreshed user info
    const resp = await pool.query('SELECT user_id, email, display_name FROM users WHERE user_id = $1', [user.user_id]);
    const profileRes = await pool.query("SELECT profile_id, bio, country, to_char(birthdate, 'YYYY-MM-DD') AS birthdate FROM profiles WHERE user_id = $1", [user.user_id]);
    const rolesRes = await pool.query('SELECT r.name FROM roles r JOIN user_roles ur ON ur.role_id = r.role_id WHERE ur.user_id = $1', [user.user_id]);
    const roleNames = rolesRes.rows.map((r: any) => r.name);
    const artistInfo = await pool.query('SELECT artist_id, name FROM artists WHERE user_id = $1', [user.user_id]);

    res.json({ user: resp.rows[0], profile: profileRes.rows[0] || null, roles: roleNames, is_artist: roleNames.includes('artist'), artist: artistInfo.rows[0] || null });

  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

export default router;