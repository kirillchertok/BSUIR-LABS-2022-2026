const fs = require('fs');
const { PNG } = require('pngjs');

function stringToBytes(str) {
    const buf = [];
    for (const ch of str) {
        const code = ch.charCodeAt(0);
        buf.push((code >> 8) & 0xff, code & 0xff);
    }
    return Uint8Array.from(buf);
}

function bytesToString(bytes) {
    let str = '';
    for (let i = 0; i < bytes.length; i += 2) {
        const code = (bytes[i] << 8) | bytes[i + 1];
        str += String.fromCharCode(code);
    }
    return str;
}

function setBit(number, bitPosition, bitValue) {
    return bitValue === 1 ? number | (1 << bitPosition) : number & ~(1 << bitPosition);
}

function getMessageBits(message) {
    const buffer = stringToBytes(message);
    const bits = [];
    for (const byte of buffer) {
        for (let i = 7; i >= 0; i--) bits.push((byte >> i) & 1);
    }
    return bits;
}

function encodeMessage(inputPath, message, outputPath) {
    const data = fs.readFileSync(inputPath);
    const png = PNG.sync.read(data);
    const { width, height, data: pixels } = png;

    const messageBits = getMessageBits(message);
    if (messageBits.length > width * height) {
        throw new Error('Сообщение слишком длинное для данного изображения.');
    }

    const lenFile = `len_output.txt`;
    fs.writeFileSync(lenFile, String(Math.floor(messageBits.length / 8)));

    let bitIndex = 0;
    for (let y = 0; y < height; y++) {
        for (let x = 0; x < width; x++) {
            if (bitIndex >= messageBits.length){
                y = height;
                break;
            }
            const idx = (width * y + x) << 2;
            pixels[idx] = setBit(pixels[idx], 0, messageBits[bitIndex]);
            bitIndex++;
        }
    }

    const encoded = PNG.sync.write(png);
    fs.writeFileSync(outputPath, encoded);
    console.log('Сообщение успешно зашифровано в изображение');
}

function decodeMessage(imagePath) {
    const data = fs.readFileSync(imagePath);
    const png = PNG.sync.read(data);
    const { width, height, data: pixels } = png;

    const lenFile = `len_output.txt`;
    if (!fs.existsSync(lenFile)) {
        throw new Error(`Файл длины не найден: ${lenFile}`);
    }

    const messageLength = parseInt(fs.readFileSync(lenFile, 'utf8'), 10);
    const totalBits = messageLength * 8;

    const bytes = [];
    let byteValue = 0;
    let bitIndex = 0;

    for (let y = 0; y < height; y++) {
        for (let x = 0; x < width; x++) {
            if (bitIndex >= totalBits){
                y = height;
                break;
            }
            const idx = (width * y + x) << 2;
            const bit = pixels[idx] & 1;
            byteValue = (byteValue << 1) | bit;
            bitIndex++;
            if (bitIndex % 8 === 0) {
                bytes.push(byteValue);
                byteValue = 0;
            }
        }
    }

    const decoded = bytesToString(Uint8Array.from(bytes));
    return decoded;
}

(async () => {
    try {
        const inputText = 'input.txt';
        const inputImage = 'image.png';
        const outputImage = 'output.png';

        const data = fs.readFileSync('image.png');
        const png = PNG.sync.read(data);
        const reencoded = PNG.sync.write(png);
        fs.writeFileSync('copy.png', reencoded);

        if (!fs.existsSync(inputText)) throw new Error('Файл input.txt не найден.');
        if (!fs.existsSync(inputImage)) throw new Error('Файл image.png не найден.');

        const message = fs.readFileSync(inputText, 'utf8');
        console.log('Исходный текст:', message);

        encodeMessage(inputImage, message, outputImage);

        const decoded = decodeMessage(outputImage);
        console.log('Декодированное сообщение:', decoded);
    } catch (err) {
        console.error('Ошибка:', err.message);
    }
})();
