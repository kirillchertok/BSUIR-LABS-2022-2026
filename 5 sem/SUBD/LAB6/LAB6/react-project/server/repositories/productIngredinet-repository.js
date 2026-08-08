import ProductIngredient from "../models/productIngredient-model.js";
import BaseModel from "./baseModel.js";

class ProductIngredientRepository extends BaseModel{
    constructor(){
        super('product_ingredients')
    }
    async create(data){
        const row = await super.create(data)
        return new ProductIngredient(row[0])
    }
}

const productIngredientRepository = new ProductIngredientRepository()

export {
    productIngredientRepository
}