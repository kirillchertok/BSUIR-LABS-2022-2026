from ..models import EmployeesInf

class EmployeeInformationRepository:
    @staticmethod
    def get_all():
        try:
            return EmployeesInf.objects.all()
        except:
            return None