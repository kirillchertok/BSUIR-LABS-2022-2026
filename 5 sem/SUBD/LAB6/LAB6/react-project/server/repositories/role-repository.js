import db from "../db/db.js";
import Role from "../models/role-model.js";
import BaseModel from "./baseModel.js";

class RoleRepository extends BaseModel{
    constructor(){
        super('roles')
    }

    async getById(id){
        const row = await db.query(`SELECT * FROM ${this.tableName} WHERE role_id = $1`, [id])
        return new Role(row[0])
    }    
}

const roleRepository = new RoleRepository()

export {
    roleRepository
}