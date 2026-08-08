CREATE EXTENSION IF NOT EXISTS "pgcrypto";

CREATE TABLE roles (
  role_id SERIAL PRIMARY KEY,
  name VARCHAR(50) UNIQUE NOT NULL,
  description TEXT
);

CREATE TABLE users (
  user_id SERIAL PRIMARY KEY,
  email VARCHAR(320) UNIQUE NOT NULL,
  password_hash TEXT NOT NULL,
  display_name VARCHAR(200),
  wallet_address VARCHAR(200),
  is_active BOOLEAN DEFAULT true,
  created_at TIMESTAMPTZ DEFAULT now()
);

CREATE TABLE profiles (
  profile_id SERIAL PRIMARY KEY,
  user_id INT UNIQUE NOT NULL REFERENCES users(user_id) ON DELETE CASCADE,
  bio TEXT,
  country VARCHAR(100),
  birthdate DATE
);

SELECT * FROM ALBUM_TRACKS

CREATE TABLE artists (
  artist_id SERIAL PRIMARY KEY,
  user_id INT REFERENCES users(user_id) ON DELETE SET NULL,
  name VARCHAR(200) NOT NULL,
  bio TEXT,
  created_at TIMESTAMPTZ DEFAULT now()
);

SELECT * FROM ARTISTS

CREATE TABLE albums (
  album_id SERIAL PRIMARY KEY,
  artist_id INT REFERENCES artists(artist_id) ON DELETE SET NULL,
  title VARCHAR(300),
  release_date DATE,
  cover_image BYTEA
);

CREATE TABLE tracks (
  track_id SERIAL PRIMARY KEY,
  album_id INT REFERENCES albums(album_id) ON DELETE SET NULL,
  artist_id INT NOT NULL REFERENCES artists(artist_id) ON DELETE CASCADE,
  title VARCHAR(300) NOT NULL,
  duration_seconds INT NOT NULL CHECK (duration_seconds >= 0),
  genre VARCHAR(100),
  is_public BOOLEAN DEFAULT true,
  created_at TIMESTAMPTZ DEFAULT now()
);

CREATE TABLE track_audio (
  track_id INT PRIMARY KEY REFERENCES tracks(track_id) ON DELETE CASCADE,
  audio_data BYTEA NOT NULL,
  mime_type VARCHAR(50) NOT NULL,
  size_bytes BIGINT,
  checksum VARCHAR(128),
  uploaded_at TIMESTAMPTZ DEFAULT now()
);

CREATE TABLE devices (
  device_id SERIAL PRIMARY KEY,
  user_id INT REFERENCES users(user_id) ON DELETE SET NULL,
  device_info TEXT,
  last_seen TIMESTAMPTZ
);

CREATE TABLE playlists (
  playlist_id SERIAL PRIMARY KEY,
  owner_id INT NOT NULL REFERENCES users(user_id) ON DELETE CASCADE,
  title VARCHAR(200),
  is_public BOOLEAN DEFAULT false,
  created_at TIMESTAMPTZ DEFAULT now()
);

CREATE TABLE playlist_tracks (
  playlist_id INT NOT NULL REFERENCES playlists(playlist_id) ON DELETE CASCADE,
  track_id INT NOT NULL REFERENCES tracks(track_id) ON DELETE CASCADE,
  position INT NOT NULL,
  PRIMARY KEY (playlist_id, track_id)
);

SELECT * FROM PLAYLIST_TRACKS

CREATE TABLE listens (
  listen_id BIGSERIAL PRIMARY KEY,
  user_id INT REFERENCES users(user_id) ON DELETE SET NULL,
  track_id INT NOT NULL REFERENCES tracks(track_id) ON DELETE CASCADE,
  device_id INT REFERENCES devices(device_id) ON DELETE SET NULL,
  started_at TIMESTAMPTZ DEFAULT now(),
  duration_listened INT NOT NULL CHECK (duration_listened >= 0),
  completed BOOLEAN DEFAULT false
);

SELECT * FROM LISTENS

