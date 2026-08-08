import { customerRepository } from "../repositories/customer-repository.js";

export default class CustomerController{
    static async login(req, res, next){
        try{
            const { login, password } = req.body
            const data = await customerRepository.login(login, password)
            console.log(data)
            if (!data) return res.status(500).json({ message: 'Server error' })
            return res.json(data)
        }
        catch (e){
            next(e)
        }
    }

    static async registration(req, res, next){
        try{
            const { customerData, profileData } = req.body
            const data = await customerRepository.registration(customerData, profileData)
            console.log(data)
            if (!data) return res.status(500).json({ message: 'Server error' })
            return res.json(data)
        }
        catch (e){
            next(e)
        }
    }

    static async refresh(req, res, next){
        try{
            const { id } = req.body
            const data = await customerRepository.getCustomerData(id)
            console.log(data)
            if (!data) return res.status(500).json({ message: 'Server error' })
            return res.json(data)
        }
        catch (e){
            next(e)
        }
    }

    static async logout(req, res, next){
        try{
            const { id } = req.body
            const data = await customerRepository.logout(id)
            console.log(data)
            if (!data) return res.status(500).json({ message: 'Server error' })
            return res.json(data)
        }
        catch (e){
            next(e)
        }
    }

    static async getAll(req, res, next){
        try{
            const data = await customerRepository.getAll()
            console.log(data)
            if (!data) return res.status(500).json({ message: 'Server error' })
            return res.json(data)
        }
        catch (e){
            next(e)
        }
    }

    static async editCustomer(req, res, next){
        try{
            const { id, inf } = req.body
            const data = await customerRepository.edit(id, inf)
            console.log(data)
            if (!data) return res.status(500).json({ message: 'Server error' })
            return res.json(data)
        }
        catch (e){
            next(e)
        }
    }
}