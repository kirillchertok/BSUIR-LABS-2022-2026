from ...models import Vacancy
from ...repositories.vacanciesRepository import VacanciesRepository

class VacanciesService:
    @staticmethod
    def get_all():
        return VacanciesRepository.get_all()