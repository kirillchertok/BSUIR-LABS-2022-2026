import mongoose, { Schema, Document, Model } from 'mongoose';

export interface IUser extends Document {
  email: string;
  password_hash: string;
  display_name: string;
  wallet_address: string;
  is_active: boolean;
}

export interface IRole extends Document {
  role_name: string;
  description: string;
}

export interface IUserRole extends Document {
  user_id: mongoose.Types.ObjectId;
  role_id: mongoose.Types.ObjectId;
  assigned_at: Date;
  assigned_by: mongoose.Types.ObjectId;
}

export interface IArtist extends Document {
  user_id: mongoose.Types.ObjectId;
  name: string;
  bio: string;
}

export interface IAlbum extends Document {
  artist_id: mongoose.Types.ObjectId;
  title: string;
  release_date: Date;
  cover_image: Buffer;
}

export interface ITrack extends Document {
  album_id: mongoose.Types.ObjectId;
  artist_id: mongoose.Types.ObjectId;
  title: string;
  duration_seconds: number;
  genre: string;
  is_public: boolean;
}

export interface IPlaylist extends Document {
  owner_id: mongoose.Types.ObjectId;
  title: string;
  is_public: boolean;
}

export interface IPlaylistTrack extends Document {
  playlist_id: mongoose.Types.ObjectId;
  track_id: mongoose.Types.ObjectId;
  position: number;
}

export interface IListen extends Document {
  user_id: mongoose.Types.ObjectId;
  track_id: mongoose.Types.ObjectId;
  started_at: Date;
  duration_listened: number;
  completed: boolean;
}

export interface IEarnRule extends Document {
  description: string;
  min_seconds: number;
  tokens_amount: number;
  active: boolean;
}

export interface ITokenAccount extends Document {
  user_id: mongoose.Types.ObjectId;
  balance: number;
  updated_at: Date;
}

export interface ITokenTransaction extends Document {
  account_id: mongoose.Types.ObjectId;
  amount: number;
  type: string;
  related_listen_id: mongoose.Types.ObjectId;
  status: string;
  description: string;
}

export interface IAuditLog extends Document {
  user_id: mongoose.Types.ObjectId;
  action: string;
  target_type: string;
  target_id: mongoose.Types.ObjectId;
  description: string;
}

const UserSchema: Schema = new Schema({
  email: { type: String, required: true, unique: true },
  password_hash: { type: String, required: true },
  display_name: { type: String },
  wallet_address: { type: String },
  is_active: { type: Boolean, required: true }
}, { timestamps: { createdAt: 'created_at', updatedAt: false } });

const RoleSchema: Schema = new Schema({
  role_name: { type: String, required: true, unique: true },
  description: { type: String }
}, { timestamps: { createdAt: 'created_at', updatedAt: false } });

const UserRoleSchema: Schema = new Schema({
  user_id: { type: Schema.Types.ObjectId, ref: 'User', required: true },
  role_id: { type: Schema.Types.ObjectId, ref: 'Role', required: true },
  assigned_at: { type: Date, required: true },
  assigned_by: { type: Schema.Types.ObjectId, ref: 'User' }
});

const ArtistSchema: Schema = new Schema({
  user_id: { type: Schema.Types.ObjectId, ref: 'User' },
  name: { type: String, required: true },
  bio: { type: String }
}, { timestamps: { createdAt: 'created_at', updatedAt: false } });

const AlbumSchema: Schema = new Schema({
  artist_id: { type: Schema.Types.ObjectId, ref: 'Artist', required: true },
  title: { type: String },
  release_date: { type: Date },
  cover_image: { type: Buffer }
});

const TrackSchema: Schema = new Schema({
  album_id: { type: Schema.Types.ObjectId, ref: 'Album' },
  artist_id: { type: Schema.Types.ObjectId, ref: 'Artist', required: true },
  title: { type: String, required: true },
  duration_seconds: { type: Number, required: true },
  genre: { type: String },
  is_public: { type: Boolean, required: true }
}, { timestamps: { createdAt: 'created_at', updatedAt: false } });

const PlaylistSchema: Schema = new Schema({
  owner_id: { type: Schema.Types.ObjectId, ref: 'User', required: true },
  title: { type: String },
  is_public: { type: Boolean, required: true }
}, { timestamps: { createdAt: 'created_at', updatedAt: false } });

const PlaylistTrackSchema: Schema = new Schema({
  playlist_id: { type: Schema.Types.ObjectId, ref: 'Playlist', required: true },
  track_id: { type: Schema.Types.ObjectId, ref: 'Track', required: true },
  position: { type: Number, required: true }
});

const ListenSchema: Schema = new Schema({
  user_id: { type: Schema.Types.ObjectId, ref: 'User' },
  track_id: { type: Schema.Types.ObjectId, ref: 'Track', required: true },
  started_at: { type: Date, required: true },
  duration_listened: { type: Number, required: true },
  completed: { type: Boolean, required: true }
});

