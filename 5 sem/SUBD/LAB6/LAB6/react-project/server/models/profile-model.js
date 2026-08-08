class Profile{
    constructor(
        {
            profile_id,
            address,
            phone_number,
            birthday,
            gender,
            customer_id
        }
    ){
        this.profile_id = profile_id
        this.address = address.trim()
        this.phone_number = phone_number.trim()
        this.birthday = birthday
        this.gender = gender
        this.customer_id = customer_id
    }
}

export default Profile