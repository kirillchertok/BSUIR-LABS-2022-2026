from django.urls import path, re_path
from . import views
from .views import *

urlpatterns = [
    path('', views.index, name='main'),

    path('sign-in', SignInView.as_view(), name='sign-in'),
    path('sign-up', SignUpView.as_view(),name='sign-up'),
    path('log-out', LogOutView.as_view(), name='log-out'),

    path('account', AccountView.as_view(), name='account'),
    re_path(r'^account/(?P<id>\d+)$', CancelOrderView.as_view(), name='order-delete'),

    path('products', AllProductsView.as_view(), name='products'),
    re_path(r'^products/(?P<id>\d+)$', ProductDetailView.as_view(), name='product-detail'),
    re_path(r'^products-with-type/(?P<type>\d+)$', FilteredProductsView.as_view(), name='type-products'),

    path('types', TypesView.as_view(), name='types'),

    path('codes', CodesView.as_view(), name='codes'),
    re_path(r'^codes/(?P<id>\d+)$', ChangeCodeStatusView.as_view(), name='code-status-change'),

    path('create-order', CreateOrderView.as_view(), name='create-order'),

    path('about-company', AboutCompanyView.as_view(), name='about-company'),

    path('news', NewsView.as_view(), name='news'),
    re_path(r'^news/(?P<id>\d+)$', NewsDetailView.as_view(), name='news-detail'),

    path('qas', QAView.as_view(), name='qas'),
    re_path(r'^qas/(?P<id>\d+)$', QADetailView.as_view(), name='qa-detail'),

    path('employees', EmployeesView.as_view(), name='employees'),

    path('privacy-policy', PrivacyPolicyView.as_view(), name='privacy-policy'),

    path('vacancies', VacanciesView.as_view(), name='vacancies'),

    path('feedbacks', FeedBackView.as_view(), name='feedbacks'),

    path('admin-page', AdminView.as_view(), name='admin-page'),

    path('tags-page', TagsView.as_view(), name='tags-page')
]
