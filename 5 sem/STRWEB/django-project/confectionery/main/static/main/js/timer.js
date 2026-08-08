function timer(){
    const timer = document.getElementById('time-text');

    if (!timer) return

    let time;
    if (localStorage.getItem('timer')){
        time = localStorage.getItem('timer')    
    }
    else{
        time = (new Date().getTime()) + 60 * 60 * 1000;
        localStorage.setItem('timer', time)
    }

    function updateTime(){
        const now = new Date().getTime();
        const remainingTime = time - now;
    
        if(remainingTime <= 0){
            timer.innerHTML = 'Время истекло'
            localStorage.removeItem('timer')

            clearInterval(timerInterval)
            return
        }

        const minutes = Math.floor((remainingTime % (1000 * 60 * 60)) / (1000 * 60));
        const seconds = Math.floor((remainingTime % (1000 * 60)) / 1000);
    
        timer.innerHTML = `${String(minutes).padStart(2, '0')}:${String(seconds).padStart(2, '0')}`
    }

    const timerInterval = setInterval(updateTime,1000)

    updateTime()
}

timer()