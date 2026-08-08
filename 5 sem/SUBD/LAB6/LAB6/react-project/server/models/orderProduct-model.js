class OrderProduct{
    constructor(
        {
            order_product_id,
            amount,
            price_when_bought,
            product_id,
            order_id
        }
    ){
        this.order_product_id = order_product_id
        this.amount = amount
        this.price_when_bought = price_when_bought
        this.product_id = product_id
        this.order_id = order_id
    }
}

export default OrderProduct