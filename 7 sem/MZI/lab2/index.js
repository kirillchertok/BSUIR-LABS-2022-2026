const fs = require("fs");
const path = require("path");
const crypto = require("crypto");

function bytesToHex(u) {
  return Array.from(u, (b) => b.toString(16).padStart(2, "0")).join("");
}
function utf8BytesToStr(u) {
  return new TextDecoder().decode(u);
}

class BelT {
  constructor(keyBytes) {
    if (!(keyBytes instanceof Uint8Array) || keyBytes.length !== 32) {
      throw new Error("Ключ должен быть 256 бит (32 байта)");
    }
    this.k = new Uint32Array(8);
    for (let i = 0; i < 8; i++) {
      this.k[i] = (keyBytes[i*4]<<24 | keyBytes[i*4+1]<<16 | keyBytes[i*4+2]<<8 | keyBytes[i*4+3]) >>> 0;
    }
  }

  static H = Uint8Array.from([
    0xB1,0x94,0xBA,0xC8,0x0A,0x08,0xF5,0x3B,0x36,0x6D,0x00,0x8E,0x58,0x4A,0x5D,0xE4,
    0x85,0x04,0xFA,0x9D,0x1B,0xB6,0xC7,0xAC,0x25,0x2E,0x72,0xC2,0x02,0xFD,0xCE,0x0D,
    0x5B,0xE3,0xD6,0x12,0x17,0xB9,0x61,0x81,0xFE,0x67,0x86,0xAD,0x71,0x6B,0x89,0x0B,
    0x5C,0xB0,0xC0,0xFF,0x33,0xC3,0x56,0xB8,0x35,0xC4,0x05,0xAE,0xD8,0xE0,0x7F,0x99,
    0xE1,0x2B,0xDC,0x1A,0xE2,0x82,0x57,0xEC,0x70,0x3F,0xCC,0xF0,0x95,0xEE,0x8D,0xF1,
    0xC1,0xAB,0x76,0x38,0x9F,0xE6,0x78,0xCA,0xF7,0xC6,0xF8,0x60,0xD5,0xBB,0x9C,0x4F,
    0xF3,0x3C,0x65,0x7B,0x63,0x7C,0x30,0x6A,0xDD,0x4E,0xA7,0x79,0x9E,0xB2,0x3D,0x31,
    0x3E,0x98,0xB5,0x6E,0x27,0xD3,0xBC,0xCF,0x59,0x1E,0x18,0x1F,0x4C,0x5A,0xB7,0x93,
    0xE9,0xDE,0xE7,0x2C,0x8F,0x0C,0x0F,0xA6,0x2D,0xDB,0x49,0xF4,0x6F,0x73,0x96,0x47,
    0x06,0x07,0x53,0x16,0xED,0x24,0x7A,0x37,0x39,0xCB,0xA3,0x83,0x03,0xA9,0x8B,0xF6,
    0x92,0xBD,0x9B,0x1C,0xE5,0xD1,0x41,0x01,0x54,0x45,0xFB,0xC9,0x5E,0x4D,0x0E,0xF2,
    0x68,0x20,0x80,0xAA,0x22,0x7D,0x64,0x2F,0x26,0x87,0xF9,0x34,0x90,0x40,0x55,0x11,
    0xBE,0x32,0x97,0x13,0x43,0xFC,0x9A,0x48,0xA0,0x2A,0x88,0x5F,0x19,0x4B,0x09,0xA1,
    0x7E,0xCD,0xA4,0xD0,0x15,0x44,0xAF,0x8C,0xA5,0x84,0x50,0xBF,0x66,0xD2,0xE8,0x8A,
    0xA2,0xD7,0x46,0x52,0x42,0xA8,0xDF,0xB3,0x69,0x74,0xC5,0x51,0xEB,0x23,0x29,0x21,
    0xD4,0xEF,0xD9,0xB4,0x3A,0x62,0x28,0x75,0x91,0x14,0x10,0xEA,0x77,0x6C,0xDA,0x1D
  ]);

