function generateData(nTerms) {
    const xValues = [];
    const seriesValues = [];
    const mathValues = [];

    for (let i = 0.02; i < 1; i += 0.02) {
        const tmp = i.toFixed(2)
        xValues.push(tmp);

        let seriesValue = 0;
        for (let n = 1; n <= nTerms; n++) {
            seriesValue += (-1) * (i ** n) / n;
        }
        seriesValues.push(seriesValue);

        mathValues.push(Math.log(1 - tmp));
    }

    return { xValues, seriesValues, mathValues };
}

const { xValues, seriesValues, mathValues } = generateData(10);

const ctx = document.getElementById('lnChart').getContext('2d');
const chart = new Chart(ctx, {
    type: 'line',
    data: {
        labels: xValues,
        datasets: [
            {
                label: 'Разложение ln(1-x)',
                data: seriesValues,
                borderColor: 'blue',
                borderWidth: 2,
                fill: false,
            },
            {
                label: 'Math.log(1-x)',
                data: mathValues,
                borderColor: 'red',
                borderWidth: 2,
                fill: false,
            }
        ],
    },
    options: {
        responsive: true,
        plugins: {
            legend: {
                display: true,
                labels: {
                    font: {
                        size: 14,
                    },
                },
            },
        },
        interaction: {
            mode: 'index',
            intersect: false,
        },
        scales: {
            x: {
                title: {
                    display: true,
                    text: 'x',
                    font: {
                        size: 16,
                    },
                },
            },
            y: {
                title: {
                    display: true,
                    text: 'F(x)',
                    font: {
                        size: 16,
                    },
                },
            },
        },
    },
});

let animationStep = 0;
function animateGraph() {
    if (animationStep < xValues.length) {
        setTimeout(() => {
            chart.data.datasets[0].data[animationStep] = seriesValues[animationStep];
            chart.data.datasets[1].data[animationStep] = mathValues[animationStep];
            chart.update();
            animationStep++;
            requestAnimationFrame(animateGraph);
        }, 500)
    }
}

chart.data.datasets[0].data = new Array(xValues.length).fill(null);
chart.data.datasets[1].data = new Array(xValues.length).fill(null);
animateGraph();