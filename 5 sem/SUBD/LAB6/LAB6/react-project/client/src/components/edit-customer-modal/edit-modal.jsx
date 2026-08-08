import { observer } from "mobx-react-lite"
import { useContext, useState } from "react"
import { Context } from "../../store/store-context"

function EditModal({customer_id, email, login, name, surname, profile_id, registration_date, role_id}){
    const { store } = useContext(Context)

    const [emailN, setEmail] = useState(email)
    const [loginN, setLogin] = useState(login)
    

    return (
        <>

        </>
    )
}

export default observer(EditModal)