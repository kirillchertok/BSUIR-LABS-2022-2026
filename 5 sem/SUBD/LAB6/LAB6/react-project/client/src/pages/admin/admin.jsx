import { observer } from "mobx-react-lite"
import DefaultLayout from "../default-layout/default-layout"
import { useEffect, useState } from "react"
import store, { Context } from "../../store/store-context"
import { useContext } from "react"

function Admin(){
    const { store } = useContext(Context)

    const [id, setId] = useState(0)
    const [name, setName] = useState('')
    const [price, setPrice] = useState(0)
    const [description, setDescription] = useState('')
    const [weight, setWeight] = useState(0)
    const [amount, setAmount] = useState(0)
    const [receipt, setReceipt] = useState('')
    const [categoryId, setCategoryId] = useState(0)

    const [ingredients, setIngredients] = useState([])
    const [selectedIngredients, setSelectedIngredients] = useState([]);

    const [actions, setActions] = useState([])
    const [filterId, setFilterId] = useState(0)
    const [filteredActions, setFilteredActions] = useState([])

    const [popular, setPopular] = useState([])
    const [summary, setSummary] = useState({})

    const [ingredientName, setIngredientName] = useState('')
    const [amountOnStoreHouse, setAmountOnStoreHouse] = useState(0)

    const handleAmountChange = (id, amount) => {
        setSelectedIngredients(prevState => {
            const existingIngredient = prevState.find(item => item.id === id);

            if (amount > 0) {
                if (existingIngredient) {
                    return prevState.map(item =>
                        item.id === id ? { ...item, amount: parseInt(amount, 10) } : item
                    );
                } else {
                    return [...prevState, { id, amount: parseInt(amount, 10) }];
                }
            } else {
                return prevState.filter(item => item.id !== id);
            }
        });
    };

    useEffect(() => {
        async function fetchData(){
            const response = await store.getActionLogs()
            if (response){
                setActions(response)
                setFilteredActions(response)
            }
        }

        async function fetchPopular(){
            const response = await store.getPopularProducts()
            if (response){
                setPopular(response)
            }
        }

        async function fetchSummary(){
            const response = await store.getSalesSummary()
            if (response){
                setSummary(response[0])
            }
        }

        async function fetchIngredients(){
            const response = await store.getIngredients()
            if (response){
                setIngredients(response)
            }
        }

        fetchIngredients()
        fetchSummary()
        fetchPopular()
        fetchData()
    }, [store, ])

    return (
        <>
            <DefaultLayout>
                <h2>Admin page</h2>
                <div>
                    <h3>Create/Edit</h3>
                    <label htmlFor="">Name</label>
                    <input type="text" value={name} onChange={(e) => setName(e.target.value)}/>
                    <br />
                    <br />
                    <label htmlFor="">Price</label>
                    <input type="number" value={price} onChange={(e) => setPrice(e.target.value)}/>
                    <br />
                    <br />
                    <label htmlFor="">Description</label>
                    <input type="text" value={description} onChange={(e) => setDescription(e.target.value)}/>
                    <br />
                    <br />
                    <label htmlFor="">Weight</label>
                    <input type="number" value={weight} onChange={(e) => setWeight(e.target.value)}/>
                    <br />
                    <br />
                    <label htmlFor="">Amount</label>
                    <input type="number" value={amount} onChange={(e) => setAmount(e.target.value)}/>
                    <br />
                    <br />
                    <label htmlFor="">Receipt</label>
                    <input type="text" value={receipt} onChange={(e) => setReceipt(e.target.value)}/>
                    <br />
                    <br />
                    <label htmlFor="">CategoryId</label>
                    <input type="number" value={categoryId} onChange={(e) => setCategoryId(e.target.value)}/>
                    <br />
                    <br />
                    {ingredients && (
                        <>
                            {ingredients.map(ingredient => {
                                return (
                                    <>
                                        <span>{ingredient.ingredient_name}</span>
                                        <input
                                            type="number"
                                            min="0"
                                            placeholder="Количество"
                                            onChange={e =>
                                                handleAmountChange(ingredient.ingredient_id, e.target.value)
                                            }
                                        />
                                        
                                    </>
                                )
                            })}
                        </>
                    )}
                </div>
                <div>
                    <h4>Choose product to edit</h4>
                    <input type="number" value={id} onChange={(e) => setId(e.target.value)}/>
                    <button
                        onClick={ async () => {
                            const response = await store.getProduct(id)
                            if(response){
                                setName(response.product_name)
                                setDescription(response.product_description)
                                setPrice(response.price)
                                setWeight(response.product_weight)
                                setReceipt(response.receipt)
                                setCategoryId(response.category_id)
                            }
                        }}
                    >Find</button>
                </div>
                <br />
                <button
                    onClick={async () => {
                        if (!ingredients) return
                        console.log(selectedIngredients)
                        // const response = await store.createProduct(name, price, description, weight, amount, receipt, categoryId)
                    }}
                >Create</button>
                <button
                    onClick={async () => {
                        const response = await store.updateProduct(id, name, price, description, weight, amount, receipt, categoryId)
                    }}
                >Edit</button>
                <button
                    onClick={async () => {
                        const response = 123
                    }}
                >
                    Delete
                </button>

                <ul>
                    { actions && (
                        <>
                            {filteredActions.map((action) => {
                                return (
                                    <>
                                        <li>
                                            <div>
                                                <p>{action.action_name}</p>
                                                <p>{action.action_date}</p>
                                                <p>{action.action_description}</p>
                                                <p>{action.customer_id}</p>
                                            </div>
                                        </li>
                                    </>
                                )
                            })}
                        </>
                    ) }
                </ul>
                <div>
                    <label htmlFor="">Enter customer Id</label>
                    <input type="number" value={filterId} onChange={(e) => setFilterId(e.target.value)}/>
                    <br />
                    <button
                        onClick={() => {
                            setFilteredActions(actions.filter((action) => action.customer_id == filterId))
                        }}
                        >
                        Filter
                    </button>
                    <button
                        onClick={() => {
                            setFilteredActions(actions)
                        }}
                    >
                        Remove filter
                    </button>
                </div>
                <br />
                <div>
                    <h3>Crete Ingredient</h3>
                    <label htmlFor="">Name</label>
                    <input type="text" value={ingredientName} onChange={(e) => setIngredientName(e.target.value)}/>
                    <br />
                    <br />
                    <label htmlFor="">Amount</label>
                    <input type="number" value={amountOnStoreHouse} onChange={(e) => setAmountOnStoreHouse(e.target.value)}/>
                    <br />
                    <br />
                    <button 
                        onClick={ async () => {
                            const response = await store.createIngredient(ingredientName, amountOnStoreHouse)
                        }}
                        >
                        Create
                    </button>
                </div>
                <br />
                <div>
                    <h3>Popular products</h3>
                    {popular && (
                        <>
                            {popular.map(p => {
                                return (
                                    <>
                                        <hr />
                                        <p>Product name: {p.product_name}</p>
                                        <p>Order count: {p.order_count}</p>
                                        <hr />
                                    </>
                                )
                            })}
                        </>
                    )}
                    <br />
                    <h3>Sales summary</h3>
                    {summary && (
                        <>
                            <p>Average check: {summary.average_check}</p>
                            <p>Total orders: {summary.total_orders}</p>
                            <p>Total sales: {summary.total_sales}</p>
                        </>
                    )}
                </div>
            </DefaultLayout>
        </>
    )
}

export default observer(Admin)