const fs = require('fs');

function generateRandomName() {
    return '_0x' + Math.random().toString(16).substr(2, 4);
}

function stringToUnicode(str, keepQuotes = true) {
    const content = keepQuotes ? str.slice(1, -1) : str;
    const encoded = Array.from(content)
        .map(char => char.charCodeAt(0) > 127 
             ? `\\u${char.charCodeAt(0).toString(16).padStart(4, '0')}` 
             : char)
        .join('');
    return keepQuotes ? `"${encoded}"` : encoded;
}

function minify(code) {
    return code
        .replace(/\/\/.*?\n/g, '')
        .replace(/\/\*[\s\S]*?\*\//g, '')
        .replace(/\s+/g, ' ')
        .replace(/\s*([=+\-*\/%&|^~!<>{}();,:])\s*/g, '$1')
        .replace(/(\r\n|\n|\r)/gm, '');
}

function obfuscateCode(sourceCode) {
    let code = minify(sourceCode);
    const identifiers = new Set();
    const identifierRegex = /\b(function\s+(\w+)|(const|let|var)\s+(\w+)|\((\w+)\)|(\w+)\s*[:=,{+\-*\/%&|^~!<>)])/g;
    
    let match;
    while ((match = identifierRegex.exec(code)) !== null) {
        if (match[2]) identifiers.add(match[2]);
        if (match[4]) identifiers.add(match[4]);
        if (match[5]) identifiers.add(match[5]);
    }

    const nameMap = {};
    identifiers.forEach(id => {
        nameMap[id] = generateRandomName();
    });

    for (const [originalName, newName] of Object.entries(nameMap)) {
        const regex = new RegExp(`\\b${originalName}\\b`, 'g');
        code = code.replace(regex, newName);
    }

    code = code.replace(/(".*?"|'.*?'|`.*?`)/g, match => {
        if (match.startsWith('`')) {
            return '`' + match.slice(1, -1)
                .replace(/\$\{(\w+)\}/g, (_, varName) => `\$\{${nameMap[varName] || varName}\}`)
                .replace(/[^\${}]/g, char => 
                    char.charCodeAt(0) > 127 
                        ? `\\u${char.charCodeAt(0).toString(16).padStart(4, '0')}` 
                        : char
                ) + '`';
        } else {
            return stringToUnicode(match);
        }
    });

    const garbageCode = `function ${generateRandomName()}(){return ${Math.floor(Math.random() * 1000)};}if(false){console.log("${stringToUnicode('Никогда не запускается', false)}");}`;
    return garbageCode + code;
}

const inputFile = 'input.js';
const outputFile = 'output.js';

if (!fs.existsSync(inputFile)) {
    console.error('Файл input.js не найден!');
    process.exit(1);
}

const sourceCode = fs.readFileSync(inputFile, 'utf-8');
const obfuscatedCode = obfuscateCode(sourceCode);

fs.writeFileSync(outputFile, obfuscatedCode);
console.log(`Обфусцированный код сохранён в ${outputFile}`);