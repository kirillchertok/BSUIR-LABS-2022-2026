const fs = require('fs');
const jpeg = require('jpeg-js');

class DCTSteganography {
    constructor() {
        this.quality = 80;
        this.quantizationTable = this.generateQuantizationTable();
    }

    // Генерация таблицы квантования (стандартная для JPEG)
    generateQuantizationTable() {
        const baseTable = [
            16, 11, 10, 16, 24, 40, 51, 61, 12, 12, 14, 19, 26, 58, 60, 55, 14, 13, 16, 24, 40, 57,
            69, 56, 14, 17, 22, 29, 51, 87, 80, 62, 18, 22, 37, 56, 68, 109, 103, 77, 24, 35, 55,
            64, 81, 104, 113, 92, 49, 64, 78, 87, 103, 121, 120, 101, 72, 92, 95, 98, 112, 100, 103,
            99,
        ];

        const scale = this.quality < 50 ? 5000 / this.quality : 200 - 2 * this.quality;
        return baseTable.map(val => Math.floor((val * scale + 50) / 100));
    }

    // Преобразование текста в битовый поток
    textToBits(text) {
        const encoder = new TextEncoder();
        const data = encoder.encode(text);
        const bits = [];

        // Добавляем длину сообщения (4 байта)
        const length = data.length;
        for (let i = 0; i < 32; i++) {
            bits.push((length >> (31 - i)) & 1);
        }

        // Добавляем данные
        for (const byte of data) {
            for (let i = 7; i >= 0; i--) {
                bits.push((byte >> i) & 1);
            }
        }

        return bits;
    }

    // Преобразование битового потока в текст
    bitsToText(bits) {
        // Читаем длину сообщения
        let length = 0;
        for (let i = 0; i < 32; i++) {
            length = (length << 1) | bits[i];
        }

        // Читаем данные
        const bytes = [];
        for (let i = 32; i < 32 + length * 8; i += 8) {
            let byte = 0;
            for (let j = 0; j < 8; j++) {
                byte = (byte << 1) | (bits[i + j] || 0);
            }
            bytes.push(byte);
        }

        const decoder = new TextDecoder();
        return decoder.decode(new Uint8Array(bytes));
    }

    // Прямое дискретное косинусное преобразование (FDCT)
    fdct(block) {
        const result = new Array(64).fill(0);

        for (let u = 0; u < 8; u++) {
            for (let v = 0; v < 8; v++) {
                let sum = 0;

                for (let x = 0; x < 8; x++) {
                    for (let y = 0; y < 8; y++) {
                        const pixel = block[y * 8 + x] - 128; // Сдвиг уровня
                        const cosX = Math.cos(((2 * x + 1) * u * Math.PI) / 16);
                        const cosY = Math.cos(((2 * y + 1) * v * Math.PI) / 16);
                        sum += pixel * cosX * cosY;
                    }
                }

                const cu = u === 0 ? 1 / Math.sqrt(2) : 1;
                const cv = v === 0 ? 1 / Math.sqrt(2) : 1;
                result[u * 8 + v] = 0.25 * cu * cv * sum;
            }
        }

        return result;
    }

    // Обратное дискретное косинусное преобразование (IDCT)
    idct(block) {
        const result = new Array(64).fill(0);

        for (let x = 0; x < 8; x++) {
            for (let y = 0; y < 8; y++) {
                let sum = 0;

                for (let u = 0; u < 8; u++) {
                    for (let v = 0; v < 8; v++) {
                        const coeff = block[v * 8 + u];
                        const cu = u === 0 ? 1 / Math.sqrt(2) : 1;
                        const cv = v === 0 ? 1 / Math.sqrt(2) : 1;
                        const cosX = Math.cos(((2 * x + 1) * u * Math.PI) / 16);
                        const cosY = Math.cos(((2 * y + 1) * v * Math.PI) / 16);
                        sum += cu * cv * coeff * cosX * cosY;
                    }
                }

                result[y * 8 + x] = Math.max(0, Math.min(255, 0.25 * sum + 128));
            }
        }

        return result;
    }

