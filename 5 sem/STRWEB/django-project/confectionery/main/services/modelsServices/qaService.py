from ...models import QA
from ...repositories.qaRepository import QaRepository

class QaService:
    @staticmethod
    def get_all():
        return QaRepository.get_all()
    
    @staticmethod
    def get_one_QA_by_id(id: int):
        return QaRepository.get_one_by_id(id)