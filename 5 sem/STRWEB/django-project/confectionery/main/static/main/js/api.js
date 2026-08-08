if (navigator.geolocation) {
    navigator.geolocation.getCurrentPosition(
      position => {
        const longitude = document.getElementById('longitude')
        const latitude = document.getElementById('latitude')

        latitude.innerHTML = `Широта: ${position.coords.latitude}`
        longitude.innerHTML = `Долгота: ${position.coords.longitude}`
      },
      error => {
        if (error.code === error.PERMISSION_DENIED) {
          console.log("Пользователь отклонил запрос на доступ к геоданным.");
        } else {
          console.log("Произошла ошибка при получении геоданных:", error.message);
        }
      }
    );
  } else {
    console.log("Geolocation не поддерживается в этом браузере.");
  }
  