-- Fix audit function: avoid referencing non-existent record fields directly
-- This replaces fn_audit_changes with a safe implementation that extracts ID values via JSON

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

  -- determine target id safely via JSON access (no direct field access to NEW/OLD)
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
