window.addEventListener('scroll', () => {
    const cookiesLeft = document.getElementById('left-img-scroll');
    const cookiesRight = document.getElementById('right-img-scroll');
    const text = document.getElementById('center-name-scroll');

    if (!cookiesLeft || !cookiesRight || !text) {
        return;
    }

    let value = window.scrollY;

    cookiesLeft.style.left = `-${value / 0.7}px`;
    cookiesLeft.style.transform = `rotate(-${value / 10}deg)`
    cookiesRight.style.left = `${value / 0.7}px`;
    cookiesRight.style.transform = `rotate(${value / 10}deg)`
    text.style.bottom = `-${value}px`;
});


const logo = document.getElementById('logo-about')

const frames = [{
    transform: "scale(1)",      
    opacity: 0.2,      
},{      
    transform: "scale(1.2)",      
    opacity: 0.4, 
},{      
    transform: "scale(1.4)",      
    opacity: 0.6,       
},{      
    transform: "scale(1.2)",      
    opacity: 1.0,       
}];

const config = {    
    duration: 500,
    easing: "ease-in-out",  
    delay: 10,              
    iterations: Infinity,  
    direction: "alternate",    
    fill: "both"            
};

if (logo) logo.animate(frames, config);