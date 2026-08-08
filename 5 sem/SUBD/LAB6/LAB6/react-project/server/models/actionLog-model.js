class ActionLog{
    constructor(
        {
            action_id,
            action_name,
            action_date,
            action_description,
            customer_id
        }
    ){
        this.action_id = action_id
        this.action_name = action_name.trim()
        this.action_date = action_date
        this.action_description = action_description.trim()
        this.customer_id = customer_id
    }
}

export default ActionLog