import { makeAutoObservable } from "mobx";
import { IUser } from "../models/IUser";
import $api from "../http";
import { profile } from "console";

export default class Store{
    user = {} as IUser;
    isAuth = false;
    isOpenAuth = false;
    currentAuthOption = true

    constructor(){
        makeAutoObservable(this)
    }

    setIsOpenAuth(state: boolean){
        this.isOpenAuth = state
    }

    setCurrentAuthOption(state: boolean){
        this.currentAuthOption = state
    }

    setIsAuth(state: boolean){
        this.isAuth = state
    }

    setUser(user: IUser){
        this.user = user
    }

    getCustomDate() {
        const date = new Date();
      
        const year = date.getFullYear();
        const month = String(date.getMonth() + 1).padStart(2, '0');;
        const day = String(date.getDate()).padStart(2, '0');
      
        return `${year}-${month}-${day}`;
    }

    async login(login: string, password: string){
        try{
            const response = await $api.post('/login', { login, password }, { withCredentials: true })
            this.setUser(response.data)
            this.setIsAuth(true)
            localStorage.setItem('role', response.data.role_name)
            localStorage.setItem('id', response.data.customer_id)
            console.log(response.data)
            return response.data
        }
        catch (e){
            console.log(e)
        }
    }

    async registration(login: string, password: string, email: string, name: string, surname: string, address: string, phone_number: string, birthday: string, gender: boolean){
        try{
            const response = await $api.post('/registration', 
                {
                    customerData: {
                        login: login,
                        password: password,
                        email: email,
                        name: name,
                        surname: surname,
                        registration_date: this.getCustomDate(),
                        role_id: 2
                    },
                    profileData: {
                        address: address,
                        phone_number: phone_number,
                        birthday: birthday,
                        gender: gender
                    }
                }
                , { withCredentials: true })
            this.setUser(response.data)
            this.setIsAuth(true)
            localStorage.setItem('role', response.data.role_name)
            localStorage.setItem('id', response.data.customer_id)
            console.log(response.data)
            return response.data
        }
        catch (e){
            console.log(e)
        }
    }

    async logout(id: number){
        try{
            const response = await $api.post('/logout', { id }, { withCredentials: true })
            this.setUser({} as IUser)
            this.setIsAuth(false)
            localStorage.removeItem('role')
            localStorage.removeItem('id')
            return response.data
        }
        catch (e){
            console.log(e)
        }
    }

    async refresh(id: number){
        try{
            const response = await $api.post('/refresh', { id }, { withCredentials: true })
            this.setUser(response.data)
            this.setIsAuth(true)
            localStorage.setItem('role', response.data.role_name)
            localStorage.setItem('id', response.data.customer_id)
            console.log(response.data)
            return response.data
        }
        catch (e){
            console.log(e)
        }
    }

    async getAllProducts(){
        try{
            const response = await $api.get('/getAllProducts')
            console.log(response.data)
            return response.data
        }
        catch (e){
            console.log(e)
        }
    }

    async getAllOrders(){
        try{
            const response = await $api.get('/getAllOrders')
            console.log(response.data)
            return response.data
        }
        catch (e){
            console.log(e)
        }
    }

    async getCustomerOrders(id: number){
        try{
            const response = await $api.post('/getCustomersOrders', { id }, { withCredentials: true })
            console.log(response.data)
            return response.data
        }
        catch (e){
            console.log(e)
        }
    }

    async createOrder(customer_id: number ,orderData = []){
        try{
            const response = await $api.post('/createOrder', { customer_id, orderData }, { withCredentials: true })
            console.log(response.data)
            return response.data
        }
        catch (e){
            console.log(e)
        }
    }

    async changeStatus(currentStatus: string, id: number){
        try{
            const response = await $api.patch('/changeStatus', { currentStatus, id }, { withCredentials: true })
            console.log(response.data)
            return response.data
        }   
        catch(e){
            console.log(e)
        }
    }


