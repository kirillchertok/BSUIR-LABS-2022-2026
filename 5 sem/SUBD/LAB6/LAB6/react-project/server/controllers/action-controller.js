import { actionLogsRepository } from "../repositories/actionLog-repository.js";

export default class ActionController{
    static async getAll(req, res, next){
        try{
            const data = await actionLogsRepository.get()
            console.log(data)
            if (!data) return res.status(500).json({ message: 'Server error' })
            return res.json(data)
        }
        catch (e){
            next(e)
        }
    }

    static async getCustomers(req, res, next){

    }
}