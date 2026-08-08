from django.http import Http404
from translate import Translator
from datetime import datetime, timezone
from django.shortcuts import render,redirect
from calendar import month
from django.views import View
from main.infrastracture.data_validators import *
from .services.authService import *
from .services.modelsServices.customerService import *
from .services.modelsServices.employeeService import *
from .services.modelsServices.orderService import *
from .services.modelsServices.productService import *
from .services.modelsServices.productTypeService import *
from .services.modelsServices.discountService import *
from .services.adminService import AdminService
from .services.apiService import ApiService
from .repositories.newsRepository import NewsRepository
from .services.modelsServices.partnersService import PartnerService
from .services.modelsServices.aboutCompanyService import AboutCompanyService
from .services.modelsServices.newsService import NewsService
from .services.modelsServices.qaService import QaService
from .services.modelsServices.employeeInformationService import EmployeeInforamtionService
from .services.modelsServices.privacyPolicyService import PrivacyPolicyService
from .services.modelsServices.vacanciesService import VacanciesService
from .services.modelsServices.feedbackService import FeedbackService
from django.http import JsonResponse
import json
from django.core.serializers.json import DjangoJSONEncoder

from .forms import SignInForm, SignUpForm, UpdateInfForm, OrderForm, NewProductForm, AddDiscountForm, FeedBackForm, AddEmployeeForm

def index(request):
    last_news = NewsRepository.get_all().last()
    partners = PartnerService.get_all()
    return render(request, 'main/index.html', {
        'last_news': last_news,
        'partners': partners,
        'role': request.session.get('role')
    })

class SignInView(View):
    def get(self, request):
        if request.session.get('role') is not None and request.session.get('role') != '':
            return redirect('account')
        else:
            form = SignInForm()
            return render(request, 'main/login.html', {
                'form': form,
                'role': request.session.get('role')
            })
        
    def post(self, request):
        form = SignInForm(request.POST)
        if form.is_valid():
            try:
                print('hello')
                user, role = AuthService.sign_in(form.data['email'], form.data['password'])
                if user is None:
                    form.add_error(None, 'Пользователь не найден')
                else:
                    request.session['role'] = role
                    request.session['user'] = user.email
                    request.session.modified = True
                    return redirect('account')
            except:
                form.add_error(None, 'Ошибка входа')
        return render(request, 'main/login.html', {
                'form': form,
                'role': request.session.get('role')
            }) 
        
class SignUpView(View):
    def get(self, request):
        if request.session.get('role') is not None and request.session.get('role') != '':
            return redirect('account')
        else:
            form = SignUpForm(initial={
                'phone':'+37529'
            })
            return render(request, 'main/registration.html', {
                'form': form,
                'role': request.session.get('role')
            })
        
    def post(self, request):
        form = SignUpForm(request.POST)
        if form.is_valid():
            try:
                user, role = AuthService.sign_up(form.data['name'], form.data['phone'], form.data['email'], form.data['password'])
                if user is None:
                    form.add_error(None, 'Ошибка регистрации')
                else:
                    request.session['role'] = role
                    request.session['user'] = user.email
                    request.session.modified = True
                    return redirect('account')
            except:
                form.add_error(None, 'Ошибка регистрации')
        return render(request, 'main/login.html', {
                'form': form,
                'role': request.session.get('role')
            })  

class LogOutView(View):
    def get(self, request):
        request.session.clear()
        session_validator(request.session)
        return redirect('main')