    async cancelOrder(id: number){
        try{
            const response = await $api.post('/cancelOrder', { id }, { withCredentials: true })
            console.log(response.data)
            return response.data
        }
        catch(e){
            console.log(e)
        }
    }

    async getActionLogs(){
        try{
            const response = await $api.get('/getActionLogs')
            console.log(response.data)
            return response.data
        }
        catch(e){
            console.log(e)
        }
    }

    async getUserActionLogs(id: number){
        try{
            const response = await $api.post('/getCustomersActionLogs', { id }, { withCredentials: true })
            console.log(response.data)
            return response.data
        }
        catch (e){
            console.log(e)
        }
    }

    async createProduct(product_name: string, price: number, product_description: string, product_weight: number, amount_on_storehouse: number, receipt: number, category_id: number, selectedIngredients = []){
        try{
            const inf = {
                product_name: product_name,
                price: price,
                product_description: product_description, 
                product_weight: product_weight,
                amount_on_storehouse: amount_on_storehouse,
                receipt: receipt,
                category_id: category_id
            }
            const response = await $api.post('/createProduct', { inf, selectedIngredients }, { withCredentials: true })
            console.log(response.data)
            return response.data
        }
        catch (e){
            console.log(e)
        }
    }

    async updateProduct(id: number, product_name: string, price: number, product_description: string, product_weight: number, amount_on_storehouse: number, receipt: string, category_id: number){
        try{
            const inf = {
                product_name: product_name,
                price: price,
                product_description: product_description, 
                product_weight: product_weight,
                amount_on_storehouse: amount_on_storehouse,
                receipt: receipt,
                category_id: category_id
            }
            const response = await $api.post('/updateProduct', { id, inf }, { withCredentials: true })
            console.log(response.data)
            return response.data   
        }
        catch(e){
            console.log(e)
        }
    }

    async getProduct(id: number){
        try{
            const response = await $api.post('/getOneProduct', { id }, { withCredentials: true })
            console.log(response.data)
            return response.data
        }
        catch(e){
            console.log(e)
        }
    }

    async getPopularProducts(){
        try{
            const response = await $api.get('/popularProducts')
            console.log(response.data)
            return response.data
        }
        catch (e){
            console.log(e)
        }
    }

    async getProductsReceipt(){
        try{
            const response = await $api.get('/productsReceipt')
            console.log(response.data)
            return response.data
        }
        catch (e){
            console.log(e)
        }
    }

    async cookProduct(id: number){
        try{
            const response = await $api.post('/cookProduct', { id }, { withCredentials: true })
            console.log(response.data)
            return response.data
        }
        catch (e){
            console.log(e)
        }
    }

    async getAllCustomers(){
        try{
            const response = await $api.get('/getAll')
            console.log(response.data)
            return response.data
        }
        catch (e){
            console.log(e)
        }
    }

    async updateCustomer(id: number, email: string, login: string, name: string, surname: string, profileId: number, registrationDate: string, roleId: number){
        try{
            const inf = {
                email: email,
                login: login, 
                name: name,
                surname: surname,
                profile_id: profileId,
                registration_date: registrationDate,
                role_id: roleId
            }
            const response = await $api.post('/updateCustomer', { id, inf }, { withCredentials: true })
            console.log(response.data)
            return response.data   
        }
        catch (e){
            console.log(e)
        }
    }

    async getSalesSummary(){
        try{
            const response = await $api.get('/getSalesSummary')
            console.log(response.data)
            return response.data   
        }
        catch(e){
            console.log(e)
        }
    }

    async getIngredients(){
        try{
            const response = await $api.get('/getIngredients')
            console.log(response.data)
            return response.data   
        }
        catch(e){
            console.log(e)
        }
    }

    async createIngredient(name: string, amount: number){
        try{
            const inf = {
                ingredient_name: name,
                amount_on_storehouse: amount
            }
            const response = await $api.post('/createIngredient', { inf }, { withCredentials: true })
            console.log(response.data)
            return response.data   
        }
        catch(e){
            console.log(e)
        }
    }
}