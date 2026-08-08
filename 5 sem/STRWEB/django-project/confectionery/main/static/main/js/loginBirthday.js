function ageCheck(event){
    event.preventDefault()
    const birthdayInput = document.getElementById("userBirthdayReg");
    const selectedDate = birthdayInput.value;
    
    if(!selectedDate){
        alert('Пожалуйста введите дату рождения')
        return
    }

    const birthDate = new Date(selectedDate)
    const now = new Date()

    let age = now.getFullYear() - birthDate.getFullYear();
    const monthDifference = now.getMonth() - birthDate.getMonth();

    if (monthDifference < 0 || (monthDifference === 0 && now.getDate() < birthDate.getDate())) {
        age--;
    }

    if(age >= 18){
        const day = now.getDay()
        const days = ["Воскресенье", "Понедельник", "Вторник", "Среда", "Четверг", "Пятница", "Суббота"];

        alert(`Сегодня: ${days[day]}`);
    }
    else {
        const confirmed = confirm("Для дольнейшего пользования сайтом нужно согласие родителей. Подтверждаете?")

        if (confirmed) {
            alert("Разрешение получено");
        } else {
            alert("Разрешение не получено, аккаунт не будет создан");
            event.preventDefault()
        }
    }   
}