class AccountView(View):
    def get_user_data(self, request):
        try:
            email = request.session.get('user')
            role = request.session.get('role')
            if response_validator(email, request):
                return None, None, None
            user_data = CustomerService.get_one_user_by_email(email) if role == 'user' else EmployeeService.get_one_employee_by_email(email)
            if response_validator(user_data, request):
                return None, None, None
            if role == 'user':
                user_orders = OrderService.get_all_users_orders(user_data)
                if response_validator(user_orders, request):
                    return None, None, None
            datetime_utc = datetime.now(timezone.utc)
            datetime_local = datetime_utc.astimezone()
            user_orders = user_orders if role == 'user' else OrderService.get_all_orders()
            full_user_inf = {
                'name': user_data.name,
                'email': user_data.email,
                'phone': user_data.phone,
                'orders': user_orders,
                'time_inf': {
                    'timezone': str(datetime_local.tzinfo).split(" ")[0],
                    'date_utc': datetime_utc.strftime('%d/%m/%Y %H:%M'),
                    'date_local': datetime_local.strftime('%d/%m/%Y %H:%M'),
                    'calendar': month(datetime_local.year, datetime_local.month)
                } 
            }
            return user_data, role, full_user_inf
        except:
            return None, None, None

    def get(self, request):
        user_data, role, full_user_inf = self.get_user_data(request)
        user_ip = ApiService.get_user_ip()['ip']
        if response_validator(user_data, request):
            print('axuel?')
            return redirect('main')
        return render(request, 'main/account.html',{
            'form': None,
            'role': role,
            'user': full_user_inf,
            'ip': user_ip
        })    

    def post(self, request):
        user_data, role, full_user_inf = self.get_user_data(request)
        if response_validator(user_data, request):
            return redirect('main')
        if request.POST.get('action') == 'editUserInf':
            form = UpdateInfForm(initial={
                'name': user_data.name,
                'phone': user_data.phone,
                'email': user_data.email
            })
            return render(request, 'main/account.html',{
                'form': form,
                'role': role,
                'user': full_user_inf
            })
        if request.POST.get('action') == 'closeChangeField':
            return render(request, 'main/account.html',{
                'form': None,
                'role': role,
                'user': full_user_inf
            })
        form = UpdateInfForm(request.POST)
        if form.is_valid():
            try:
                if role == 'user':
                    updated_user = CustomerService.update_user_inf(user_data.email, form.data['name'], form.data['phone'], form.data['email'], form.data['password'])
                else:
                    updated_user = EmployeeService.update_employee_inf(user_data.email, form.data['name'], form.data['phone'], form.data['email'], form.data['password'])
                if updated_user is not None:
                    request.session['user'] = updated_user.email
                    request.session.save()
                    return redirect('account')
                else:
                    form.add_error(None, 'Ошибка редактирования')
            except:
                form.add_error(None, 'Ошибка редактирования')
        else:
            return render(request, 'main/account.html',{
                'form': None,
                'role': role,
                'user': full_user_inf
            })
        
class AllProductsView(View):
    def get_all(self):
        try:
            return ProductService.get_all_py_param('price')
        except:
            return None
        
    def get(self, request):
        if request.session.get('role') is None or request.session.get('role') == '':
            return redirect('sign-in')
        else:
            products = self.get_all()
            for product in products:
                product.description = product.description.split('\n')[0]
            if response_validator(products, request):
                return redirect('main')
            return render(request, 'main/products.html', {
                'form': None,
                'role': request.session.get('role'),
                'products': products
            })
        
    def post(self, request):
        if request.session.get('role') is None or request.session.get('role') == '':
            return redirect('sign-in')
        else:
            if request.session.get('role') == 'user':
                if request.POST.get('action').split()[0] == 'add-product':
                    id = request.POST.get('action').split()[1]
                    name = request.POST.get('action').split()[2]
                    product = ProductService.get_one_product_by_id(id)
                    if request.session.get(f'{id}+Order') is None:
                        request.session[f'{id}+Order'] = {'name': name, 'id': id, 'amount': 1}
                    else:
                        amount = request.session.get(f'{id}+Order')['amount']
                        if product.amount < amount + 1:
                            return redirect('products')
                        request.session[f'{id}+Order'] = {'name': name, 'id': id, 'amount': amount + 1}
                    request.session.modified = True
                    return redirect('products')
                elif request.POST.get('action').split()[0] == 'delete-product':
                    id = request.POST.get('action').split()[1]
                    name = request.POST.get('action').split()[2]
                    if request.session.get(f'{id}+Order') is not None:
                        amount = request.session.get('{id}+Order')['amount']
                        if amount != 1:
                            request.session[f'{id}+Order'] = {'name': name, 'id': id, 'amount': amount - 1}
                        else: 
                            request.session[f'{id}+Order'] = None
                    request.session.modified = True
                    return redirect('products')
            if request.session.get('role') != 'admin':
                return redirect('products')
            if request.POST.get('action') == 'create':
                form = NewProductForm()
                return render(request, 'main/products.html', {
                'form': form,
                'role': request.session.get('role'),
                'products': None
                })
            form = NewProductForm(request.POST)
            if form.is_valid():
                try:
                    description = form.data['smallDescription'] + '\n' + form.data['mainDescription']
                    product = ProductService.create_product(form.data['name'], float(form.data['price']), description, int(form.data['amount']), form.data['type'])
                    if product is not None:
                        return redirect('products')
                    else:
                        form.add_error(None, 'Ошибка создания')
                except:
                    form.add_error(None, 'Ошибка создания')
            return render(request, 'main/products.html', {
                'form': form,
                'role': request.session.get('role'),
                'products': None
                })

