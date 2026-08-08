from django.db import models
from django.utils import timezone
from django.urls import reverse


class BaseModel(models.Model):
    id = models.BigAutoField(auto_created=True, primary_key=True, help_text="Unique ID")
    created_at = models.DateTimeField(default=timezone.now, help_text='Дата добавления')
    updated_at = models.DateTimeField(default=timezone.now, help_text='Дата последнего обновления')

    class Meta:
        abstract = True

class Discount(BaseModel):
    code = models.CharField(max_length=50, help_text='Код скидки')
    amount = models.SmallIntegerField(help_text='Размер скидки')
    is_active = models.BooleanField(help_text='Активен', default=False)

    class Meta:
        db_table = 'sale_codes_table'
        ordering = ['is_active', 'code']

    def get_absolute_url(self):
        return reverse('code-status-change', args=[str(self.id)])

    def __str__(self) -> str:
        return f'{self.id} {self.code} {self.is_active} {self.created_at} {self.updated_at}'  

class ProductType(BaseModel):
    type = models.TextField(unique=True, help_text='Вид изделия')
    image = models.ImageField(upload_to='main/static/img', blank=True, null=True, help_text='product photo')

    class Meta:
        db_table = 'type_table'
        ordering = ['type']

    def get_absolute_url(self):
        return reverse('type-products', args=[str(self.id)])

    def __str__(self) -> str:
        return f'{self.id} {self.type} {self.created_at} {self.updated_at}'

class Product(BaseModel):
    name = models.TextField(help_text='Имя изделия')
    price = models.FloatField(help_text='Цена изделия')
    description = models.TextField(help_text='Описание изделия')
    amount = models.PositiveIntegerField(help_text='Количество на складе')
    type = models.ForeignKey(ProductType, on_delete=models.CASCADE)
    buyed = models.PositiveIntegerField(help_text='Всего заказано')

    class Meta:
        db_table='products_table'
        ordering=['-price']

    def get_absolute_url(self):
        return reverse('product-detail', args=[str(self.id)])

    def __str__(self) -> str:
        return f'{self.id} {self.name} {self.price} {self.description} {self.amount} {self.buyed} {self.type} {self.created_at} {self.updated_at}'

class Customer(BaseModel):
    name = models.CharField(max_length=50, help_text='Name')
    phone = models.CharField(max_length=13, unique=True,help_text='Phone number')
    email = models.EmailField(unique=True, help_text='Email')
    password = models.CharField(max_length=300, help_text='Password')

    class Meta:
        db_table = 'customers_table'
        ordering = ['name']

    def __str__(self) -> str:
        return f'{self.id} {self.name} {self.phone} {self.email} {self.password} {self.created_at} {self.updated_at}'

class Employee(BaseModel):
    name = models.CharField(max_length=50, help_text='Name')
    phone = models.CharField(max_length=13, unique=True,help_text='Phone number')
    email = models.EmailField(unique=True, help_text='Email')
    password = models.CharField(max_length=300, help_text='Password')
    is_admin = models.BooleanField(help_text='Админ/Сотрудник')

    class Meta:
        db_table = 'employees_table'
        ordering = ['-is_admin', 'name']

    def __str__(self) -> str:
        return f'{self.id} {self.name} {self.phone} {self.email} {self.password} {self.is_admin} {self.created_at} {self.updated_at}'

class Order(BaseModel):
    customer = models.ForeignKey(Customer, on_delete=models.CASCADE)
    products = models.ManyToManyField(Product, help_text='Список заказанных изделий')

    class Meta:
        db_table= 'orders_table'
        ordering=['customer']

    def get_absolute_url(self):
        return reverse('order-delete', args=[str(self.id)])       

    def __str__(self) -> str:
        return f'{self.id} {self.customer} {self.created_at} {self.updated_at}'

class OrderInfo(BaseModel):
    order = models.OneToOneField(Order, on_delete=models.CASCADE)
    status = models.BooleanField(default=False, help_text='Статус заказа')
    discount = models.ForeignKey(Discount, on_delete=models.CASCADE)
    delivery_date = models.DateTimeField(help_text='Дата доставки')
    delivery_address = models.TextField(default='Minsk, ', help_text='Адрес доставки')
    amount_of_money = models.FloatField(help_text='Сумма заказа')

    class Meta:
        db_table = 'orders_info_table'
        ordering = ['delivery_date']

    def __str__(self) -> str:
        return f'{self.id} {self.order} {self.delivery_date} {self.delivery_address} {self.amount_of_money} {self.status} {self.discount} {self.created_at} {self.updated_at}'

