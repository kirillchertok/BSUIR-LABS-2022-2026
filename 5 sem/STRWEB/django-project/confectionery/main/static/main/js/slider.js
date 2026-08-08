class Slider {
    constructor(options) {
        this.slides = document.querySelectorAll('.sliderPage');
        this.textContainer = document.getElementById('slider-text');
        this.currentSlide = 0;
        this.totalSlides = this.slides.length;
        
        this.loop = options.loop || false;
        this.auto = options.auto || false;
        this.delay = (options.delay || 5) * 1000;
        this.stopMouseHover = options.stopMouseHover || false;
        this.navs = options.navs || false;
        this.pags = options.pags || false;
        
        this.init();
    }
    
    init() {
        if (this.navs) this.initNavButtons();
        if (this.pags) this.initPagination();
        if (this.auto) this.startAutoRotation();

        this.showSlide(this.currentSlide);

        if (this.stopMouseHover) {
            document.getElementById('slider').addEventListener('mouseover', () => this.stopAutoRotation());
            document.getElementById('slider').addEventListener('mouseleave', () => this.startAutoRotation());
        }

        document.getElementById('setDelayBtn').addEventListener('click', () => this.updateDelay());
    }

    showSlide(index) {
        this.slides.forEach(slide => slide.style.display = 'none');
        this.slides[index].style.display = 'block';
        this.textContainer.innerText = `${index + 1} / ${this.totalSlides}`;
        const pageText = document.getElementById('page-text')
        pageText.innerHTML = `Text ${index + 1}` 

        const paginationNow = document.getElementById(`slider-page-${index + 1}`)
        const pagination = document.querySelectorAll('.pagination-btn')
        pagination.forEach((elem) => {
            if (elem.id === `slider-page-${index + 1}`) return

            elem.style.backgroundColor = 'white'
        })
        paginationNow.style.backgroundColor = 'red'
    }

    nextSlide() {
        if (this.currentSlide < this.totalSlides - 1) {
            this.currentSlide++;
        } else if (this.loop) {
            this.currentSlide = 0;
        }
        this.showSlide(this.currentSlide);
    }

    prevSlide() {
        if (this.currentSlide > 0) {
            this.currentSlide--;
        } else if (this.loop) {
            this.currentSlide = this.totalSlides - 1;
        }
        this.showSlide(this.currentSlide);
    }

    initNavButtons() {
        document.getElementById('nextSliderPage').addEventListener('click', () => this.nextSlide());
        document.getElementById('previousSliderPage').addEventListener('click', () => this.prevSlide());
    }

    initPagination() {
        const paginationContainer = document.getElementById('pagination');
        paginationContainer.innerHTML = '';
        this.slides.forEach((_, index) => {
            const pagButton = document.createElement('span');
            pagButton.className = 'pagination-btn';
            pagButton.id = `slider-page-${index + 1}`
            pagButton.innerText = index + 1;
            pagButton.onclick = () => {
                this.currentSlide = index;
                this.showSlide(this.currentSlide);
            };
            paginationContainer.appendChild(pagButton);
        });
    }

    startAutoRotation() {
        if (this.autoInterval) clearInterval(this.autoInterval);
        this.autoInterval = setInterval(() => this.nextSlide(), this.delay);
    }

    stopAutoRotation() {
        clearInterval(this.autoInterval);
    }

    updateDelay() {
        const delayInput = document.getElementById('delayInput').value;
        this.delay = parseInt(delayInput) * 1000;
        this.stopAutoRotation();
        if (this.auto) this.startAutoRotation();
    }
}

const slider = new Slider({ 
    loop: true,
    navs: true,
    pags: true,
    auto: true,
    stopMouseHover: true,
    delay: 5
});

function goToProduct(id){
    const url = `http://localhost:8000/products-with-type/${id}`;
    window.location.href = url;
}