    // Квантование DCT-коэффициентов
    quantize(block) {
        return block.map((coeff, idx) => Math.round(coeff / this.quantizationTable[idx]));
    }

    // Обратное квантование
    dequantize(block) {
        return block.map((coeff, idx) => coeff * this.quantizationTable[idx]);
    }

    // Встраивание бита в DCT-коэффициент
    embedBit(coeff, bit) {
        if (Math.abs(coeff) < 2) {
            // Слишком маленький коэффициент - пропускаем
            return coeff;
        }

        const embedded = coeff & 0xfffffffe; // Обнуляем младший бит
        return embedded | bit;
    }

    // Извлечение бита из DCT-коэффициента
    extractBit(coeff) {
        return Math.abs(coeff) & 1;
    }

    // Основная функция сокрытия сообщения
    hideMessage(imagePath, message, outputPath) {
        // Чтение JPEG
        const jpegData = fs.readFileSync(imagePath);
        const image = jpeg.decode(jpegData, { useTArray: true });

        const width = image.width;
        const height = image.height;
        const data = image.data;

        // Преобразование в YCbCr и работа только с Y-компонентой (яркость)
        const yChannel = this.extractYChannel(data, width, height);

        // Преобразование сообщения в биты
        const messageBits = this.textToBits(message);
        let bitIndex = 0;

        // Обработка блоков 8x8
        for (let y = 0; y < height; y += 8) {
            for (let x = 0; x < width; x += 8) {
                if (bitIndex >= messageBits.length) break;

                // Извлечение блока 8x8
                const block = this.getBlock(yChannel, x, y, width, height);

                // Применение DCT
                const dctBlock = this.fdct(block);

                // Квантование
                const quantizedBlock = this.quantize(dctBlock);

                // Встраивание битов в среднечастотные коэффициенты
                for (let i = 1; i < 6 && bitIndex < messageBits.length; i++) {
                    for (let j = 1; j < 6 && bitIndex < messageBits.length; j++) {
                        if (i + j > 2 && i + j < 8) {
                            // Средние частоты
                            const idx = i * 8 + j;
                            quantizedBlock[idx] = this.embedBit(
                                quantizedBlock[idx],
                                messageBits[bitIndex]
                            );
                            bitIndex++;
                        }
                    }
                }

                // Обратное квантование
                const dequantizedBlock = this.dequantize(quantizedBlock);

                // Обратное DCT
                const idctBlock = this.idct(dequantizedBlock);

                // Запись обратно в изображение
                this.putBlock(yChannel, idctBlock, x, y, width, height);
            }
        }

        if (bitIndex < messageBits.length) {
            throw new Error('Сообщение слишком длинное для данного изображения');
        }

        // Обратное преобразование в RGB
        const outputData = this.reconstructImage(data, yChannel, width, height);

        // Кодирование обратно в JPEG
        const encodedImage = jpeg.encode(
            {
                data: outputData,
                width: width,
                height: height,
            },
            this.quality
        );

        fs.writeFileSync(outputPath, encodedImage.data);
        console.log(`Сообщение скрыто в: ${outputPath}`);
    }

