class Ingredient{
    constructor(
        {
            ingredient_id,
            amount_on_storehouse,
            ingredient_name
        }
    ){
        this.ingredient_id = ingredient_id
        this.amount_on_storehouse = amount_on_storehouse
        this.ingredient_name = ingredient_name.trim()
    }
}

export default Ingredient