class FilteredProductsView(View):
    def get_filtered(self, id):
        try:
            type = ProductTypeService.get_one_type_by_id(id)
            return ProductService.get_all_products_by_type(type.type)
        except:
            return None
        
    def get(self, request, type):
        if request.session.get('role') is None or request.session.get('role') == '':
            return redirect('sign-in')
        else:
            products = self.get_filtered(id=type)
            for product in products:
                product.description = product.description.split('\n')[0]
            if response_validator(products, request):
                return redirect('main')
            return render(request, 'main/products.html', {
                'form': None,
                'role': request.session.get('role'),
                'products': products
            })
        
    def post(self):
        pass

class ProductDetailView(View):
    def get_product_by_id(self, id):
        return ProductService.get_one_product_by_id(id)
    
    def get(self, request, id):
        if request.session.get('role') is None or request.session.get('role') == '':
            return redirect('main')
        product = self.get_product_by_id(id)
        if response_validator(product, request):
            return Http404('Продукт не найдена')
        return render(request, 'main/product-detail.html', {
            'form': None,
            'role': request.session.get('role'),
            'product': product
        })

    def post(self, request, id):
        if request.session.get('role') is None or request.session.get('role') == '':
            return redirect('sign-in')
        else:
            if request.session.get('role') != 'admin':
                return redirect('products')
            if request.POST.get('action') == 'update':
                product = self.get_product_by_id(id)
                smallDescription = product.description.split('\n')[0]
                mainDescription = product.description.split('\n')[1]
                form = NewProductForm(initial={
                    'name': product.name,
                    'price': product.price,
                    'amount': product.amount,
                    'smallDescription': smallDescription,
                    'mainDescription': mainDescription,
                    'type': product.type.type
                })
                return render(request, 'main/products.html', {
                'form': form,
                'role': request.session.get('role'),
                'products': None
                })
            form = NewProductForm(request.POST)
            if form.is_valid():
                try:
                    description = form.data['smallDescription'] + '\n' + form.data['mainDescription']
                    product = ProductService.update_product(int(id),form.data['name'], float(form.data['price']), description, int(form.data['amount']), form.data['type'])
                    if product is not None:
                        return redirect('products')
                    else:
                        form.add_error(None, 'Ошибка создания')
                except:
                    form.add_error(None, 'Ошибка создания')
            return render(request, 'main/products.html', {
                'form': form,
                'role': request.session.get('role'),
                'products': None
                })

