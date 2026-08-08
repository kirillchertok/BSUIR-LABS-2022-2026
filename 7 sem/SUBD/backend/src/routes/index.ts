import { Router } from 'express';
import authRouter from './auth';
import usersRouter from './users';
import tracksRouter from './tracks';
import listensRouter from './listens';
import tokensRouter from './tokens';
import albumsRouter from './albums';
import artistsRouter from './artists';
import playlistsRouter from './playlists';
import adminRouter from './admin';

const router = Router();

router.get('/ping', (req, res) => res.json({ pong: true }));

router.use('/auth', authRouter);
router.use('/users', usersRouter);
router.use('/tracks', tracksRouter);
router.use('/albums', albumsRouter);
router.use('/playlists', playlistsRouter);
router.use('/listens', listensRouter);
router.use('/tokens', tokensRouter);
router.use('/artists', artistsRouter);
router.use('/admin', adminRouter);

export default router;
