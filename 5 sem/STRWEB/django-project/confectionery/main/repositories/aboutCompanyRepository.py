from ..models import AboutCompany

class AboutCompanyRepository:
    @staticmethod
    def get_inf():
        try:
            return AboutCompany.objects.all().first()
        except:
            return None