CREATE TABLE earn_rules (
  rule_id SERIAL PRIMARY KEY,
  description TEXT,
  min_seconds INT NOT NULL CHECK (min_seconds >= 0),
  tokens_amount NUMERIC(36,18) NOT NULL,
  active BOOLEAN DEFAULT true
);

CREATE TABLE token_accounts (
  account_id BIGSERIAL PRIMARY KEY,
  user_id INT UNIQUE REFERENCES users(user_id) ON DELETE CASCADE,
  balance NUMERIC(36,18) DEFAULT 0,
  updated_at TIMESTAMPTZ DEFAULT now()
);

CREATE TABLE token_transactions (
  tx_id BIGSERIAL PRIMARY KEY,
  account_id BIGINT NOT NULL REFERENCES token_accounts(account_id) ON DELETE CASCADE,
  amount NUMERIC(36,18) NOT NULL,
  type VARCHAR(50) NOT NULL,
  related_listen_id BIGINT REFERENCES listens(listen_id) ON DELETE SET NULL,
  status VARCHAR(30) DEFAULT 'booked',
  description TEXT,
  created_at TIMESTAMPTZ DEFAULT now()
);

CREATE TABLE onchain_queue (
  queue_id BIGSERIAL PRIMARY KEY,
  token_tx_id BIGINT NOT NULL REFERENCES token_transactions(tx_id) ON DELETE CASCADE,
  to_address VARCHAR(200) NOT NULL,
  amount NUMERIC(36,18) NOT NULL,
  status VARCHAR(30) DEFAULT 'pending',
  tx_hash VARCHAR(200),
  attempts INT DEFAULT 0,
  created_at TIMESTAMPTZ DEFAULT now(),
  updated_at TIMESTAMPTZ
);

CREATE TABLE audit_logs (
  audit_id BIGSERIAL PRIMARY KEY,
  user_id INT REFERENCES users(user_id) ON DELETE SET NULL,
  action VARCHAR(100) NOT NULL,
  target_type VARCHAR(50),
  target_id BIGINT,
  description TEXT,
  created_at TIMESTAMPTZ DEFAULT now()
);

SELECT * FROM AUDIT_LOGS

CREATE TABLE sessions (
  session_id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
  user_id INT REFERENCES users(user_id) ON DELETE CASCADE,
  refresh_token_hash TEXT,
  created_at TIMESTAMPTZ DEFAULT now(),
  expires_at TIMESTAMPTZ
);

SELECT * FROM SESSIONS

CREATE TABLE user_roles (
  user_id INT NOT NULL REFERENCES users(user_id) ON DELETE CASCADE,
  role_id INT NOT NULL REFERENCES roles(role_id) ON DELETE CASCADE,
  PRIMARY KEY (user_id, role_id)
);

SELECT * FROM USER_ROLES

CREATE TABLE follows (
  follower_id INT NOT NULL REFERENCES users(user_id) ON DELETE CASCADE,
  artist_id INT NOT NULL REFERENCES artists(artist_id) ON DELETE CASCADE,
  created_at TIMESTAMPTZ DEFAULT now(),
  PRIMARY KEY (follower_id, artist_id)
);

CREATE TABLE smart_contracts (
  contract_id SERIAL PRIMARY KEY,
  contract_address VARCHAR(100) UNIQUE,
  network VARCHAR(50),
  abi_hash VARCHAR(128),
  deployed_at TIMESTAMPTZ
);

CREATE TABLE subscriptions (
  subscription_id SERIAL PRIMARY KEY,
  user_id INT NOT NULL REFERENCES users(user_id) ON DELETE CASCADE,
  plan VARCHAR(100),
  started_at TIMESTAMPTZ DEFAULT now(),
  ends_at TIMESTAMPTZ,
  status VARCHAR(50) DEFAULT 'active'
);

CREATE INDEX idx_tracks_artist ON tracks (artist_id);
CREATE INDEX idx_tracks_album ON tracks (album_id);
CREATE INDEX idx_listens_track_started ON listens (track_id, started_at);
CREATE INDEX idx_listens_user ON listens (user_id);
CREATE INDEX idx_token_transactions_account ON token_transactions (account_id);
CREATE INDEX idx_onchain_status ON onchain_queue (status);
CREATE INDEX idx_audit_user_time ON audit_logs (user_id, created_at);

