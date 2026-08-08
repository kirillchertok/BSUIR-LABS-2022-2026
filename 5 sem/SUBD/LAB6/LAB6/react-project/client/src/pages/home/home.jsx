import { useContext, useEffect, useState } from 'react'
import Header from '../../components/header/header'
import Main from '../../components/main/main'
import './home.css'
import DefaultLayout from '../default-layout/default-layout';
import { Context } from '../../store/store-context';
import { observer } from 'mobx-react-lite';

function Home() {
    const { store } = useContext(Context)
    const [orders, setOrders] = useState([])
    const [orderStatus, setOrderStatus] = useState('')
    const [adminAll, setAdminAll] = useState([])

    const [editOpen, setEditOpen] = useState(false)

    const [customerId, setCustomerId] = useState('')
    const [email, setEmail] = useState('')
    const [login, setLogin] = useState('')
    const [name, setName] = useState('')
    const [surname, setSurname] = useState('')
    const [profileId, setProfileId] = useState('')
    const [registrationDate, setRegistrationDate] = useState('')
    const [roleId, setRoleId] = useState('')

    const setId = (id) => {
        setCustomerId(id)
        const data = adminAll.filter(inf => inf.user_data.customer_id == id)[0].user_data
        setEmail(data.email)
        setLogin(data.login)
        setName(data.name)
        setSurname(data.surname)
        setProfileId(data.profile_id)
        setRegistrationDate(data.registration_date)
        setRoleId(data.role_id)
    }

    useEffect(() => {
        async function fetchDataAll() {
            const response = await store.getAllOrders()
            if(response){
                setOrders(response)
            }
        }

        async function fetchCustomers(){
            const response = await store.getCustomerOrders(parseInt(localStorage.getItem('id')))
            if(response){
                setOrders(response)
            }
        }

        async function fetchCustomersInf(){
            const response = await store.getAllCustomers()
            if(response){
                setAdminAll(response)
            }
        }

        if (localStorage.getItem('role') === 'admin' || localStorage.getItem('role') === 'worker'){
            fetchDataAll()
            if(localStorage.getItem('role') === 'admin'){
                fetchCustomersInf()
            }
        }
        else if (localStorage.getItem('role') === 'user'){
            fetchCustomers()
        }

    }, [store, ])

    return (
        <>
            <DefaultLayout>
                <h2>Confectionery</h2>
                { store.isAuth ? (
                    <>
                        {editOpen && (
                            <>
                                <label htmlFor="">Name</label>
                                <input type="text" value={name} onChange={(e) => setName(e.target.value)}/>
                                <br />
                                <br />
                                <label htmlFor="">Surname</label>
                                <input type="text" value={surname} onChange={(e) => setSurname(e.target.value)}/>
                                <br />
                                <br />
                                <label htmlFor="">Email</label>
                                <input type="text" value={email} onChange={(e) => setEmail(e.target.value)}/>
                                <br />
                                <br />
                                <label htmlFor="">Login</label>
                                <input type="text" value={login} onChange={(e) => setLogin(e.target.value)}/>
                                <br />
                                <br />
                                <label htmlFor="">Role id</label>
                                <input type="text" value={roleId} onChange={(e) => setRoleId(e.target.value)}/>
                                <br />
                                <p>Admin: 1, User: 2, Worker: 3</p>
                                <button
                                    onClick={ async () => {
                                        const response = await store.updateCustomer(customerId, email, login, name, surname, profileId, registrationDate, roleId)
                                    }}
                                >
                                    Edit
                                </button>
                                <button
                                    onClick={() => {
                                        setEditOpen(false)
                                    }}
                                >Close</button>
                            </>
                        )}
                        {localStorage.getItem('role') === 'admin' ? (
                            <>
                                <ul>
                                    {adminAll.map(inf => {
                                        return (
                                            <>
                                                <li>
                                                    <div>
                                                        <h3>Customer inf</h3>
                                                        <p>Customer: {inf.user_data.email}</p>
                                                        <p>Role: {inf.user_data.role_id}</p>
                                                    </div>
                                                    <div>
                                                        <h3>Last action inf</h3>
                                                        <p>Last action: {inf.last_action.action_name}</p>
                                                        <p>Time: {inf.last_action.action_date}</p>
                                                    </div>
                                                    <button onClick={() => {
                                                        setEditOpen(true)
                                                        setId(inf.user_data.customer_id)
                                                    }}>Edit inf</button>
                                                </li>
                                            </>
                                        )
                                    })}
                                </ul>
                            </>
                        ) : (
                            <>
                                <h3>Customer information</h3>
                                <ul>
                                    <li>Email: {store.user.email}</li>
                                    <li>Full Name: {store.user.name} {store.user.surname}</li>
                                    <li>Registration date: {store.user.registration_date}</li>
                                    <li>Address: {store.user.address}</li>
                                    <li>Birthday: {store.user.birthday}</li>
                                    <li>Phone number: {store.user.phone_number}</li>
                                </ul>
                            </>
                        )}
                        <h2>Orders</h2>
                        {localStorage.getItem('role') === 'admin' || localStorage.getItem('role') === 'worker' ? (
                            <>
                                <ul>
                                    {orders && (
                                        <>
                                            {orders.map((order) => {
                                                return(
                                                    <>
                                                        <li>
                                                            <div>
                                                                <p>Order id: {order.order_id}</p>
                                                                <p>Order date: {order.order_date}</p>
                                                                <p>Order sum: {order.order_sum}</p>
                                                                <p>Order status: {order.order_status}</p>
                                                                <p>Customer id: {order.customer_id}</p>
                                                                <br />
                                                                <div>
                                                                    <select value={orderStatus} onChange={(e) => setOrderStatus(e.target.value)}>
                                                                        <option value="">--Choose--</option>
                                                                        <option value="Processing">Processing</option>
                                                                        <option value="Shipped">Shipped</option>
                                                                        <option value="Completed">Completed</option>
                                                                    </select>
                                                                    <br />
                                                                    <button 
                                                                        onClick={async () => {
                                                                            if(orderStatus === '' || orderStatus === order.order_status) return
                                                                            const response = await store.changeStatus(orderStatus, parseInt(order.order_id))
                                                                            if (response){
                                                                                location.reload()
                                                                            }
                                                                        }}>
                                                                        Change status
                                                                    </button>
                                                                </div>
                                                            </div>
                                                        </li>
                                                    </>
                                                )
                                            })}
                                        </>
                                    )}
                                </ul>
                            </>
                        ) : (
                            <>
                                <ul>
                                {orders && (
                                    <>
                                        {orders.map((order) => {
                                            return (
                                                <>
                                                    <li>
                                                        <div>
                                                            <p>Order date: {order.order.order_date}</p>
                                                            <p>Order sum: {order.order.order_sum}</p>
                                                            <p>Order status: {order.order.order_status}</p>
                                                            <br />
                                                            <div>
                                                                <h3>Products in order</h3>
                                                                <ul>
                                                                    {order.products.map((product) => {
                                                                        return(
                                                                            <>
                                                                                <li>
                                                                                    <p>{product.product_name} * {product.amount}</p>
                                                                                </li>
                                                                            </>
                                                                        )
                                                                    })}
                                                                </ul>
                                                                <button
                                                                    onClick={async () => {
                                                                        const response = await store.cancelOrder(order.order.order_id);
                                                                        if (response){
                                                                            location.reload()
                                                                        }
                                                                    }}
                                                                    >
                                                                    Cancel
                                                                </button>
                                                            </div>
                                                        </div>
                                                    </li>
                                                </>
                                            )
                                        })}
                                    </>
                                )}
                                </ul>
                            </>
                        )}
                    </>
                ) : (
                    <>
                        <h3>You are not authorize</h3>
                    </>
                )}
            </DefaultLayout>
        </>
    )
}

export default observer(Home)