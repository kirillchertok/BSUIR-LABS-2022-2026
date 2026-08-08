from ...models import AboutCompany
from ...repositories.aboutCompanyRepository import AboutCompanyRepository

class AboutCompanyService:
    @staticmethod
    def get_inf():
        return AboutCompanyRepository.get_inf()