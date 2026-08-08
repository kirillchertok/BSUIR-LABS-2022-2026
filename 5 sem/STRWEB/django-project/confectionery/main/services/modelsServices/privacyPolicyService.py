from ...models import Privacy
from ...repositories.privacyPolicyRepository import PrivacyPolicyRepository

class PrivacyPolicyService:
    @staticmethod
    def get():
        return PrivacyPolicyRepository.get()