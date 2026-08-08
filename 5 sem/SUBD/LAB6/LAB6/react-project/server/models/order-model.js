class Order{
    constructor(
        {
            order_id,
            order_date,
            order_sum,
            order_status,
            customer_id
        }
    ){
        this.order_id = order_id
        this.order_date = order_date
        this.order_sum = order_sum
        this.order_status = order_status.trim()
        this.customer_id = customer_id
    }
}

export default Order