class TypesView(View):
    def get_types_data(self, request):
        try:
            types = ProductTypeService.get_all_types()
            if response_validator(types, request):
                return None
            types_data = list()
            for type in types:
                products = ProductService.get_all_products_by_type(type.type)
                if response_validator(products, request):
                    return None
                types_data.append({
                    'type': type,
                    'type_products': products[:2]
                })
            return types_data
        except:
            return None

    def get(self, request):
        if request.session.get('role') is None or request.session.get('role') == '':
            return redirect('sign-in')
        else:
            types_data = self.get_types_data(request)
            if response_validator(types_data, request):
                return redirect('main')
            return render(request, 'main/types.html', {
                'form': None,
                'role': request.session.get('role'),
                'types_data': types_data
            })

    def post(self, request):
        pass

class CodesView(View):
    def get(self, request):
        codes = DiscountService.get_all_discounts_by_param('amount')
        if codes is None:
            return redirect('main')
        else:
            return render(request, 'main/discounts.html', {
                'form': None,
                'codes': codes,
                'role': request.session.get('role')
            })

    def post(self, request):
        if request.session.get('role') is None or request.session.get('role') == '':
            return redirect('sign-in')
        else:
            if request.session.get('role') != 'admin':
                return redirect('codes')
            if request.POST.get('action') == 'create':
                form = AddDiscountForm()
                return render(request, 'main/discounts.html', {
                'form': form,
                'codes': None,
                'role': request.session.get('role')
                })
            form = AddDiscountForm(request.POST)
            if form.is_valid():
                try:
                    discount = DiscountService.add_discount(form.data['code'], int(form.data['amount']))
                    if discount is not None:
                        return redirect('codes')
                    else:
                        form.add_error(None, 'Ошибка создания')
                except:
                    form.add_error(None, 'Ошибка создания')
            return render(request, 'main/discounts.html', {
                'form': form,
                'codes': None,
                'role': request.session.get('role')
                })

class ChangeCodeStatusView(View):
    def get(self, request, id):
        if request.session.get('role') != 'admin':
            return redirect('codes')
        discount = DiscountService.change_discount_status(id)
        if response_validator(discount, request):
            return redirect('main')
        else:
            return redirect('codes')

    def post(self, request, id):
        pass

class CreateOrderView(View):
    def get(self, request):
        if request.session.get('role') is None or request.session.get('role') == '':
            return redirect('sign-in')
        else:
            form = OrderForm()
            order = []
            amount_of_money = 0
            for key in request.session.keys():
                if '+Order' in key and request.session.get(key) is not None:
                    id = key.split('+')[0]
                    amount = request.session.get(f'{id}+Order')['amount']
                    product = ProductService.get_one_product_by_id(id)
                    product.amount = amount
                    amount_of_money += (product.price * amount)
                    order.append(product)
            return render(request, 'main/create-order.html', {
                'form': form,
                'order': order,
                'role': request.session.get('role'),
                'full_price': amount_of_money,
            })

    def post(self, request):
        email = request.session.get('user')
        role = request.session.get('role')
        if response_validator(email, request) or role != 'user':
            return redirect('main')
        if request.POST.get('action') and request.POST.get('action').split()[0] == 'add-product':
            id = request.POST.get('action').split()[1]
            name = request.POST.get('action').split()[2]
            amount = request.session.get(f'{id}+Order')['amount']
            request.session[f'{id}+Order'] = {'name': name, 'id': id, 'amount': amount + 1}
            request.session.modified = True
            return self.get(request)
        elif request.POST.get('action') and request.POST.get('action').split()[0] == 'delete-product':
            id = request.POST.get('action').split()[1]
            name = request.POST.get('action').split()[2]
            if request.session.get(f'{id}+Order') is not None:
                amount = request.session.get(f'{id}+Order')['amount']
                if amount != 1:
                    request.session[f'{id}+Order'] = {'name': name, 'id': id, 'amount': amount - 1}
                else: 
                    request.session[f'{id}+Order'] = None
                request.session.modified = True
                return self.get(request)
        elif request.POST.get('action') and request.POST.get('action').split()[0] == 'delete-all-from-order':
            id = request.POST.get('action').split()[1]
            request.session[f'{id}+Order'] = None
            request.session.modified = True
            return self.get(request)
        form = OrderForm(request.POST)
        order = []
        for key in request.session.keys():
            if '+Order' in key and request.session.get(key) is not None:
                id = key.split('+')[0]
                amount = request.session.get(f'{id}+Order')['amount']
                product = f'{id}-{amount}'
                order.append(product)
        print(order)
        if order.count == 0:
            form.add_error(None, 'Ошибка создания заказа')
            return
        if form.is_valid():
            try:
                order = OrderService.create_order(email, order ,form.cleaned_data['date'], form.cleaned_data['address'], form.cleaned_data['sale_code'])
                if order is not None:
                    for key in request.session.keys():
                        if '+Order' in key and request.session.get(key) is not None:
                            request.session[f'{key}'] = None
                    return redirect('products')
                else:
                    form.add_error(None, 'Ошибка создания заказа')
            except:
                form.add_error(None, 'Ошибка создания заказа')
        return render(request, 'main/create-order.html', {
                'form': form,
                'role': request.session.get('role')
            })