class Company(models.Model):
    name = models.CharField(max_length=255)
    legal_address = models.CharField(max_length=255)
    actual_address = models.CharField(max_length=255)
    unp = models.CharField(max_length=15)

    bank_name = models.CharField(max_length=255)
    bic = models.CharField(max_length=15)
    account_number = models.CharField(max_length=34)
    correspondent_account = models.CharField(max_length=34)
    swift = models.CharField(max_length=15)

    phone = models.CharField(max_length=20)
    email = models.EmailField()

    def __str__(self):
        return self.name

class AboutCompany(BaseModel):
    text = models.TextField(help_text='О компании')
    video = models.FileField(upload_to='main/static/video', blank=True, null=True, help_text='video')
    image = models.ImageField(upload_to='main/static/logo', blank=True, null=True, help_text='logo')
    history = models.TextField(help_text='История по годам', default='')
    requisites = models.TextField(help_text='Реквизиты', default='')
    sertificate = models.TextField(help_text='Сертефикат', default='')   

    class Meta:
        db_table = 'about_company_table'

    def __str__(self) -> str:
        return f'{self.id} {self.text} {self.created_at} {self.updated_at}'

class News(BaseModel):
    title = models.CharField(max_length=50, help_text='Заголовок')
    summary = models.TextField(help_text='Краткое содержание', default='')
    text = models.TextField(help_text='Текст статьи', default='')
    img = models.ImageField(help_text='Фотография', blank=True, upload_to='main/static/main/img', null=True)

    class Meta:
        db_table = 'news_table'
        ordering = ['created_at']

    def get_absolute_url(self):
        return reverse('news-detail', args=[str(self.id)])

    def __str__(self) -> str:
        return f'{self.id} {self.title} {self.text} {self.img.url if self.img else "no image"} {self.created_at} {self.updated_at}'

class QA(BaseModel):
    question = models.TextField(help_text='Вопрос', default='')
    quick_response = models.TextField(help_text='Быстрый ответ', default='')
    answer = models.TextField(help_text='Ответ', default='')

    class Meta:
        db_table = 'qa_table'
        ordering = ['id']

    def get_absolute_url(self):
        return reverse('qa-detail', args=[str(self.id)])

    def __str__(self) -> str:
        return f'{self.id} {self.question} {self.answer} {self.created_at} {self.updated_at}'

class Privacy(BaseModel):
    privacy_policy = models.TextField(help_text='Политика конфиденсальности', default='')

    class Meta:
        db_table = 'privacy_table'
        ordering = ['id']

    def __str__(self) -> str:
        return f'{self.id} {self.privacy_policy}'

class EmployeesInf(BaseModel):
    img = models.ImageField(help_text='Фотография сотрудника', blank=True, upload_to='main/static/main/img', null=True)
    work = models.TextField(help_text='Его задачи', default='')
    phone_number = models.CharField(help_text='Номер телефона', max_length=13, default='+375291111111')
    email = models.EmailField(help_text='Почта', default='employee@gmail.com') 

    class Meta:
        db_table = 'employeesyInf_table'

    def __str__(self) -> str:
        return f'{self.id} {self.work} {self.created_at} {self.updated_at}'

class Vacancy(BaseModel):
    name = models.CharField(max_length=50, help_text='Вакансия')
    salary = models.IntegerField(help_text='Зарплата', default=0)
    description = models.TextField(help_text='Описание вакансии', default='')

    class Meta:
        db_table = 'vacancies_table'
        ordering = ['name']

    def __str__(self) -> str:
        return f'{self.id} {self.name} {self.description} {self.created_at} {self.updated_at}'

class Feedback(BaseModel):
    user = models.ForeignKey(Customer, on_delete=models.CASCADE, help_text='Отправитель')
    rate = models.PositiveSmallIntegerField(help_text='Оценка')
    text = models.TextField(help_text='Текст отзыва', default='')

    class Meta:
        db_table = 'customer_feedback_table'
        ordering = ['rate']

    def __str__(self) -> str:
        return f'{self.id} {self.user.name} {self.rate} {self.text} {self.created_at} {self.updated_at}'

class Partners(BaseModel):
    name = models.CharField(max_length=20, help_text='Название компании')
    link = models.TextField(help_text='Ссылка на сайт', default='')
    logo = models.ImageField(upload_to='main/static/main/img')

    class Meta:
        db_table = 'partners_table'
        ordering = ['id']

    def __str__(self) -> str:
        return f'{self.id} {self.name} {self.link} {self.logo.url if self.logo else "no image"} {self.created_at} {self.updated_at}'    
