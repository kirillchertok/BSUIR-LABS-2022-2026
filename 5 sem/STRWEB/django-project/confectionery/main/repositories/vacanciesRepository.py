from ..models import Vacancy

class VacanciesRepository:
    @staticmethod
    def get_all():
        try:
            return Vacancy.objects.all()
        except:
            return None