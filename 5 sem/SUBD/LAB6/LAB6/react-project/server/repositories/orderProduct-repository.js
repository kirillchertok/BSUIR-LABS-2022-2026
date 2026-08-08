import db from "../db/db.js";
import OrderProduct from "../models/orderProduct-model.js";
import BaseModel from "./baseModel.js";

class OrderProductRepository extends BaseModel{
    constructor(){
        super('order_products')
    }

    async create(data){
        const row = await super.create(data)
        return new OrderProduct(row[0])
    }

    async getList(order_id){
        const rows = await db.query(`SELECT * FROM ${this.tableName} WHERE order_id = $1`, [order_id])
        return rows.map(row => new OrderProduct(row))
    }
}

const orderProductRepository = new OrderProductRepository()

export {
    orderProductRepository
}