  static G(x, r) {
    const u1 = (x >>> 24) & 0xff;
    const u2 = (x >>> 16) & 0xff;
    const u3 = (x >>> 8) & 0xff;
    const u4 = x & 0xff;

    const b1 = BelT.H[u1];
    const b2 = BelT.H[u2];
    const b3 = BelT.H[u3];
    const b4 = BelT.H[u4];

    const y = (b1 << 24) | (b2 << 16) | (b3 << 8) | b4;
    return ((y << r) | (y >>> (32-r))) >>> 0;
  }

  encryptBlock(block) {
    let a = (block[0]<<24|block[1]<<16|block[2]<<8|block[3])>>>0;
    let b = (block[4]<<24|block[5]<<16|block[6]<<8|block[7])>>>0;
    let c = (block[8]<<24|block[9]<<16|block[10]<<8|block[11])>>>0;
    let d = (block[12]<<24|block[13]<<16|block[14]<<8|block[15])>>>0;

    for (let i=1;i<=8;i++) {
      b ^= BelT.G((a+this.k[(7*i-6)&7])>>>0,5);
      c ^= BelT.G((d+this.k[(7*i-5)&7])>>>0,21);
      a = (a - BelT.G((b+this.k[(7*i-4)&7])>>>0,13))>>>0;
      let e = BelT.G(((b+c+this.k[(7*i-3)&7])>>>0),21) ^ i;
      b = (b+e)>>>0;
      c = (c-e)>>>0;
      d = (d+BelT.G((c+this.k[(7*i-2)&7])>>>0,13))>>>0;
      b ^= BelT.G((a+this.k[(7*i-1)&7])>>>0,21);
      c ^= BelT.G((d+this.k[(7*i)&7])>>>0,5);
      [a,b,c,d] = [b,d,a,c];
    }
    return new Uint8Array([
      b>>>24,b>>>16&255,b>>>8&255,b&255,
      d>>>24,d>>>16&255,d>>>8&255,d&255,
      a>>>24,a>>>16&255,a>>>8&255,a&255,
      c>>>24,c>>>16&255,c>>>8&255,c&255
    ]);
  }

  decryptBlock(block) {
    let b = (block[0]<<24|block[1]<<16|block[2]<<8|block[3])>>>0;
    let d = (block[4]<<24|block[5]<<16|block[6]<<8|block[7])>>>0;
    let a = (block[8]<<24|block[9]<<16|block[10]<<8|block[11])>>>0;
    let c = (block[12]<<24|block[13]<<16|block[14]<<8|block[15])>>>0;

    for (let i=8;i>=1;i--) {
      [a,b,c,d] = [c,a,d,b];
      c ^= BelT.G((d+this.k[(7*i)&7])>>>0,5);
      b ^= BelT.G((a+this.k[(7*i-1)&7])>>>0,21);
      d = (d - BelT.G((c+this.k[(7*i-2)&7])>>>0,13))>>>0;
      let e = BelT.G(((b+c+this.k[(7*i-3)&7])>>>0),21) ^ i;
      c = (c+e)>>>0;
      b = (b-e)>>>0;
      a = (a+BelT.G((b+this.k[(7*i-4)&7])>>>0,13))>>>0;
      c ^= BelT.G((d+this.k[(7*i-5)&7])>>>0,21);
      b ^= BelT.G((a+this.k[(7*i-6)&7])>>>0,5);
    }
    return new Uint8Array([
      a>>>24,a>>>16&255,a>>>8&255,a&255,
      b>>>24,b>>>16&255,b>>>8&255,b&255,
      c>>>24,c>>>16&255,c>>>8&255,c&255,
      d>>>24,d>>>16&255,d>>>8&255,d&255
    ]);
  }
}


function beltSimpleReplaceEncrypt(belt, plaintext) {
  const blockSize = 16;
  const len = plaintext.length;
  const padLen = blockSize - (len % blockSize) || blockSize;
  const total = len + padLen;
  const out = new Uint8Array(total);
  const padded = new Uint8Array(total);
  padded.set(plaintext, 0);
  for (let i = len; i < total; i++) padded[i] = padLen;
  for (let i = 0; i < total; i += blockSize) {
    const block = padded.slice(i, i + blockSize);
    const enc = belt.encryptBlock(block);
    out.set(enc, i);
  }
  return out;
}


