-- Migration 007: Disable automatic insertion into onchain_queue when awarding tokens for listens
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