CREATE OR REPLACE FUNCTION fn_audit_changes() RETURNS TRIGGER AS $$
DECLARE
  actor_id INT;
  payload TEXT;
  target_id BIGINT;
BEGIN
  BEGIN
    actor_id := current_setting('app.current_user', true)::int;
  EXCEPTION WHEN OTHERS THEN
    actor_id := NULL;
  END;

  IF (TG_OP = 'INSERT') THEN
    payload := row_to_json(NEW)::text;
  ELSIF (TG_OP = 'DELETE') THEN
    payload := row_to_json(OLD)::text;
  ELSE
    payload := row_to_json(NEW)::text || ' | OLD: ' || row_to_json(OLD)::text;
  END IF;

  target_id := COALESCE(
    (row_to_json(NEW)->>'user_id')::bigint,
    (row_to_json(NEW)->>'track_id')::bigint,
    (row_to_json(NEW)->>'album_id')::bigint,
    (row_to_json(OLD)->>'user_id')::bigint,
    (row_to_json(OLD)->>'track_id')::bigint,
    (row_to_json(OLD)->>'album_id')::bigint
  );

  INSERT INTO audit_logs (user_id, action, target_type, target_id, description, created_at)
  VALUES (
    actor_id, TG_OP || '_' || TG_TABLE_NAME, TG_TABLE_NAME,
    target_id, payload, now()
  );

  RETURN CASE WHEN TG_OP = 'DELETE' THEN OLD ELSE NEW END;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER audit_users_trg AFTER INSERT OR UPDATE OR DELETE ON users FOR EACH ROW EXECUTE FUNCTION fn_audit_changes();
CREATE TRIGGER audit_tracks_trg AFTER INSERT OR UPDATE OR DELETE ON tracks FOR EACH ROW EXECUTE FUNCTION fn_audit_changes();
CREATE TRIGGER audit_albums_trg AFTER INSERT OR UPDATE OR DELETE ON albums FOR EACH ROW EXECUTE FUNCTION fn_audit_changes();
CREATE TRIGGER audit_earn_rules_trg AFTER INSERT OR UPDATE OR DELETE ON earn_rules FOR EACH ROW EXECUTE FUNCTION fn_audit_changes();
CREATE TRIGGER audit_token_tx_trg AFTER INSERT OR UPDATE OR DELETE ON token_transactions FOR EACH ROW EXECUTE FUNCTION fn_audit_changes();

-- CREATE OR REPLACE FUNCTION fn_process_listen_and_award() RETURNS TRIGGER AS $$
-- DECLARE rule_record RECORD; acct_record token_accounts%ROWTYPE; new_tx_id BIGINT; user_wallet TEXT;
-- BEGIN
--   FOR rule_record IN SELECT * FROM earn_rules WHERE active LOOP
--     IF NEW.duration_listened >= rule_record.min_seconds THEN
--       IF NEW.user_id IS NULL THEN CONTINUE; END IF;
--       SELECT * INTO acct_record FROM token_accounts WHERE user_id = NEW.user_id FOR UPDATE;
--       IF NOT FOUND THEN
--         INSERT INTO token_accounts (user_id, balance, updated_at)
--         VALUES (NEW.user_id, 0, now())
--         RETURNING * INTO acct_record;
--       END IF;
--       INSERT INTO token_transactions (account_id, amount, type, related_listen_id, status, description, created_at)
--       VALUES (acct_record.account_id, rule_record.tokens_amount, 'earn', NEW.listen_id, 'booked',
--       concat('Award for listen ', NEW.listen_id, ' (rule ', rule_record.rule_id, ')'), now())
--       RETURNING tx_id INTO new_tx_id;
--       UPDATE token_accounts SET balance = balance + rule_record.tokens_amount, updated_at = now()
--       WHERE account_id = acct_record.account_id;
--       SELECT wallet_address INTO user_wallet FROM users WHERE user_id = NEW.user_id;
--       IF user_wallet IS NOT NULL AND length(trim(user_wallet)) > 0 THEN
--         INSERT INTO onchain_queue (token_tx_id, to_address, amount, status, attempts, created_at)
--         VALUES (new_tx_id, user_wallet, rule_record.tokens_amount, 'pending', 0, now());
--       END IF;
--       INSERT INTO audit_logs (user_id, action, target_type, target_id, description, created_at)
--       VALUES (NEW.user_id, 'award_tokens', 'listen', NEW.listen_id,
--               concat('Awarded ', rule_record.tokens_amount, ' tokens for listen ', NEW.listen_id),
--               now());
--     END IF;
--   END LOOP;
--   RETURN NEW;
-- END;
-- $$ LANGUAGE plpgsql;

