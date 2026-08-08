class Customer{
    constructor(
        {
            customer_id,
            login,
            password,
            email,
            name,
            surname,
            registration_date,
            role_id,
            profile_id
        }
    ){
        this.customer_id = customer_id
        this.login = login.trim()
        this.password = password.trim()
        this.email = email.trim()
        this.name = name.trim()
        this.surname = surname.trim()
        this.registration_date = registration_date
        this.role_id = role_id
        this.profile_id = profile_id
    }
}

export default Customer;