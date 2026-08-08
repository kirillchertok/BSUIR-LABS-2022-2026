import pkg from 'pg';
const { Pool } = pkg;


const pool = new Pool({
  user: 'postgres',
  host: 'localhost',
  database: 'confectionery',
  password: '123kirill123',
  port: 5000,
});

class Database {
    constructor(pool) {
      this.pool = pool;
    }
  
    async query(sql, params = []) {
      try {
        const result = await this.pool.query(sql, params);
        return result.rows;
      } catch (error) {
        console.error('Database query error:', error);
        throw error;
      }
    }
}
  
const db = new Database(pool);

export default db;
