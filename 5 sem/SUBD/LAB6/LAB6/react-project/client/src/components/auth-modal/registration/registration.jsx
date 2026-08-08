import {observer} from "mobx-react-lite";
import './registration.css'
import { useContext, useState } from "react";
import { Context } from "../../../store/store-context";

function Registration() {
    const { store } = useContext(Context)
    const [login, setLogin] = useState('')
    const [password, setPassword] = useState('');
    const [email, setEmail] = useState('')
    const [name, setName] = useState('')
    const [surname, setSurname] = useState('')
    const [address, setAddress] = useState('')
    const [phone_number, setPhoneNumber] = useState('')
    const [birthday, setBirthday] = useState('')
    const [gender, setGender] = useState(false)


    const handleRegistration = async () => {
        console.log(login)
        console.log(password)
        const res = await store.registration(login, password)
        if (res){
            store.setIsOpenAuth(false)
        }
    }

    return (
        <>
            <h2 className='auth-headers'>Registration</h2>
            <div>
                <label htmlFor="login-input">Login</label>
                <input 
                    type="text" 
                    placeholder='Enter login' 
                    id='reg-login-input' 
                    className="auth-inputs"
                    value={login}
                    onChange={(e) => setLogin(e.target.value)}
                    />
            </div>
            <div>
                <label htmlFor="reg-password-input">Password</label>
                <input 
                    type="password" 
                    placeholder='Enter password' 
                    id='reg-password-input' 
                    className="auth-inputs"
                    value={password}
                    onChange={(e) => setPassword(e.target.value)}
                    />
            </div>
            <div>
                <label htmlFor="reg-password-confirm-input">Email</label>
                <input 
                    type="text" 
                    placeholder='Enter email' 
                    id='reg-password-confirm-input' 
                    className="auth-inputs"
                    value={email}
                    onChange={(e) => setEmail(e.target.value)}
                    />
            </div>
            <div>
                <label htmlFor="reg-password-confirm-input">Name</label>
                <input 
                    type="text" 
                    placeholder='Enter name' 
                    id='reg-password-confirm-input' 
                    className="auth-inputs"
                    value={name}
                    onChange={(e) => setName(e.target.value)}
                    />
            </div>
            <div>
                <label htmlFor="reg-password-confirm-input">Surname</label>
                <input 
                    type="text" 
                    placeholder='Enter surname' 
                    id='reg-password-confirm-input' 
                    className="auth-inputs"
                    value={surname}
                    onChange={(e) => setSurname(e.target.value)}
                    />
            </div>
            <div>
                <label htmlFor="reg-password-confirm-input">Address</label>
                <input 
                    type="text" 
                    placeholder='Enter address' 
                    id='reg-password-confirm-input' 
                    className="auth-inputs"
                    value={address}
                    onChange={(e) => setAddress(e.target.value)}
                    />
            </div>
            <div>
                <label htmlFor="reg-password-confirm-input">Phone</label>
                <input 
                    type="password" 
                    placeholder='Enter phone number' 
                    id='reg-password-confirm-input' 
                    className="auth-inputs"
                    value={phone_number}
                    onChange={(e) => setPhoneNumber(e.target.value)}
                    />
            </div>
            <div>
                <label htmlFor="reg-password-confirm-input">Birthday</label>
                <input 
                    type="text" 
                    placeholder='Enter birthday date' 
                    id='reg-password-confirm-input' 
                    className="auth-inputs"
                    value={birthday}
                    onChange={(e) => setBirthday(e.target.value)}
                    />
            </div>
            <div>
                <label htmlFor="reg-password-confirm-input">Gender</label>
                <input 
                    type="checkbox" 
                    placeholder='Enter birthday date' 
                    id='reg-password-confirm-input' 
                    className="auth-inputs"
                    value={gender}
                    onChange={(e) => setGender(e.target.value)}
                    />
            </div>
            <button onClick={() => handleRegistration()}>Registrate</button>
            <p className='auth-links' onClick={() => store.setCurrentAuthOption(true)}>Already have an account? Login</p>
        </>
    )
}

export default observer(Registration)