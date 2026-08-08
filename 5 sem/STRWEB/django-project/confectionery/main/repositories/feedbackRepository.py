from ..models import Feedback, Customer

class FeedbackRepository:
    @staticmethod
    def get_all():
        try:
            return Feedback.objects.all()
        except:
            return None
        
    @staticmethod
    def add(customer_id: int, rate: int, text: str):
        try:
            customer = Customer.objects.filter(id=customer_id).first()
            if customer is None:
                return None
            else:
                try:
                    feedback = Feedback(user=customer, rate=rate, text=text)
                except Exception as e:
                    print(f"Тип исключения: {type(e).__name__}, сообщение: {str(e)}")
                feedback.save()
                return feedback
        except:
            return None