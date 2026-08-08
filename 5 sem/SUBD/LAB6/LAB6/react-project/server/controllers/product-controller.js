import { productRepository } from "../repositories/product-repository.js"

export default class ProductController{
    static async getAll(req, res, next){
        try{
            const data = await productRepository.getAll()
            console.log(data)
            if (!data) return res.status(500).json({ message: 'Server error' })
            return res.json(data)
        }
        catch (e){
            next(e)
        }
    }

    static async create(req, res, next){
        try{
            const { inf, selectedIngredients } = req.body
            const data = await productRepository.create(inf, selectedIngredients)
            console.log(data)
            if (!data) return res.status(500).json({ message: 'Server error' })
            return res.json(data)
        }
        catch(e){
            next(e)
        }
    }

    static async edit(req, res, next){
        try{
            const { id, inf } = req.body
            console.log(id, inf)
            const data = await productRepository.update(id, inf)
            console.log(data)
            if (!data) return res.status(500).json({ message: 'Server error' })
            return res.json(data)
        }
        catch (e){
            next(e)
        }
    }

    static async getOne(req, res, next){
        try{
            const { id } = req.body
            const data = await productRepository.getById(id)
            console.log(data)
            if (!data) return res.status(500).json({ message: 'Server error' })
            return res.json(data)
        }
        catch (e){

        }
    }

    static async getPopular(req, res, next){
        try{
            const data = await productRepository.getPopular()
            console.log(data)
            if (!data) return res.status(500).json({ message: 'Server error' })
            return res.json(data)
        }
        catch(e){
            next(e)
        }
    }

    static async getProductWithIngredients(req, res, next){
        try{
            const data = await productRepository.getProductReceipt()
            console.log(data)
            if (!data) return res.status(500).json({ message: 'Server error' })
            return res.json(data)
        }
        catch (e){
            next(e)
        }
    }

    static async cookProduct(req, res, next){
        try{
            const { id } = req.body
            const data = await productRepository.cookProduct(id)
            console.log(data)
            if (!data) return res.status(500).json({ message: 'Server error' })
            return res.json(data)
        }
        catch(e){
            next(e)
        }
    }
}