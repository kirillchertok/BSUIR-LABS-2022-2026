import { Pool } from 'pg';
import dotenv from 'dotenv';

dotenv.config();

export const pool = new Pool({
  user: 'postgres',
  host: 'localhost',
  database: 'SUDB coursework',
  password: '123kirill123',
  port: 5000,
});

export default pool;
