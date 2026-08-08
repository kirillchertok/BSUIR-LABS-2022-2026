from ...models import EmployeesInf
from ...repositories.employeeInformationRepository import EmployeeInformationRepository

class EmployeeInforamtionService:
    @staticmethod
    def get_all():
        return EmployeeInformationRepository.get_all()