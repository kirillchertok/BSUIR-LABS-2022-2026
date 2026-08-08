document.addEventListener('DOMContentLoaded', () => {
    const toggleControlsCheckbox = document.getElementById('toggle-controls');
    const controls = document.getElementById('controls');
    const fontSizeSlider = document.getElementById('font-size-slider');
    const textColorPicker = document.getElementById('text-color-picker');
    const backgroundColorPicker = document.getElementById('background-color-picker');

    if(!toggleControlsCheckbox || !controls || !fontSizeSlider || !textColorPicker || !backgroundColorPicker) return

    toggleControlsCheckbox.addEventListener('change', () => {
        controls.style.display = toggleControlsCheckbox.checked ? 'block' : 'none';
    });
    
    fontSizeSlider.addEventListener('input', (event) => {
        document.body.style.fontSize = event.target.value + 'px';
    });
    
    textColorPicker.addEventListener('input', (event) => {
        document.body.style.color = event.target.value;
    });
    
    backgroundColorPicker.addEventListener('input', (event) => {
        document.body.style.backgroundColor = event.target.value;
    });    
})