const EarnRuleSchema: Schema = new Schema({
  description: { type: String },
  min_seconds: { type: Number, required: true },
  tokens_amount: { type: Number, required: true },
  active: { type: Boolean, required: true }
});

const TokenAccountSchema: Schema = new Schema({
  user_id: { type: Schema.Types.ObjectId, ref: 'User', required: true, unique: true },
  balance: { type: Number, required: true },
  updated_at: { type: Date, required: true }
});

const TokenTransactionSchema: Schema = new Schema({
  account_id: { type: Schema.Types.ObjectId, ref: 'TokenAccount', required: true },
  amount: { type: Number, required: true },
  type: { type: String, required: true },
  related_listen_id: { type: Schema.Types.ObjectId, ref: 'Listen' },
  status: { type: String, required: true },
  description: { type: String }
}, { timestamps: { createdAt: 'created_at', updatedAt: false } });

const AuditLogSchema: Schema = new Schema({
  user_id: { type: Schema.Types.ObjectId, ref: 'User' },
  action: { type: String, required: true },
  target_type: { type: String },
  target_id: { type: Schema.Types.ObjectId },
  description: { type: String }
}, { timestamps: { createdAt: 'created_at', updatedAt: false } });

UserSchema.index({ email: 1 });
UserSchema.index({ wallet_address: 1 });
RoleSchema.index({ role_name: 1 });
UserRoleSchema.index({ user_id: 1, role_id: 1 }, { unique: true });
ArtistSchema.index({ user_id: 1 });
ArtistSchema.index({ name: 'text' });
AlbumSchema.index({ artist_id: 1 });
TrackSchema.index({ artist_id: 1 });
TrackSchema.index({ album_id: 1 });
TrackSchema.index({ title: 'text' });
PlaylistSchema.index({ owner_id: 1 });
PlaylistTrackSchema.index({ playlist_id: 1, track_id: 1 }, { unique: true });
ListenSchema.index({ user_id: 1 });
ListenSchema.index({ track_id: 1 });
ListenSchema.index({ started_at: -1 });
TokenAccountSchema.index({ user_id: 1 });
TokenTransactionSchema.index({ account_id: 1 });
TokenTransactionSchema.index({ type: 1 });
AuditLogSchema.index({ user_id: 1 });
AuditLogSchema.index({ action: 1 });

const auditMiddleware = function(this: any, next: Function) {
  if (this.op === 'updateOne' || this.op === 'findOneAndUpdate') {
    const update = this.getUpdate();
    if (update && Object.keys(update).length > 0) {
      const AuditLog = mongoose.model('AuditLog');
      const auditLog = new AuditLog({
        action: 'UPDATE',
        target_type: this.model.collection.name,
        target_id: this.getFilter()._id,
        description: `Updated fields: ${Object.keys(update).join(', ')}`
      });
      auditLog.save().catch(console.error);
    }
  }
  next();
};

UserSchema.pre('updateOne', auditMiddleware);
UserSchema.pre('findOneAndUpdate', auditMiddleware);
ArtistSchema.pre('updateOne', auditMiddleware);
ArtistSchema.pre('findOneAndUpdate', auditMiddleware);
TrackSchema.pre('updateOne', auditMiddleware);
TrackSchema.pre('findOneAndUpdate', auditMiddleware);

export const User: Model<IUser> = mongoose.model<IUser>('User', UserSchema);
export const Role: Model<IRole> = mongoose.model<IRole>('Role', RoleSchema);
export const UserRole: Model<IUserRole> = mongoose.model<IUserRole>('UserRole', UserRoleSchema);
export const Artist: Model<IArtist> = mongoose.model<IArtist>('Artist', ArtistSchema);
export const Album: Model<IAlbum> = mongoose.model<IAlbum>('Album', AlbumSchema);
export const Track: Model<ITrack> = mongoose.model<ITrack>('Track', TrackSchema);
export const Playlist: Model<IPlaylist> = mongoose.model<IPlaylist>('Playlist', PlaylistSchema);
export const PlaylistTrack: Model<IPlaylistTrack> = mongoose.model<IPlaylistTrack>('PlaylistTrack', PlaylistTrackSchema);
export const Listen: Model<IListen> = mongoose.model<IListen>('Listen', ListenSchema);
export const EarnRule: Model<IEarnRule> = mongoose.model<IEarnRule>('EarnRule', EarnRuleSchema);
export const TokenAccount: Model<ITokenAccount> = mongoose.model<ITokenAccount>('TokenAccount', TokenAccountSchema);
export const TokenTransaction: Model<ITokenTransaction> = mongoose.model<ITokenTransaction>('TokenTransaction', TokenTransactionSchema);
export const AuditLog: Model<IAuditLog> = mongoose.model<IAuditLog>('AuditLog', AuditLogSchema);

export const connectDatabase = async (uri: string): Promise<void> => {
  try {
    await mongoose.connect(uri);
  } catch (error) {
    throw error;
  }
};