class CancelOrderView(View):
    def get(self, request, id):
        if request.session.get('role') is None or request.session.get('role') == '':
            return redirect('sign-in')
        else:
            order = OrderService.cancel_order(id)
            print(order)
            if response_validator(order, request):
                return redirect('main')
            else:
                return redirect('account')

    def post(self, request, id):
        pass

class AdminView(View):
    def get(self, request):
        if request.session.get('role') != 'admin':
            return redirect('sign-in')
        else:
            products = AdminService.get_price_list()
            orders = AdminService.get_order_for_stat()
            most_popular_products = AdminService.get_popular_products()
            month_stats = AdminService.get_month_volume()
            income = AdminService.get_year_income()
            return render(request, 'main/admin.html',{
                'role': request.session.get('role'),
                'products': products,
                'orders': orders,
                'most_popular_products': most_popular_products,
                'month_stats': month_stats,
                'income': income
            })
        
    def post(self, request):
        pass

class AboutCompanyView(View):
    def get(self, request):
        company_inf = AboutCompanyService.get_inf()
        if company_inf is None:
            redirect('main')
        else:
            company_history_tmp = company_inf.history.split('\n')
            company_history = []
            for str in company_history_tmp:
                str.replace('\n', '')
                str_tmp = str
                str_tmp_2 = str
                year = (str_tmp.split('---'))[0]
                event = str_tmp_2.replace(f'{year}---', '')
                company_history.append((year, event.strip()))
            filtered_history = [item for item in company_history if item != ('\r', '')]
            company_inf.history = filtered_history
            company_inf.requisites = company_inf.requisites.split('\n')
            requisites = {
                'name': company_inf.requisites[0].split(": ")[1],
                'legal_address': company_inf.requisites[1].split(": ")[1],
                'actual_address': company_inf.requisites[2].split(": ")[1],
                'unp': company_inf.requisites[3].split(": ")[1],
                'bank_name': company_inf.requisites[6].split(": ")[1],
                'bic': company_inf.requisites[7].split(": ")[1],
                'account_number': company_inf.requisites[8].split(": ")[1],
                'correspondent_account': company_inf.requisites[9].split(": ")[1],
                'swift': company_inf.requisites[10].split(": ")[1],
                'phone': company_inf.requisites[13].split(": ")[1],
                'email': company_inf.requisites[14].split(": ")[1],
            }
            return render(request, 'main/aboutcompany.html', {
                'company_inf': company_inf,
                'requisites': requisites
            })

    def post(self, request):
        pass

class NewsView(View):
    def get(self, request):
        news = NewsService.get_all()
        if news is None:
            return redirect('main')
        else:
            return render(request, 'main/news.html',{
                'news': news
            })

    def post(self, request):
        pass

