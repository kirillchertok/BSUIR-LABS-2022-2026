from ...repositories.partnersRepository import PartnersRepository
from ...models import Partners

class PartnerService:
    @staticmethod
    def get_all():
        return PartnersRepository.get_all()