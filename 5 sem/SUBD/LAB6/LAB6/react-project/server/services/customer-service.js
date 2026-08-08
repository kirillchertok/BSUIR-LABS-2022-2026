import { repository } from "../repositories/customer-repository.js"


class CustomerService{
    static async getAll(){
        return await repository.getAll()
    }
}

export default CustomerService