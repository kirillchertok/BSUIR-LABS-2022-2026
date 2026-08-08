from ...models import News
from ...repositories.newsRepository import NewsRepository

class NewsService:
    @staticmethod
    def get_all():
        return NewsRepository.get_all()
    
    @staticmethod
    def get_one_by_id(id: int):
        return NewsRepository.get_one_by_id(id)