function beltSimpleReplaceDecrypt(belt, ciphertext) {
  const blockSize = 16;
  if (ciphertext.length % blockSize !== 0) {
    throw new Error("Длина шифротекста должна быть кратна размеру блока для режима замены");
  }
  const out = new Uint8Array(ciphertext.length);
  for (let i = 0; i < ciphertext.length; i += blockSize) {
    const block = ciphertext.slice(i, i + blockSize);
    const dec = belt.decryptBlock(block);
    out.set(dec, i);
  }
  const lastByte = out[out.length - 1];
  const padLen = lastByte;
  if (!(padLen >= 1 && padLen <= blockSize)) {
    return out;
  }
  for (let i = out.length - padLen; i < out.length; i++) {
    if (out[i] !== padLen) return out;
  }
  return out.slice(0, out.length - padLen);
}


function beltCFBEncrypt(belt, iv16, plaintext) {
  const out = new Uint8Array(plaintext.length);
  let state = iv16.slice();
  let pos = 0;
  while (pos < plaintext.length) {
    const gamma = belt.encryptBlock(state);
    const take = Math.min(16, plaintext.length - pos);
    for (let i = 0; i < take; i++) out[pos + i] = plaintext[pos + i] ^ gamma[i];
    if (take === 16) {
      state = out.slice(pos, pos + 16);
    } else {
      const ns = new Uint8Array(16);
      ns.set(state.slice(take), 0);
      ns.set(out.slice(pos, pos + take), 16 - take);
      state = ns;
    }
    pos += take;
  }
  return out;
}

function beltCFBDecrypt(belt, iv16, ciphertext) {
  const out = new Uint8Array(ciphertext.length);
  let state = iv16.slice();
  let pos = 0;
  while (pos < ciphertext.length) {
    const gamma = belt.encryptBlock(state);
    const take = Math.min(16, ciphertext.length - pos);
    for (let i = 0; i < take; i++) out[pos + i] = ciphertext[pos + i] ^ gamma[i];
    if (take === 16) {
      state = ciphertext.slice(pos, pos + 16);
    } else {
      const ns = new Uint8Array(16);
      ns.set(state.slice(take), 0);
      ns.set(ciphertext.slice(pos, pos + take), 16 - take);
      state = ns;
    }
    pos += take;
  }
  return out;
}

(async () => {
  try {
    const mode = (process.argv[2] || "cfb").toLowerCase();
    const inputPath = path.join(__dirname, "input.txt");

    const plaintext = fs.readFileSync(inputPath);
    const key = crypto.randomBytes(32);
    const iv = crypto.randomBytes(16);

    console.log("Key =", bytesToHex(key));
    console.log("IV  =", bytesToHex(iv));
    console.log("Mode =", mode.toUpperCase());

    const belt = new BelT(new Uint8Array(key));
    
    let ciphertext;
    if (mode === "replace") {
      ciphertext = beltSimpleReplaceEncrypt(belt, new Uint8Array(plaintext));
    } else {
      ciphertext = beltCFBEncrypt(belt, new Uint8Array(iv), new Uint8Array(plaintext));
    }
    fs.writeFileSync("ciphertext.bin", Buffer.from(ciphertext));
    console.log("Зашифрованный текст (hex):", bytesToHex(ciphertext));

    let decrypted;
    if (mode === "replace") {
      decrypted = beltSimpleReplaceDecrypt(belt, ciphertext);
    } else {
      decrypted = beltCFBDecrypt(belt, iv, ciphertext);
    }
    fs.writeFileSync("decrypted.txt", Buffer.from(decrypted));
    console.log("Расшифрованный текст:", utf8BytesToStr(decrypted));

  } catch (e) {
    console.error("Ошибка:", e);
  }
})();
