from ..models import News

class NewsRepository:
    @staticmethod
    def get_all():
        return News.objects.all()
    
    @staticmethod
    def get_one_by_id(id: int):
        try:
            news = News.objects.filter(id=id).first()
            if news is None:
                return None
            else:
                return news
        except:
            return None