class Product{
    constructor(
        {
            product_id,
            price,
            product_description,
            product_weight,
            amount_on_storehouse,
            receipt,
            category_id,
            product_name
        }
    ){
        this.product_name = product_name.trim()
        this.product_id = product_id
        this.price = price
        this.product_description = product_description.trim()
        this.product_weight = product_weight
        this.amount_on_storehouse = amount_on_storehouse
        this.receipt = receipt.trim()
        this.category_id = category_id
    }
}

export default Product