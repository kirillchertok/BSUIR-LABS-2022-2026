import db from "../db/db.js";
import Product from "../models/product-model.js";
import BaseModel from "./baseModel.js";
import { categoryRepository } from "./category-repository.js";
import { productIngredientRepository } from "./productIngredinet-repository.js";

class ProductRepository extends BaseModel{
    constructor(){
        super('products')
    }

    async getAll(){
        const rows = await super.findAll()
        const products = rows.map(row => new Product(row))
        const categories = await categoryRepository.getAll()
        return { products: products, categories: categories }
    }

    async getById(id){
        const row = await super.findById(id)
        return new Product(row[0])
    }

    async delete(id){
        const row = await super.delete(id)
        return new Product(row[0])
    }

    async create(data, selectedIngredients){
        const row = await super.create(data)
        const product = new Product(row[0])
        selectedIngredients.forEach(async (i) => {
            const res = {
                ingredient_amount: i.amount,
                product_id: product.product_id,
                ingredient_id: i.id
            }
            const row = await productIngredientRepository.create(res)
        })
        return product
    }

    async update(id, data){
        const row = await super.update(id, data)
        return new Product(row[0])
    }

    async getPopular(){
        const rows = await super.callFunction('get_popular_products', [5])
        return rows
    }

    async getProductReceipt(){
        const query = `
        SELECT 
            p.product_id, 
            p.product_name, 
            p.price, 
            p.product_description, 
            p.product_weight, 
            p.amount_on_storehouse, 
            p.receipt, 
            p.category_id,
            pi.ingredient_amount, 
            i.ingredient_id, 
            i.ingredient_name, 
            i.amount_on_storehouse
        FROM 
            products p
        LEFT JOIN 
            product_ingredients pi ON p.product_id = pi.product_id
        LEFT JOIN 
            ingredients i ON pi.ingredient_id = i.ingredient_id;
        `;
    
        const rows = await db.query(query);

        const productsMap = new Map();
    
        rows.forEach(row => {
        const productId = row.product_id;
        
        if (!productsMap.has(productId)) {
            productsMap.set(productId, {
                productData: {
                    productId: row.product_id,
                    productName: row.product_name,
                    price: row.price,
                    productDescription: row.product_description,
                    productWeight: row.product_weight,
                    amountOnStorehouse: row.amount_on_storehouse,
                    receipt: row.receipt,
                    categoryId: row.category_id,
                },
                ingredientsData: [],
            });
            }
        
            if (row.ingredient_id) {
            productsMap.get(productId).ingredientsData.push({
                ingredientQuantity: row.ingredient_amount,
                ingredientData: {
                    ingredientId: row.ingredient_id,
                    ingredientName: row.ingredient_name,
                    amountOnStorehouse: row.amount_on_storehouse,
                }
            });
            }
        });
    
        return Array.from(productsMap.values());
    }

    async cookProduct(id){
        console.log(id)
        const query = `
        UPDATE Ingredients
        SET amount_on_storehouse = Ingredients.amount_on_storehouse - pi.ingredient_amount
        FROM Product_ingredients pi
        WHERE pi.ingredient_id = Ingredients.ingredient_id
            AND pi.product_id = $1
            AND Ingredients.amount_on_storehouse >= pi.ingredient_amount;
        `;
        const result = await db.query(query, [id]);
        return result
    }
}

const productRepository = new ProductRepository()

export {
    productRepository
}