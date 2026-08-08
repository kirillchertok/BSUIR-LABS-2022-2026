import Ingredient from "../models/ingredient-model.js";
import BaseModel from "./baseModel.js";

class IngredientRepository extends BaseModel{
    constructor(){
        super('ingredients')
    }

    async getAll(){
        const rows = await super.findAll()
        return rows.map(row => new Ingredient(row))
    }

    async create(data){
        const row = await super.create(data)
        return new Ingredient(row[0])
    }
}

const ingredientRepository = new IngredientRepository()

export {
    ingredientRepository
}