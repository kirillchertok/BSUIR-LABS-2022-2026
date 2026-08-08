import { ingredientRepository } from "../repositories/ingredient-repository.js"

export default class IngredientController{
    static async getAll(req, res, next){
        try{
            const data = await ingredientRepository.getAll()
            console.log(data)
            if (!data) return res.status(500).json({ message: 'Server error' })
            return res.json(data)
        }
        catch(e){
            next(e)
        }
    }

    static async create(req, res, next){
        try{
            const { inf } = req.body
            const data = await ingredientRepository.create(inf)
            console.log(data)
            if (!data) return res.status(500).json({ message: 'Server error' })
            return res.json(data)
        }
        catch(e){
            next(e)
        }
    }
}