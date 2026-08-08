INSERT INTO roles (name, description) VALUES
('admin', 'Administrator'),
('artist', 'Artist'),
('listener', 'Listener')
ON CONFLICT DO NOTHING;

INSERT INTO earn_rules (description, min_seconds, tokens_amount, active)
VALUES ('Standard listen reward', 30, 0.010000000000000000, true)
ON CONFLICT DO NOTHING;

INSERT INTO users (email, password_hash, display_name, wallet_address)
VALUES
('admin@example.com', 'hash1', 'Admin', '0xAAA111'),
('artist1@example.com', 'hash2', 'DJ Sonic', '0xBBB222'),
('artist2@example.com', 'hash3', 'Beat Maker', '0xCCC333'),
('user1@example.com', 'hash4', 'Listener1', '0xDDD444'),
('user2@example.com', 'hash5', 'Listener2', NULL);

INSERT INTO profiles (user_id, bio, country, birthdate) VALUES
(1,'System administrator','Russia','1990-01-01'),
(2,'Electronic artist','USA','1995-03-15'),
(3,'Hip-hop producer','Germany','1993-04-20'),
(4,'Music lover','Russia','2000-07-21'),
(5,'Enjoys ambient and classical','France','1998-11-02');

INSERT INTO user_roles (user_id, role_id) VALUES
(1,1),
(2,2),
(3,2),
(4,3),
(5,3);


INSERT INTO artists (user_id, name, bio)
VALUES
(2,'DJ Sonic','Electronic EDM producer'),
(3,'Beat Maker','Hip-hop and trap beats');

INSERT INTO albums (artist_id, title, release_date)
VALUES
(1,'Night Drive','2023-10-10'),
(1,'Deep Waves','2024-01-01'),
(2,'Urban Beats','2023-08-15');

INSERT INTO tracks (album_id, artist_id, title, duration_seconds, genre)
VALUES
(1, 1, 'Lightspeed', 182, 'EDM'),
(1, 1, 'Neon Sky', 205, 'EDM'),
(2, 1, 'Slow Motion', 240, 'Chill'),
(3, 2, 'Street Flow', 210, 'Hip-hop'),
(3, 2, 'Concrete Jungle', 195, 'Hip-hop');

INSERT INTO devices (user_id, device_info, last_seen)
VALUES
(4,'iPhone 13','2024-01-01'),
(5,'Windows PC','2024-01-02');

INSERT INTO playlists (owner_id, title, is_public)
VALUES
(4,'My EDM Playlist',true),
(5,'Hip-hop Mix',false);

INSERT INTO playlist_tracks (playlist_id, track_id, position) VALUES
(1,1,1),
(1,2,2),
(2,4,1),
(2,5,2);

INSERT INTO listens (user_id, track_id, device_id, duration_listened, completed)
VALUES
(4,1,1,200,true),
(4,2,1,150,true),
(5,4,2,300,true),
(5,5,2,50,false);

INSERT INTO smart_contracts (contract_address, network, abi_hash, deployed_at)
VALUES
('0xABC123','Polygon','hash_abi_001','2024-02-01');

INSERT INTO subscriptions (user_id, plan, ends_at)
VALUES
(4,'premium','2024-12-31'),
(5,'free',NULL);
