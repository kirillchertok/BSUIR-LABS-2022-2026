from ..models import QA

class QaRepository:
    @staticmethod
    def get_all():
        try:
            return QA.objects.all()
        except:
            return None
        
    @staticmethod
    def get_one_by_id(id: int):
        try:
            return QA.objects.filter(id=id).first()
        except:
            return None