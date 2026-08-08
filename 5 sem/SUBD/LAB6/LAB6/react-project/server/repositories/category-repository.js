import Category from "../models/category-model.js";
import BaseModel from "./baseModel.js";

class CategoryRepository extends BaseModel{
    constructor(){
        super('categories')
    }

    async getAll(){
        const rows = await super.findAll()
        return rows.map((row) => new Category(row))
    }
}

const categoryRepository = new CategoryRepository()

export {
    categoryRepository
}