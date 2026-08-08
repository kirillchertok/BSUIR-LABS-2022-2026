import { Router } from 'express';
import pool from '../db';
import jwtAuth from '../middleware/jwtAuth';
import multer from 'multer';
import crypto from 'crypto';

const upload = multer({ storage: multer.memoryStorage() });

const router = Router();

// GET /tracks?artist_id=
router.get('/', async (req, res) => {
  const { artist_id, q } = req.query;
  try {
    if (artist_id) {
      const result = await pool.query(`SELECT t.track_id, t.title, t.duration_seconds, t.genre, t.is_public, t.created_at, t.artist_id, a.name as artist_name, t.album_id
        FROM tracks t LEFT JOIN artists a ON t.artist_id = a.artist_id
        WHERE t.artist_id = $1 AND t.is_public = true ORDER BY t.created_at DESC`, [artist_id]);
      return res.json(result.rows);
    }
    if (q) {
      const term = `%${String(q)}%`;
      const result = await pool.query(`SELECT t.track_id, t.title, t.duration_seconds, t.genre, t.is_public, t.created_at, t.artist_id, a.name as artist_name, t.album_id
        FROM tracks t LEFT JOIN artists a ON t.artist_id = a.artist_id
        WHERE (t.title ILIKE $1 OR a.name ILIKE $1) AND t.is_public = true ORDER BY t.created_at DESC`, [term]);
      return res.json(result.rows);
    }
    const result = await pool.query(`SELECT t.track_id, t.title, t.duration_seconds, t.genre, t.is_public, t.created_at, t.artist_id, a.name as artist_name, t.album_id
      FROM tracks t LEFT JOIN artists a ON t.artist_id = a.artist_id
      WHERE t.is_public = true ORDER BY t.created_at DESC`);
    res.json(result.rows);
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

// GET /tracks/:id/audio
router.get('/:id/audio', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  try {
    const audioRes = await pool.query('SELECT ta.audio_data, ta.mime_type FROM track_audio ta JOIN tracks t ON ta.track_id = t.track_id WHERE ta.track_id = $1 AND t.is_public = true', [id]);
    if (audioRes.rowCount === 0) return res.status(404).json({ error: 'not_found' });
    const row = audioRes.rows[0];
    const buffer: Buffer = row.audio_data;
    const mime = row.mime_type || 'audio/mpeg';

    // support range requests for better streaming
    const range = req.headers.range;
    if (range) {
      const bytesPrefix = 'bytes=';
      if (range.startsWith(bytesPrefix)) {
        const parts = range.substring(bytesPrefix.length).split('-');
        const start = parseInt(parts[0], 10) || 0;
        const end = parts[1] ? parseInt(parts[1], 10) : buffer.length - 1;
        if (start >= buffer.length) {
          res.status(416).setHeader('Content-Range', `bytes */${buffer.length}`);
          return res.end();
        }
        const chunk = buffer.slice(start, end + 1);
        res.status(206);
        res.setHeader('Accept-Ranges', 'bytes');
        res.setHeader('Content-Range', `bytes ${start}-${end}/${buffer.length}`);
        res.setHeader('Content-Length', chunk.length);
        res.setHeader('Content-Type', mime);
        return res.send(chunk);
      }
    }

    res.setHeader('Content-Type', mime);
    res.setHeader('Content-Length', buffer.length);
    res.send(buffer);
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

// POST /tracks - create new track (artist only)
router.post('/', jwtAuth, upload.single('audio'), async (req: any, res: any) => {
  const user = req.user;
  const { title, duration_seconds, genre, is_public } = req.body;
  if (!title || duration_seconds === undefined) return res.status(400).json({ error: 'title and duration_seconds required' });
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

    const insTrack = await pool.query('INSERT INTO tracks (album_id, artist_id, title, duration_seconds, genre, is_public, created_at) VALUES (NULL,$1,$2,$3,$4,COALESCE($5, true),now()) RETURNING track_id, title, duration_seconds, genre, artist_id', [artist_id, title, duration_seconds, genre || null, is_public]);
    const track = insTrack.rows[0];

    // if file uploaded, store in track_audio
    if (req.file && req.file.buffer) {
      const buf: Buffer = req.file.buffer;
      const mime = req.file.mimetype || 'application/octet-stream';
      const size = buf.length;
      const checksum = crypto.createHash('sha256').update(buf).digest('hex');
      await pool.query('INSERT INTO track_audio (track_id, audio_data, mime_type, size_bytes, checksum, uploaded_at) VALUES ($1,$2,$3,$4,$5,now())', [track.track_id, buf, mime, size, checksum]);
    }

    res.json({ track });
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: 'internal_error' });
  }
});

export default router;