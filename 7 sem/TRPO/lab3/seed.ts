import { 
  User, 
  Role, 
  UserRole, 
  Artist, 
  Album, 
  Track, 
  Playlist, 
  PlaylistTrack, 
  Listen, 
  EarnRule, 
  TokenAccount, 
  TokenTransaction 
} from './database';

export const initializeDefaultData = async (): Promise<void> => {
  try {
    const rolesCount = await Role.countDocuments();
    if (rolesCount === 0) {
      const defaultRoles = [
        { role_name: 'admin', description: 'System administrator' },
        { role_name: 'artist', description: 'Music content creator' },
        { role_name: 'user', description: 'Regular user' }
      ];
      await Role.insertMany(defaultRoles);
    }

    const rulesCount = await EarnRule.countDocuments();
    if (rulesCount === 0) {
      const defaultRules = [
        { description: 'Complete song listen', min_seconds: 30, tokens_amount: 1, active: true },
        { description: 'Daily listening bonus', min_seconds: 300, tokens_amount: 5, active: true }
      ];
      await EarnRule.insertMany(defaultRules);
    }

    const adminUser = await User.findOne({ email: 'admin@music.com' });
    if (!adminUser) {
      const adminRole = await Role.findOne({ role_name: 'admin' });
      const userRole = await Role.findOne({ role_name: 'user' });
      
      const users = await User.insertMany([
        {
          email: 'admin@music.com',
          password_hash: 'admin_hash',
          display_name: 'Admin User',
          wallet_address: '0xAdmin123',
          is_active: true
        },
        {
          email: 'artist1@music.com',
          password_hash: 'artist1_hash',
          display_name: 'Rock Band',
          wallet_address: '0xArtist1',
          is_active: true
        },
        {
          email: 'user1@music.com',
          password_hash: 'user1_hash',
          display_name: 'Music Lover',
          wallet_address: '0xUser1',
          is_active: true
        }
      ]);

      await UserRole.insertMany([
        { user_id: users[0]._id, role_id: adminRole!._id, assigned_at: new Date(), assigned_by: users[0]._id },
        { user_id: users[1]._id, role_id: userRole!._id, assigned_at: new Date(), assigned_by: users[0]._id },
        { user_id: users[2]._id, role_id: userRole!._id, assigned_at: new Date(), assigned_by: users[0]._id }
      ]);

      const artist = await Artist.create({
        user_id: users[1]._id,
        name: 'Rock Band',
        bio: 'Amazing rock music creators'
      });

      const album = await Album.create({
        artist_id: artist._id,
        title: 'First Album',
        release_date: new Date('2024-01-01')
      });

      const tracks = await Track.insertMany([
        {
          album_id: album._id,
          artist_id: artist._id,
          title: 'Rock Song 1',
          duration_seconds: 240,
          genre: 'Rock',
          is_public: true
        },
        {
          album_id: album._id,
          artist_id: artist._id,
          title: 'Rock Song 2',
          duration_seconds: 210,
          genre: 'Rock',
          is_public: true
        }
      ]);

      const playlist = await Playlist.create({
        owner_id: users[2]._id,
        title: 'My Favorite Rock',
        is_public: true
      });

      await PlaylistTrack.insertMany([
        { playlist_id: playlist._id, track_id: tracks[0]._id, position: 1 },
        { playlist_id: playlist._id, track_id: tracks[1]._id, position: 2 }
      ]);

      const listen = await Listen.create({
        user_id: users[2]._id,
        track_id: tracks[0]._id,
        started_at: new Date(),
        duration_listened: 180,
        completed: true
      });

      await TokenAccount.insertMany([
        { user_id: users[0]._id, balance: 1000, updated_at: new Date() },
        { user_id: users[1]._id, balance: 500, updated_at: new Date() },
        { user_id: users[2]._id, balance: 100, updated_at: new Date() }
      ]);

      const tokenAccount = await TokenAccount.findOne({ user_id: users[2]._id });
      await TokenTransaction.create({
        account_id: tokenAccount!._id,
        amount: 1,
        type: 'earn',
        related_listen_id: listen._id,
        status: 'completed',
        description: 'Reward for listening to Rock Song 1'
      });
    }

  } catch (error) {
    console.error('Error initializing default data:', error);
  }
};