    // Основная функция извлечения сообщения
    extractMessage(imagePath) {
        const jpegData = fs.readFileSync(imagePath);
        const image = jpeg.decode(jpegData, { useTArray: true });

        const width = image.width;
        const height = image.height;
        const data = image.data;

        const yChannel = this.extractYChannel(data, width, height);
        const extractedBits = [];

        // Обработка блоков 8x8 для извлечения
        for (let y = 0; y < height; y += 8) {
            for (let x = 0; x < width; x += 8) {
                // Извлечение блока 8x8
                const block = this.getBlock(yChannel, x, y, width, height);

                // Применение DCT
                const dctBlock = this.fdct(block);

                // Квантование
                const quantizedBlock = this.quantize(dctBlock);

                // Извлечение битов из среднечастотных коэффициентов
                for (let i = 1; i < 6; i++) {
                    for (let j = 1; j < 6; j++) {
                        if (i + j > 2 && i + j < 8) {
                            const idx = i * 8 + j;
                            extractedBits.push(this.extractBit(quantizedBlock[idx]));
                        }
                    }
                }

                // Проверяем, не извлекли ли мы уже полное сообщение
                if (extractedBits.length >= 32) {
                    const potentialMessage = this.bitsToText(extractedBits);
                    if (this.isValidMessage(potentialMessage, extractedBits)) {
                        return potentialMessage;
                    }
                }
            }
        }

        return this.bitsToText(extractedBits);
    }

    // Вспомогательные методы

    extractYChannel(rgbData, width, height) {
        const yChannel = new Array(width * height);

        for (let i = 0; i < rgbData.length; i += 4) {
            const r = rgbData[i];
            const g = rgbData[i + 1];
            const b = rgbData[i + 2];

            // Формула преобразования RGB в Y (яркость)
            yChannel[Math.floor(i / 4)] = 0.299 * r + 0.587 * g + 0.114 * b;
        }

        return yChannel;
    }

    getBlock(channel, x, y, width, height) {
        const block = new Array(64);

        for (let j = 0; j < 8; j++) {
            for (let i = 0; i < 8; i++) {
                const px = x + i;
                const py = y + j;

                if (px < width && py < height) {
                    block[j * 8 + i] = channel[py * width + px];
                } else {
                    // Заполнение для неполных блоков на границах
                    block[j * 8 + i] = 128;
                }
            }
        }

        return block;
    }

    putBlock(channel, block, x, y, width, height) {
        for (let j = 0; j < 8; j++) {
            for (let i = 0; i < 8; i++) {
                const px = x + i;
                const py = y + j;

                if (px < width && py < height) {
                    channel[py * width + px] = block[j * 8 + i];
                }
            }
        }
    }

    reconstructImage(originalRgb, yChannel, width, height) {
        const output = Buffer.alloc(originalRgb.length);

        for (let i = 0; i < originalRgb.length; i += 4) {
            const pixelIndex = Math.floor(i / 4);
            const y = yChannel[pixelIndex];

            // Простое преобразование обратно в RGB
            // В реальной реализации нужно сохранять цветность
            output[i] = y; // R
            output[i + 1] = y; // G
            output[i + 2] = y; // B
            output[i + 3] = originalRgb[i + 3]; // Alpha
        }

        return output;
    }

    isValidMessage(message, bits) {
        try {
            // Проверяем, что сообщение содержит только печатные символы
            return /^[\x20-\x7E\r\n\t]*$/.test(message);
        } catch {
            return false;
        }
    }
}

// Использование
(async () => {
    try {
        const stego = new DCTSteganography();

        const inputImage = 'input.jpg';
        const outputImage = 'output.jpg';
        const inputText = 'input.txt';

        if (!fs.existsSync(inputImage)) {
            throw new Error(`Файл ${inputImage} не найден`);
        }

        if (!fs.existsSync(inputText)) {
            throw new Error(`Файл ${inputText} не найден`);
        }

        // Чтение сообщения
        const message = fs.readFileSync(inputText, 'utf8');
        console.log('Исходное сообщение:', message);

        // Сокрытие сообщения
        stego.hideMessage(inputImage, message, outputImage);
        console.log('Сообщение успешно скрыто');

        // Извлечение сообщения
        const extracted = stego.extractMessage(outputImage);
        console.log('Извлеченное сообщение:', extracted);

        // Проверка
        console.log('Сообщения совпадают:', message === extracted);
    } catch (error) {
        console.error('Ошибка:', error.message);
    }
})();
