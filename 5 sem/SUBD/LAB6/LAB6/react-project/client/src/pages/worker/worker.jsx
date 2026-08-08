import { observer } from "mobx-react-lite"
import { useContext, useEffect, useState } from "react"
import { Context } from "../../store/store-context"
import DefaultLayout from "../default-layout/default-layout"

function Worker(){
    const { store } = useContext(Context)
    const [data, setData] = useState([])

    useEffect(() => {
        async function fetchData(){
            const response = await store.getProductsReceipt()
            if (response){
                setData(response)
            }
        }
        fetchData()

    }, [store, ])

    return (
        <>
            <DefaultLayout>
                <ul>
                    {data && (
                        <>
                            {data.map((inf) => {
                                return (
                                    <>
                                        <li>
                                            <div>
                                                <h3>{inf.productData.productName}</h3>
                                                <p>Receipt: {inf.productData.receipt}</p>
                                                <ul>
                                                    {inf.ingredientsData.map(ingredient => {
                                                        return (
                                                            <>
                                                                <li>{ingredient.ingredientData.ingredientName} * {ingredient.ingredientQuantity}</li>
                                                            </>
                                                        )
                                                    })}
                                                    {inf.ingredientsData.length === 0 && (
                                                        <>
                                                            <p>There is no added ingredients</p>
                                                        </>
                                                    )}
                                                </ul>
                                                <br />
                                                <button
                                                    onClick={async () => {
                                                        const response = await store.cookProduct(parseInt(inf.productData.productId))
                                                    }}
                                                    >
                                                    Cook
                                                </button>
                                            </div>
                                        </li>
                                    </>
                                )
                            })}
                        </>
                    )}
                </ul>
            </DefaultLayout>
        </>
    )
}

export default observer(Worker)