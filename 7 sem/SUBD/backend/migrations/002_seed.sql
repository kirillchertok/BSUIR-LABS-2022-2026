-- Seed some minimal data for development
INSERT INTO roles (name, description) VALUES ('user','Regular user') ON CONFLICT DO NOTHING;

INSERT INTO users (email, password_hash, display_name, created_at)
VALUES ('alice@example.com', 'seeded', 'Alice', now()) ON CONFLICT (email) DO NOTHING;

-- ensure token account for seeded user
INSERT INTO token_accounts (user_id, balance, updated_at)
SELECT u.user_id, 0, now() FROM users u WHERE u.email = 'alice@example.com' AND NOT EXISTS (SELECT 1 FROM token_accounts a WHERE a.user_id = u.user_id);

INSERT INTO artists (user_id, name, bio, created_at) VALUES (NULL, 'The Testers', 'A dev band', now()) ON CONFLICT DO NOTHING;

-- Add an earn_rule so listens produce tokens
INSERT INTO earn_rules (description, min_seconds, tokens_amount, active) VALUES ('default 30s -> 1 token', 30, 1, true) ON CONFLICT DO NOTHING;