-- This keeps token accounting local (no onchain payouts) while preserving existing token_transactions and balances.

CREATE OR REPLACE FUNCTION fn_process_listen_and_award() RETURNS TRIGGER AS $$
DECLARE
  rule_record RECORD;
  acct_record token_accounts%ROWTYPE;
  new_tx_id BIGINT;
BEGIN
  FOR rule_record IN SELECT * FROM earn_rules WHERE active LOOP
    IF NEW.duration_listened >= rule_record.min_seconds THEN
      IF NEW.user_id IS NULL THEN
        CONTINUE;
      END IF;

      SELECT * INTO acct_record FROM token_accounts WHERE user_id = NEW.user_id FOR UPDATE;
      IF NOT FOUND THEN
        INSERT INTO token_accounts (user_id, balance, updated_at)
        VALUES (NEW.user_id, 0, now())
        RETURNING * INTO acct_record;
      END IF;

      INSERT INTO token_transactions (account_id, amount, type, related_listen_id, status, description, created_at)
      VALUES (acct_record.account_id, rule_record.tokens_amount, 'earn', NEW.listen_id, 'booked',
        concat('Award for listen ', NEW.listen_id, ' (rule ', rule_record.rule_id, ')'), now())
      RETURNING tx_id INTO new_tx_id;

      UPDATE token_accounts SET balance = balance + rule_record.tokens_amount, updated_at = now()
      WHERE account_id = acct_record.account_id;

      -- Do NOT insert into onchain_queue: keep token accounting local (no crypto payouts)

      INSERT INTO audit_logs (user_id, action, target_type, target_id, description, created_at)
      VALUES (NEW.user_id, 'award_tokens', 'listen', NEW.listen_id,
              concat('Awarded ', rule_record.tokens_amount, ' tokens for listen ', NEW.listen_id), now());
    END IF;
  END LOOP;
  RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_process_listen_award
AFTER INSERT ON listens
FOR EACH ROW
EXECUTE FUNCTION fn_process_listen_and_award();

CREATE OR REPLACE FUNCTION fn_check_balance_nonnegative() RETURNS TRIGGER AS $$
BEGIN
  IF (TG_OP = 'UPDATE') THEN
    IF NEW.balance < 0 THEN RAISE EXCEPTION 'token_accounts.balance cannot be negative'; END IF;
  END IF;
  RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_check_balance
BEFORE UPDATE ON token_accounts
FOR EACH ROW
EXECUTE FUNCTION fn_check_balance_nonnegative();

CREATE OR REPLACE VIEW vw_user_balance AS
SELECT u.user_id, u.email, COALESCE(a.balance, 0) AS balance
FROM users u
LEFT JOIN token_accounts a ON a.user_id = u.user_id;

INSERT INTO roles (name, description) VALUES
('admin', 'Administrator'),
('artist', 'Artist'),
('listener', 'Listener')
ON CONFLICT DO NOTHING;

SELECT * FROM ROLES

INSERT INTO earn_rules (description, min_seconds, tokens_amount, active)
VALUES ('Standard listen reward', 30, 0.010000000000000000, true)
ON CONFLICT DO NOTHING;

ALTER DATABASE "SUDB coursework" RENAME TO streaming_service;

SELECT * FROM ROLES