class NewsDetailView(View):
    def get_news_by_id(self, id):
        return NewsService.get_one_by_id(id)

    def get(self, request, id):
        news = self.get_news_by_id(id)
        if response_validator(news, request):
            return redirect('main')
        return render(request, 'main/news-detail.html', {
            'news': news
        })

    def post(self, request, id):
        pass    

class QAView(View):
    def get(self, request):
        qas = QaService.get_all()
        if qas is None:
            return redirect('main')
        else:
            print(qas)
            return render(request, 'main/qas.html',{
                'qas': qas
            })

    def post(self, request):
        pass

class QADetailView(View):
    def get_qa_by_id(self, id):
        return QaService.get_one_QA_by_id(id)

    def get(self, request, id):
        if request.session.get('role') is None or request.session.get('role') == '':
            return redirect('main')
        qa = self.get_qa_by_id(id)
        if response_validator(qa, request):
            return Http404('Вопрос/Ответ не найдена')
        return render(request, 'main/qas-detail.html', {
            'qa': qa
        })
        

    def post(self, request, id):
        pass

class EmployeesView(View):
    def get(self, request):
        employees = EmployeeInforamtionService.get_all()
        if employees is None:
            return redirect('main')
        else:
            employee_list = [
            {
                "id": employee.id,
                "name": employee.work.split('\n')[0],
                "description": employee.work.split('\n')[1],
                "photo": employee.img.url if employee.img else "",
                "phone": employee.phone_number,
                "email": employee.email,
            }
            for employee in employees
            ]
            return render(request, 'main/employees.html',{
                'employees': json.dumps(employee_list, cls=DjangoJSONEncoder),
                'role': request.session.get('role')
            })

    def post(self, request):
        pass

class PrivacyPolicyView(View):
    def get(self, request):
        privacy_policy = PrivacyPolicyService.get()
        if privacy_policy is None:
            return redirect('main')
        else:
            return render(request, 'main/privacy-policy.html', {
                'privacy_policy': privacy_policy
            })
        
class VacanciesView(View):
    def get(self, request):
        vacancies = VacanciesService.get_all()
        if vacancies is None:
            return redirect('main')
        else:
            return render(request, 'main/vacancies.html', {
                'vacancies': vacancies
            })

    def post(self, request):
        pass

class FeedBackView(View):
    def get(self, request):
        feedbacks = FeedbackService.get_all()
        if feedbacks is None:
            return redirect('main')
        else:
            return render(request, 'main/feedbacks.html', {
                'form': None,
                'feedbacks': feedbacks
            })

    def post(self, request):
        if request.session.get('role') is None or request.session.get('role') == '':
            return redirect('sign-in')
        else:
            email = request.session.get('user')
            role = request.session.get('role')
            if response_validator(email, request) or role != 'user':
                return redirect('main')          
            if request.POST.get('action') == 'add-feedback':
                return render(request, 'main/feedbacks.html', {
                'form': FeedBackForm(),
                'feedbacks': None
                })
            form = FeedBackForm(request.POST)
            if form.is_valid():
                try:
                    customer = CustomerService.get_one_user_by_email(email)
                    if customer is None:
                        return redirect('feedbacks')
                    print(customer.id)
                    print(form.cleaned_data['rating'])
                    print(form.cleaned_data['comment'])
                    feedback = FeedbackService.add_feedback(customer.id, form.cleaned_data['rating'], form.cleaned_data['comment'])
                    if feedback is not None:
                        return redirect('feedbacks')
                    else:
                        form.add_error(None, 'Ошибка создания отзыва')
                except:
                    form.add_error(None, 'Ошибка создания отзыва')
            return render(request, 'main/feedbacks.html', {
                'form': form,
                'feedbacks': None
            })
        
class TagsView(View):
    def get(self, request):
        return render(request, 'main/page-for-tags.html')