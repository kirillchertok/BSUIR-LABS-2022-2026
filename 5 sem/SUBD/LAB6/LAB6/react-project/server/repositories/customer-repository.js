import db from "../db/db.js";
import getCurrentDate from "../helpers/helpers.js";
import Customer from "../models/customer-model.js";
import { actionLogsRepository } from "./actionLog-repository.js";
import BaseModel from "./baseModel.js";
import { profileRepository } from "./profile-repository.js";
import { roleRepository } from "./role-repository.js";

class CustomerRepository extends BaseModel{
    constructor(){
        super('customers')
    }

    async login(login, password){
        console.log(login, password)
        const row = await db.query(`SELECT * FROM ${this.tableName} WHERE login = $1`, [login])
        if (!row) return null

        console.log('1')

        const customer = new Customer(row[0])

        console.log(customer)

        if(password !== customer.password) return null

        console.log('2')

        const profile = await profileRepository.findByCustomerId(customer.customer_id)
        const role = await roleRepository.getById(customer.role_id)
        
        const actionLog = await actionLogsRepository.login({ action_name: 'login', action_date: getCurrentDate(), action_description: `customer ${customer.email} log in` , customer_id: customer.customer_id})

        return { ...customer, ...profile, ...role }
    }

    async registration(customerData, profileData){
        const customerRow = await super.create(customerData)

        const profile = await profileRepository.create(profileData)
        const customer = new Customer(customerRow[0])

        const updatedC = await db.query(`UPDATE ${this.tableName} SET profile_id = ${profile.profile_id} WHERE customer_id = $1 RETURNING *`, [customer.customer_id])
        const updatedP = await db.query(`UPDATE ${this.tableName} SET customer_id = ${customer.customer_id} WHERE profile_id = $1 RETURNING *`, [profile.profile_id])

        const updatedC2 = new Customer(updatedC[0])

        const role = await roleRepository.getById(customer.role_id)

        return { ...customer, ...profile, ...role }
    }

    async logout(id){
        const rowC = await super.findById(id)
        const customer = new Customer(rowC[0])

        const actionLog = await actionLogsRepository.login({ action_name: 'logout', action_date: getCurrentDate(), action_description: `customer ${customer.email} log out` , customer_id: customer.customer_id})

        return { ...actionLog }
    }

    async getCustomerData(id){
        const rowC = await super.findById(id)
        const customer = new Customer(rowC[0])

        const profile = await profileRepository.findByCustomerId(customer.customer_id)
        const role = await roleRepository.getById(customer.role_id)

        return { ...customer, ...profile, ...role }
    }

    async getById(id){
        const row = await super.findById(id)
        return new Customer(row[0])
    }

    async edit(id, data){
        const row = await super.update(id, data)
        return new Customer(row[0])
    }

    async getAll(){
        const query = `
        SELECT
            c.customer_id,
            c.login,
            c.password,
            c.email,
            c.name,
            c.surname,
            c.registration_date,
            c.role_id,
            c.profile_id,
            al.action_id,
            al.action_name,
            al.action_date,
            al.action_description
        FROM Customers c
        LEFT JOIN LATERAL (
            SELECT
                al.action_id,
                al.action_name,
                al.action_date,
                al.action_description
            FROM Actionlogs al
            WHERE al.customer_id = c.customer_id
            ORDER BY al.action_date DESC
            LIMIT 1
        ) al ON true
        WHERE c.role_id != 1;
        `;
        const result = await db.query(query);
        const users = result.map(row => ({
            user_data: {
                customer_id: row.customer_id,
                login: row.login.trim(),
                email: row.email.trim(),
                name: row.name.trim(),
                surname: row.surname.trim(),
                registration_date: row.registration_date,
                role_id: row.role_id,
                profile_id: row.profile_id,
            },
            last_action: row.action_id
                ? {
                    action_id: row.action_id,
                    action_name: row.action_name,
                    action_date: row.action_date,
                    action_description: row.action_description,
                }
                : null,
        }));
        return users;
    }
}

const customerRepository = new CustomerRepository()

export {
    customerRepository
};