from ..models import Privacy

class PrivacyPolicyRepository:
    @staticmethod
    def get():
        try:
            return Privacy.objects.all().first()
        except:
            return None