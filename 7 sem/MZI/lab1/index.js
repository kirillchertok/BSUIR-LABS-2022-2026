const fs = require("fs");
const path = require("path");
const crypto = require("crypto");

function bytesToHex(u) {
  return Array.from(u, (b) => b.toString(16).padStart(2, "0")).join("");
}

function utf8BytesToStr(u) {
  return new TextDecoder().decode(u);
}

function leftRotate32(x, n) {
  return ((x << n) | (x >>> (32 - n))) >>> 0;
}

function readU32LE(arr, off) {
  return (
    (arr[off] |
      (arr[off + 1] << 8) |
      (arr[off + 2] << 16) |
      (arr[off + 3] << 24)) >>>
    0
  );
}

function writeU32LE(arr, off, v) {
  arr[off] = v & 0xff;
  arr[off + 1] = (v >>> 8) & 0xff;
  arr[off + 2] = (v >>> 16) & 0xff;
  arr[off + 3] = (v >>> 24) & 0xff;
}

const SBOX = [
  [4, 10, 9, 2, 13, 8, 0, 14, 6, 11, 1, 12, 7, 15, 5, 3],
  [14, 11, 4, 12, 6, 13, 15, 10, 2, 3, 8, 1, 0, 7, 5, 9],
  [5, 8, 1, 13, 10, 3, 4, 2, 14, 15, 12, 7, 6, 0, 9, 11],
  [7, 13, 10, 1, 0, 8, 9, 15, 14, 4, 6, 12, 11, 2, 5, 3],
  [6, 12, 7, 1, 5, 15, 13, 8, 4, 10, 9, 14, 0, 3, 11, 2],
  [4, 11, 10, 0, 7, 2, 1, 13, 3, 6, 8, 5, 9, 12, 15, 14],
  [13, 11, 4, 1, 3, 15, 5, 9, 0, 10, 14, 7, 6, 8, 2, 12],
  [1, 15, 13, 0, 5, 7, 10, 4, 9, 2, 3, 14, 6, 11, 8, 12],
];

class GOST28147 {
  constructor(keyBytes, sbox) {
    if (!(keyBytes instanceof Uint8Array) || keyBytes.length !== 32) {
      throw new Error("Ключ должен быть 256-бит (32 байта)");
    }
    this.k = new Uint32Array(8);
    for (let i = 0; i < 8; i++) {
      this.k[i] = readU32LE(keyBytes, i * 4);
    }
    this.s = sbox;
  }

  F(a, k) {
    let x = (a + k) >>> 0;
    let y = 0;
    for (let i = 0; i < 8; i++) {
      const nib = (x >>> (i * 4)) & 0xf;
      const sub = this.s[i][nib] & 0xf;
      y |= sub << (i * 4);
    }
    return leftRotate32(y >>> 0, 11);
  }

  encryptBlock(block8) {
    let n1 = readU32LE(block8, 0);
    let n2 = readU32LE(block8, 4);

    for (let r = 0; r < 24; r++) {
      const i = r & 7;
      const t = this.F(n1, this.k[i]);
      const newN2 = n2 ^ t;
      n2 = n1;
      n1 = newN2;
    }
    for (let r = 0; r < 8; r++) {
      const i = 7 - (r & 7);
      const t = this.F(n1, this.k[i]);
      const newN2 = n2 ^ t;
      n2 = n1;
      n1 = newN2;
    }

    const out = new Uint8Array(8);
    writeU32LE(out, 0, n2);
    writeU32LE(out, 4, n1);
    return out;
  }
}

function cfbEncrypt(gost, iv8, plaintext) {
  const out = new Uint8Array(plaintext.length);
  let state = iv8.slice();
  let pos = 0;

  while (pos < plaintext.length) {
    const gamma = gost.encryptBlock(state);
    const take = Math.min(8, plaintext.length - pos);

    for (let i = 0; i < take; i++) {
      out[pos + i] = plaintext[pos + i] ^ gamma[i];
    }

    if (take === 8) {
      state = out.slice(pos, pos + 8);
    } else {
      const ns = new Uint8Array(8);
      ns.set(state.slice(take), 0);
      ns.set(out.slice(pos, pos + take), 8 - take);
      state = ns;
    }
    pos += take;
  }
  return out;
}

function cfbDecrypt(gost, iv8, ciphertext) {
  const out = new Uint8Array(ciphertext.length);
  let state = iv8.slice();
  let pos = 0;

  while (pos < ciphertext.length) {
    const gamma = gost.encryptBlock(state);
    const take = Math.min(8, ciphertext.length - pos);

    for (let i = 0; i < take; i++) {
      out[pos + i] = ciphertext[pos + i] ^ gamma[i];
    }

    if (take === 8) {
      state = ciphertext.slice(pos, pos + 8);
    } else {
      const ns = new Uint8Array(8);
      ns.set(state.slice(take), 0);
      ns.set(ciphertext.slice(pos, pos + take), 8 - take);
      state = ns;
    }
    pos += take;
  }
  return out;
}

(async () => {
  try {
    const inputPath = path.join(__dirname, "input.txt");
    const plaintext = fs.readFileSync(inputPath);

    console.log("Изначальный текст:", utf8BytesToStr(plaintext));

    const key = crypto.getRandomValues(new Uint8Array(32));
    const iv = crypto.getRandomValues(new Uint8Array(8));

    const gost = new GOST28147(key, SBOX);

    const ciphertext = cfbEncrypt(gost, iv, plaintext);
    fs.writeFileSync("ciphertext.bin", ciphertext);
    console.log("Зашифрованный текст:", bytesToHex(ciphertext));

    const decrypted = cfbDecrypt(gost, iv, ciphertext);
    fs.writeFileSync("decrypted.txt", decrypted);
    console.log("Расшифрованный текст:", utf8BytesToStr(decrypted));
  } catch (e) {
    console.error("Ошибка:", e);
  }
})();
