import { orderRepository } from "../repositories/order-repository.js"

export default class OrderController{
    static async getAll(req, res, next){
        try{
            const data = await orderRepository.getAll()
            console.log(data)
            if (!data) return res.status(500).json({ message: 'Server error' })
            return res.json(data)
        }
        catch (e){
            next(e)
        }
    }

    static async getCustomers(req, res, next){
        try{
            const { id } = req.body
            const data = await orderRepository.getCustomers(id)
            console.log(data)
            if (!data) return res.status(500).json({ message: 'Server error' })
            return res.json(data)
        }
        catch (e){
            next(e)
        }
    }

    static async createOrder(req, res, next){
        try{
            const { customer_id, orderData } = req.body
            const data = await orderRepository.create(orderData, customer_id)
            return res.json(data)
        }
        catch (e){
            next(e)
        }
    }

    static async changeStatus(req, res, next){
        try{
            const {currentStatus, id} = req.body
            const data = await orderRepository.changeStatus(id, currentStatus)
            console.log(data)
            if (!data) return res.status(500).json({ message: 'Server error' })
            return res.json(data)
        }
        catch(e){
            next(e)
        }
    }

    static async cancel(req, res, next){
        try{
            const {id} = req.body
            const data = await orderRepository.cancel(id)
            console.log(data)
            if (!data) return res.status(500).json({ message: 'Server error' })
            return res.json(data)
        }
        catch (e){
            next(e)
        }
    }

    static async getSalesSummary(req, res, next){
        try{
            const data = await orderRepository.getSalesSummary()
            console.log(data)
            if (!data) return res.status(500).json({ message: 'Server error' })
            return res.json(data)
        }
        catch (e){
            next(e)
        }
    }
}