from ...models import Feedback
from ...repositories.feedbackRepository import FeedbackRepository

class FeedbackService:
    @staticmethod
    def get_all():
        return FeedbackRepository.get_all()
    
    @staticmethod
    def add_feedback(customer_id: int, rate: int, text: str):
        return FeedbackRepository.add(customer_id, rate, text)