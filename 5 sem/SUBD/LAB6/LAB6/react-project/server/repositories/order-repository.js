import db from "../db/db.js";
import getCurrentDate from "../helpers/helpers.js";
import Order from "../models/order-model.js";
import { actionLogsRepository } from "./actionLog-repository.js";
import BaseModel from "./baseModel.js";
import { customerRepository } from "./customer-repository.js";
import { orderProductRepository } from "./orderProduct-repository.js";
import { productRepository } from "./product-repository.js";

class OrderRepository extends BaseModel{
    constructor(){
        super('orders')
    }

    async create(orderData, customer_id){
        let orderSum = 0
        let orderIds = []
        let orderPrices = []
        let orderAmounts = []
        orderData.forEach(element => {
            orderSum += element.price * element.amount
            orderIds.push(element.product_id)
            orderPrices.push(element.price)
            orderAmounts.push(element.amount)
        });
        const res = await super.callProcedure('add_new_order', [customer_id, orderSum, orderIds, orderAmounts, orderPrices])
        return res
    }

    async cancel(id){
        const order = await this.getById(id)
        const update = await this.changeStatus(id, 'Canceled')
        const customer = await customerRepository.getById(order.customer_id)
        const row = await super.delete(id)
        const actionLog = await actionLogsRepository.login({ action_name: 'cancel order', action_date: getCurrentDate(), action_description: `customer ${customer.email} cancel order` , customer_id: customer.customer_id})
        return new Order(row[0])
    }

    async getAll(){
        const rows = await super.findAll()
        return rows.map(row => new Order(row));
    }

    async getById(id){
        const row = await super.findById(id)
        const orderDB = new Order(row[0])
        return orderDB
    }

    async changeStatus(id, current_status){
        const row = await db.query(`UPDATE orders SET order_status = $1 WHERE order_id = $2 RETURNING *`, [current_status, id])
        return new Order(row[0])
    }

    async getCustomers(customer_id){
        const query = `
        SELECT 
            o.order_id,
            o.order_date,
            o.order_sum,
            o.order_status,
            o.customer_id,
            JSON_AGG(
                JSON_BUILD_OBJECT(
                    'product_id', p.product_id,
                    'product_name', p.product_name,
                    'price', p.price,
                    'amount', op.amount,
                    'price_when_bought', op.price_when_bought
                )
            ) AS products
        FROM 
            orders o
        LEFT JOIN 
            order_products op ON o.order_id = op.order_id
        LEFT JOIN 
            products p ON op.product_id = p.product_id
        WHERE 
            o.customer_id = $1
        GROUP BY 
            o.order_id;
        `;
        const rows = await db.query(query, [customer_id]);
        return rows.map(row => ({
            order: {
                order_id: row.order_id,
                order_date: row.order_date,
                order_sum: row.order_sum,
                order_status: row.order_status,
                customer_id: row.customer_id,
            },
            products: row.products,
        }));
    }

    async getProductList(id){
        const orderProducts = await orderProductRepository.getList(id)
        console.log(orderProducts)

        const products = []
        orderProducts.forEach( async (orderProduct) => {
            const product = await productRepository.getById(orderProduct.product_id)
            console.log(product)
            products.push(product)
        })

        return products
    }

    async getSalesSummary(){
        const rows = await super.callFunction('get_sales_summary',)
        return rows
    }
}

const orderRepository = new OrderRepository()

export {
    orderRepository
}