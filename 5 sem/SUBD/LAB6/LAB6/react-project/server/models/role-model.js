class Role{
    constructor(
        {
            role_id,
            role_name,
            role_description
        }
    ){
        this.role_id = role_id
        this.role_name = role_name.trim()
        this.role_description = role_description.trim()
    }

}

export default Role