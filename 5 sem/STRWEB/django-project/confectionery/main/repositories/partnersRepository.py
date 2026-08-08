from ..models import Partners

class PartnersRepository:
    @staticmethod
    def get_all():
        try:
            return Partners.objects.all()
        except:
            return None