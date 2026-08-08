import db from "../db/db.js";
import Profile from "../models/profile-model.js";
import BaseModel from "./baseModel.js";

class ProfileRepository extends BaseModel {
    constructor(){
        super('profiles')
    }

    async findByCustomerId(id){
        const row = await db.query(`SELECT * FROM ${this.tableName} WHERE customer_id = $1`, [id])
        return new Profile(row[0])
    }

    async create(profileData){
        const row = await super.create(profileData)
        return new Profile(row[0])
    }

    async update(id, data){
        const row = await super.update(id, data)
        return new Profile(row[0])
    }
}

const profileRepository = new ProfileRepository()

export {
    profileRepository
}