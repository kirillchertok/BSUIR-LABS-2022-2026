import db from "../db/db.js";

class BaseModel {
    constructor(tableName) {
        this.tableName = tableName;
    }

    async findAll() {
        return db.query(`SELECT * FROM ${this.tableName}`);
      }
    
      async findById(id) {
        return db.query(`SELECT * FROM ${this.tableName} WHERE ${this.tableName.substring(0, this.tableName.length - 1)}_id = $1`, [id]);
      }
    
      async create(data) {
        const keys = Object.keys(data);
        const values = Object.values(data);
        const placeholders = keys.map((_, i) => `$${i + 1}`).join(', ');
    
        return db.query(
          `INSERT INTO ${this.tableName} (${keys.join(', ')}) VALUES (${placeholders}) RETURNING *`,
          values
        );
      }
    
      async update(id, data) {
        console.log(id)
        const keys = Object.keys(data);
        const values = Object.values(data);
        const setClause = keys.map((key, i) => `${key} = $${i + 1}`).join(', ');
    
        console.log(keys)
        console.log(values)
        console.log(setClause)

        return db.query(
          `UPDATE ${this.tableName} SET ${setClause} WHERE ${this.tableName.substring(0, this.tableName.length - 1)}_id = $${keys.length + 1} RETURNING *`,
          [...values, id]
        );
      }
    
      async delete(id) {
        return db.query(`DELETE FROM ${this.tableName} WHERE id = $1 RETURNING *`, [id]);
      }

      async callFunction(functionName, params = []) {
        const placeholders = params.map((_, i) => `$${i + 1}`).join(', ');
        const sql = `SELECT * FROM ${functionName}(${placeholders});`;
        return db.query(sql, params);
      }

      async callProcedure(procedureName, params = []) {
        const placeholders = params.map((_, i) => `$${i + 1}`).join(', ');
        const sql = `CALL ${procedureName}(${placeholders});`;
        await db.query(sql, params);
      }
}

export default BaseModel