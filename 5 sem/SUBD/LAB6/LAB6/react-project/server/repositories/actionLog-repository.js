import db from "../db/db.js";
import ActionLog from "../models/actionLog-model.js";
import BaseModel from "./baseModel.js";

class ActionLogsRepository extends BaseModel {
    constructor(){
        super('actionlogs')
    }

    async login(data){
        const row = await super.create(data)
        return new ActionLog(row[0])
    }

    async get(){
        const rows = await super.findAll()
        return rows.map((row) => new ActionLog(row))
    }

    async getCustomers(id){
        const row = await db.query(`SELECT * FROM ${this.tableName} WHERE action_id = $1`, [id])
        return new ActionLog(row[0])
    }
}

const actionLogsRepository = new ActionLogsRepository()

export {
    actionLogsRepository
}