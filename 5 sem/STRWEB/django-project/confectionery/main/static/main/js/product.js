let pagesCount = 0;
let currentPage = 0;

function createPage(content, position, func){
    const child = document.createElement('div')

    child.textContent = content
    child.classList.add('productPage', position)

    if(position !== 'between-1' && position !== 'middle' && position !== 'between-2'){
        child.onclick = func
        child.style.cursor = 'pointer'
    }

    if(position === 'middle') child.id = 'currentPage'

    return child
}

function changeCurrentPage(){
    const current = document.getElementById('currentPage')

    current.textContent = currentPage
}

function chooseElements(){
    const products = document.querySelectorAll('.product-wrapper')

    const indexList = Array.from({ length: products.length - 1 }, (_, index) => index + 1)
    const currentList = indexList.slice((currentPage * 3) - 3, currentPage * 3)

    products.forEach((elem, index) => {
        if(currentList.includes(index + 1)){
            elem.style.display = 'block'
        }
        else{
            elem.style.display = 'none'
        }
    })
}

function nextPage(){
    currentPage++
    if (currentPage > pagesCount) currentPage = 1
    changeCurrentPage()
    chooseElements()
}

function previousPage(){
    currentPage--
    if (currentPage <= 0) currentPage = pagesCount
    changeCurrentPage()
    chooseElements()
}

function createPages(){
    const pages = document.getElementById('productPages')
    const products = document.querySelectorAll('.product-wrapper')

    if(!pages || !products) return

    currentPage = 1;

    pagesCount = Math.ceil(products.length / 3)

    const firstPage = createPage('1', 'start', function goFirst(){
        currentPage = 1
        changeCurrentPage()
        chooseElements()
    })
    const lastPage = createPage(pagesCount, 'end', function goLast(){
        currentPage = 4
        changeCurrentPage()
        chooseElements()
    })
    const middlePage1 = createPage('...', 'between-1', function block(){})
    const middlePage2 = createPage('...', 'between-2', function block(){})
    const currentPageNum = createPage(currentPage, 'middle', function block(){})

    pages.appendChild(firstPage)
    pages.appendChild(middlePage1)
    pages.appendChild(currentPageNum)
    pages.appendChild(middlePage2)
    pages.appendChild(lastPage)

    chooseElements()


    products.forEach((elem) => {
        const product = elem.querySelector('.product')

        function isForm(target) {
            return target.closest('.product-add-delete-form');
        }

        elem.addEventListener('mousemove', (event) => {
            if (isForm(event.target)) return;

            const [x, y] = [event.offsetX, event.offsetY];
            const rect = elem.getBoundingClientRect();
            const [width, height] = [rect.width, rect.height];
            const middleX = width / 2;
            const middleY = height / 2;
            const offsetX = ((x - middleX) / middleX) * 25;
            const offsetY = ((y - middleY) / middleY) * 25;
            const offX = 50 + ((x - middleX) / middleX) * 25;
            const offY = 50 - ((y - middleY) / middleY) * 20;
            product.style.setProperty("--rotateX", 1 * offsetX + "deg");
            product.style.setProperty("--rotateY", -1 * offsetY + "deg");
            product.style.setProperty("--posx", offX + "%");
            product.style.setProperty("--posy", offY + "%");
        })

        elem.addEventListener('mouseleave', (event) => {
            if (isForm(event.target)) return;

            product.style.animation = 'reset-card 1s ease';
            product.addEventListener("animationend", e=>
            {
                product.style.animation = 'unset';
                product.style.setProperty("--rotateX", "0deg");
                product.style.setProperty("--rotateY", "0deg");
                product.style.setProperty("--posx", "50%");
                product.style.setProperty("--posy", "50%");
            }, 
            {
                once: true
            });
        })
    })
}


createPages()