import { useContext, useEffect, useState } from "react"
import DefaultLayout from "../default-layout/default-layout"
import { Context } from "../../store/store-context"
import { observer } from "mobx-react-lite"

function Products(){
    const { store } = useContext(Context)
    const [render, setRender] = useState(false)
    const [products, setProducts] = useState([])
    const [filteredProducts, setFilteredProducts] = useState([])
    const [currentCategory, setCurrentCategory] = useState('All')
    const [categories, setCategories] = useState([])
    const [order, setOrder] = useState([])

    useEffect(() => {
        async function fetchData(){
            const response = await store.getAllProducts()
            if (response){
                setProducts(response.products)
                setFilteredProducts(response.products)
                setCategories(response.categories)
            }
        }

        fetchData()
    }, [store, ])

    return (
        <>
            <DefaultLayout>
                <h2 key={render}>Products</h2>
                {products ? (
                    <>
                        <p>Your order: {order.map(product => {
                            return `${products.filter(prd => prd.product_id === product.product_id)[0].product_name} * ${product.amount} `
                        })}</p>
                        <select value={currentCategory} onChange={(e) => {
                            if(e.target.value === 'All'){
                                setFilteredProducts(products)
                            }
                            else{
                                console.log(e.target.value)
                                setFilteredProducts(products.filter((product) => product.category_id == e.target.value))
                            }
                            setCurrentCategory(e.target.value)
                        }}>
                            <option value="All">All</option>
                            {categories.map((category) => {
                                return (
                                    <>
                                        <option value={category.category_id}>{category.category_name}</option>
                                    </>
                                )
                            })}
                        </select>
                        <ul>
                            {filteredProducts.map((product) => {
                                return (
                                    <>
                                        <li key={product.product_id}>
                                            <div>
                                                <h3>{product.product_name}</h3>
                                                <p>{product.price}$</p>
                                                <p>{product.product_description}</p>
                                                {localStorage.getItem('id') ? (
                                                    <>
                                                        <button onClick={() => {
                                                            let flag = false
                                                            order.map((prd) => {
                                                                if (prd.product_id === product.product_id){
                                                                    prd.amount++
                                                                    flag = true
                                                                }
                                                            })
                                                            if (!flag) order.push({
                                                                product_id: product.product_id,
                                                                price: product.price,
                                                                amount: 1
                                                            })
                                                            console.log(order)
                                                            setRender((prev) => !prev)
                                                        }}>
                                                            +
                                                        </button>
                                                        <button onClick={() => {
                                                            let index = -1
                                                            order.map((prd) => {
                                                                if (prd.product_id === product.product_id){
                                                                    prd.amount--
                                                                    if(prd.amount <= 0 ){
                                                                        index = prd.product_id
                                                                    }
                                                                }
                                                            })
                                                            if (index !== -1) setOrder(order.filter((ord) => index !== ord.product_id))
                                                            setRender((prev) => !prev)
                                                        }}>
                                                            -
                                                        </button>
                                                    </>
                                                ) : ""}
                                                {localStorage.getItem('role') === 'admin' && (
                                                    <>

                                                    </>
                                                )}
                                            </div>
                                        </li>
                                    </>
                                )
                            })}
                        </ul>
                        {localStorage.getItem('id') && order.length !== 0 ? (
                            <>
                                <button
                                    onClick={async () => {
                                        const response = await store.createOrder(parseInt(localStorage.getItem('id')), order)
                                        if (response){
                                            location.reload()
                                        }
                                    }}
                                    >
                                    Create Order
                                </button>
                            </>
                        ) : ""}
                    </>
                ) : (
                    <>
                        <p>Data is fetching...</p>
                    </>
                )}
            </DefaultLayout>
        </>
    )
}

export default observer(Products)