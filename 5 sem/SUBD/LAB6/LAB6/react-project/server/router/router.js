import Router from 'express'
import CustomerController from '../controllers/customer-controller.js'
import ProductController from '../controllers/product-controller.js'
import OrderController from '../controllers/order-controller.js'
import ActionController from '../controllers/action-controller.js'
import IngredientController from '../controllers/ingredient-controller.js'

const router = new Router()

router.post('/login', CustomerController.login)
router.post('/registration', CustomerController.registration)
router.post('/refresh', CustomerController.refresh)
router.post('/logout', CustomerController.logout)
router.get('/getAll', CustomerController.getAll)
router.post('/updateCustomer', CustomerController.editCustomer)

router.get('/getAllProducts', ProductController.getAll)
router.post('/createProduct', ProductController.create)
router.post('/updateProduct', ProductController.edit)
router.post('/getOneProduct', ProductController.getOne)
router.get('/productsReceipt', ProductController.getProductWithIngredients)
router.post('/cookProduct', ProductController.cookProduct)
router.get('/popularProducts', ProductController.getPopular)

router.get('/getAllOrders', OrderController.getAll)
router.post('/getCustomersOrders', OrderController.getCustomers)
router.post('/createOrder', OrderController.createOrder)
router.patch('/changeStatus', OrderController.changeStatus)
router.post('/cancelOrder', OrderController.cancel)
router.get('/getSalesSummary', OrderController.getSalesSummary)

router.get('/getActionLogs', ActionController.getAll)

router.get('/getIngredients', IngredientController.getAll)
router.post('/createIngredient', IngredientController.create)

export default router