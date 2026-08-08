document.addEventListener('DOMContentLoaded' , () => {
    class EmployeeTable{
        constructor() {
            this.employees = JSON.parse(document.getElementById('employeeData').textContent)
            this.filteredEmployees = [...this.employees]

            this.currentPage = 1;
            this.pagesCount = Math.ceil(this.filteredEmployees.length / 3)
            
            this.pagination = document.getElementById('employeePages')
            this.employeesTable = document.getElementById('employeesBody')
            this.preloader = document.querySelector('.loader-container')
            this.employeeForm =document.getElementById('employeeForm')
            this.addInputs = this.employeeForm.querySelectorAll('input')
            this.addBtn = document.getElementById('addEmployeeBtn')

            this.sortDirection = {};
            this.isOpenAdd = false

            this.init()
        }

        init() {
            this.renderPagination()
            this.renderTable()

            this.addEvents()
        }

        showPreloader(show) {
            this.preloader.style.display = show ? "block" : "none";
        }

        changeVisible(elem){
            if(this.isOpenAdd) elem.style.display = 'none'
            if(!this.isOpenAdd) elem.style.display = 'block'

            this.isOpenAdd = !this.isOpenAdd
        }

        addEvents(){
            document.getElementById('nextEmployeePage').addEventListener('click',() => this.goNextPage())
            document.getElementById('previousEmployeePage').addEventListener('click', () => this.goPreviousPage())

            document.getElementById('filter-button').addEventListener('click', () => this.filterTable())
            document.getElementById('remove-filter').addEventListener('click', () => this.removeFilter())

            document.querySelectorAll("th[data-column]").forEach((th) => {
                const column = th.getAttribute("data-column");
                this.sortDirection[column] = "asc";
                th.addEventListener("click", () => this.sortTable(column, th));
            });

            document.getElementById("selectAll").addEventListener("change", (event) => {
                const isChecked = event.target.checked;
                document.querySelectorAll("#employeesBody input[type='checkbox']").forEach((checkbox) => {
                    checkbox.checked = isChecked;
                });
            });
            
            document.getElementById('bonus').addEventListener('click', () => this.bonusEmployees())

            document.getElementById('show-add-employee').addEventListener('click', () => this.changeVisible(document.getElementById('addEmployeeForm')))

            this.employeeForm.addEventListener("submit", (event) => {
                event.preventDefault();
                this.addEmployee();
            });

            this.addInputs.forEach(input => {
                input.addEventListener('input', () => this.checkInputs());
            });
        }

        renderPagination(){
            this.showPreloader(true)
            this.pagesCount = Math.ceil(this.filteredEmployees.length / 3)

            const firstPage = document.getElementById('firstPage')
            const currentPage = document.getElementById('currentPage')
            const lastPage = document.getElementById('lastPage')

            firstPage.innerHTML = '1'
            currentPage.innerHTML = this.currentPage
            lastPage.innerHTML = this.pagesCount

            if(document.getElementById('currentPage').textContent === ''){
                firstPage.addEventListener('click', () => {
                    this.currentPage = 1
                    this.chooseElements()
                })
                lastPage.addEventListener('click', () => {
                    this.currentPage = this.pagesCount
                    this.chooseElements()
                })
            }
            setTimeout(() => {
                this.showPreloader(false)
            }, 1000)
        }

        renderTable(){
            this.showPreloader(true)
            document.getElementById('selectAll').checked = false

            const employeesData = this.chooseElements()

            employeesData.forEach((employee) => {
                const row = document.createElement('tr')

                row.innerHTML = `
                    <td><input type="checkbox" data-id="${employee.id}"></td>
                    <td><img src="${employee.photo}" alt="Фото" style="max-width: 300px; max-height: 400px;"></td>
                    <td>${employee.name}</td>
                    <td>${employee.description}</td>
                    <td>${employee.phone}</td>
                    <td>${employee.email}</td>
                `;
                row.addEventListener('click', () => this.detailsEmployee(employee))
                document.getElementById('employeesBody').appendChild(row)
            })
            setTimeout(() => {
                this.showPreloader(false)
            }, 1000)
        }

        checkInputs() {
            const allFilled = Array.from(this.addInputs).every(input => input.value.trim() !== '');
            this.addBtn.disabled = !allFilled;
        }

        sortTable(column, th){
            if (column === 'no_sort'){
                this.removeSort()
                return
            }
            const direction = this.sortDirection[column]
            this.filteredEmployees.sort((a, b) => {
                if (a[column] < b[column]) return direction === "asc" ? -1 : 1;
                if (a[column] > b[column]) return direction === "asc" ? 1 : -1;
                return 0;
            });
            
            th.querySelector('.sort-indicator').innerHTML = direction === 'asc' ? '▲' : '▼';
            this.sortDirection[column] = direction === "asc" ? "desc" : "asc";
            this.renderTable();
        }

        removeSort(){
            this.filteredEmployees.sort((a, b) => {
                if (a.id > b.id) return 1
                if (a.id < b.id) return -1

                return 0
            })

            document.querySelectorAll("th[data-column] .sort-indicator").forEach((elem) => {
                elem.innerHTML = ''
            });

            this.renderTable()
        }

        filterTable(){
            const input = document.getElementById('filter-input').value.toLowerCase()
            this.filteredEmployees = this.employees.filter((employee) => {
                return Object.values(employee).some((value) => {
                    if (typeof value === 'string' || typeof value === 'number') {
                        return String(value).toLowerCase().includes(input);
                    }
                    return false;
                });
            })

            this.currentPage = 1;
            this.renderPagination();
            this.renderTable();
        }

        removeFilter(){
            this.filteredEmployees = this.employees
            document.getElementById('filter-input').value = ''

            this.currentPage = 1
            this.renderPagination()
            this.renderTable()
        }

        bonusEmployees(){
            this.showPreloader(true)
            const selectedEmployees = Array.from(
                document.querySelectorAll("#employeesBody input[type='checkbox']:checked")
            ).map((checkbox) => {
                const row = checkbox.closest("tr");
                return row.querySelector("td:nth-child(3)").textContent;
            });
        
            if (selectedEmployees.length === 0) {
                document.getElementById("premiationMessage").textContent = "Никто не выбран для премирования.";
            } else {
                document.getElementById("premiationMessage").textContent = 
                    `Сотрудники, которые будут премированы: ${selectedEmployees.join(", ")}.`;
            }
            setTimeout(() => {
                this.showPreloader(false)
            }, 1000)
        }

        detailsEmployee(employee){
            this.showPreloader(true)
            const selectedEmployeeTbody = document.getElementById("selected-employee-tbody");

            let newRow = selectedEmployeeTbody.querySelector('tr');
            if(newRow) newRow.remove()
            newRow = document.createElement('tr')

            newRow.innerHTML = `
                    <td><img src="${employee.photo}" alt="Фото"></td>
                    <td>${employee.name}</td>
                    <td>${employee.description}</td>
                    <td>${employee.phone}</td>
                    <td>${employee.email}</td>
                `;
            selectedEmployeeTbody.appendChild(newRow)
            setTimeout(() => {
                this.showPreloader(false)
            }, 1000)
        }

        chooseElements(){
            const current = document.getElementById('currentPage')
            current.textContent = this.currentPage

            this.employeesTable.innerHTML = ""
            const start = (this.currentPage - 1) * 3
            const end = start + 3
            
            return this.filteredEmployees.slice(start, end)
        }

        goNextPage(){
            this.currentPage++;
            if (this.currentPage > this.pagesCount) this.currentPage = 1

            this.renderTable()
        }

        goPreviousPage(){
            this.currentPage--
            if (this.currentPage <= 0) this.currentPage = this.pagesCount

            this.renderTable()
        }

        validateURL(url) {
            // const isValid = /^(https?:\/\/[a-zA-Z0-9.-]+(?:\/[^\s]*)?\.(php|html))$/.test(url);
            const isValid = /^(https?:\/\/[a-zA-Z0-9.-]+(?:\/[^\s]*)?)$/.test(url);
            return isValid;
        }

        validatePhone(phone) {
            const isValid = /^(8|\+375)( ?\(?\d{2}\)? ?)(\d{3})([- ]?\d{2}){2}$/.test(phone);
            return isValid;
        }

        addEmployee() {
            const formError = document.getElementById('formError')

            const name = document.getElementById("name").value.trim();
            const description = document.getElementById("description").value.trim();
            const phone = document.getElementById("phone").value.trim();
            const email = document.getElementById("email").value.trim();
            const photo = document.getElementById("photo").value.trim();
    
            if (!this.validateURL(photo)) {
                formError.textContent = "Неверный URL фото!";
                return;
            }
            if (!this.validatePhone(phone)) {
                formError.textContent = "Неверный номер телефона!";
                return;
            }
            if (name === '' || description === '' || email === ''){
                formError.textContent = "Поле не может быть пустым!";
                return;
            }
    
            formError.textContent = "";
    
            const newEmployee = {
                id: this.employees.length + 1,
                name,
                description,
                phone,
                email,
                photo,
            };
    
            this.employees.push(newEmployee);
            this.filteredEmployees = this.employees;
            console.log(this.filteredEmployees)
            this.currentPage = 1
            this.pagesCount = Math.ceil(this.filteredEmployees.length / 3);
            this.renderTable();
            this.renderPagination();
    
            document.getElementById('addEmployeeForm').style.display = "none";
            this.employeeForm.reset();
        }
    }

    const employeeTable = new EmployeeTable()
})