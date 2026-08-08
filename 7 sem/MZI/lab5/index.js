const fs = require('fs');
const path = require('path');

function toHex(buf) {
  return Buffer.from(buf).toString('hex');
}

function leftRotate32(x, n) {
  return ((x << n) | (x >>> (32 - n))) >>> 0;
}

function sha1PadMessageBytes(bytes) {
  const ml = bytes.length * 8;
  const with1 = Buffer.concat([bytes, Buffer.from([0x80])]);
  let padLen = (64 - ((with1.length + 8) % 64)) % 64;
  const padding = Buffer.alloc(padLen, 0);
  const lenBuf = Buffer.alloc(8);
  const hi = Math.floor(ml / 0x100000000);
  const lo = ml >>> 0;
  lenBuf.writeUInt32BE(hi >>> 0, 0);
  lenBuf.writeUInt32BE(lo >>> 0, 4);
  return Buffer.concat([with1, padding, lenBuf]);
}

function sha1ProcessBlock(block, H) {
  const W = new Uint32Array(80);
  for (let i = 0; i < 16; i++) {
    W[i] = block.readUInt32BE(i * 4) >>> 0;
  }
  for (let t = 16; t < 80; t++) {
    W[t] = leftRotate32(W[t - 3] ^ W[t - 8] ^ W[t - 14] ^ W[t - 16], 1);
  }
  let a = H[0], b = H[1], c = H[2], d = H[3], e = H[4];
  for (let t = 0; t < 80; t++) {
    let f, k;
    if (t < 20) { f = (b & c) | ((~b) & d); k = 0x5A827999; }
    else if (t < 40) { f = b ^ c ^ d; k = 0x6ED9EBA1; }
    else if (t < 60) { f = (b & c) | (b & d) | (c & d); k = 0x8F1BBCDC; }
    else { f = b ^ c ^ d; k = 0xCA62C1D6; }
    const temp = (leftRotate32(a, 5) + (f >>> 0) + e + (W[t] >>> 0) + (k >>> 0)) >>> 0;
    e = d;
    d = c;
    c = leftRotate32(b, 30) >>> 0;
    b = a;
    a = temp;
  }
  H[0] = (H[0] + a) >>> 0;
  H[1] = (H[1] + b) >>> 0;
  H[2] = (H[2] + c) >>> 0;
  H[3] = (H[3] + d) >>> 0;
  H[4] = (H[4] + e) >>> 0;
}

function sha1(bytes) {
  const padded = sha1PadMessageBytes(bytes);
  const H = new Uint32Array(5);
  H[0] = 0x67452301;
  H[1] = 0xEFCDAB89;
  H[2] = 0x98BADCFE;
  H[3] = 0x10325476;
  H[4] = 0xC3D2E1F0;
  for (let off = 0; off < padded.length; off += 64) {
    const block = padded.slice(off, off + 64);
    sha1ProcessBlock(block, H);
  }
  const out = Buffer.alloc(20);
  out.writeUInt32BE(H[0] >>> 0, 0);
  out.writeUInt32BE(H[1] >>> 0, 4);
  out.writeUInt32BE(H[2] >>> 0, 8);
  out.writeUInt32BE(H[3] >>> 0, 12);
  out.writeUInt32BE(H[4] >>> 0, 16);
  return out;
}

const S = Uint8Array.from([
  0xFC,0xEE,0xDD,0x11,0xCF,0x6E,0x31,0x16,0xFB,0xC4,0xFA,0xDA,0x23,0xC5,0x04,0x4D,
  0xE9,0x77,0xF0,0xDB,0x93,0x2E,0x99,0xBA,0x17,0x36,0xF1,0xBB,0x14,0xCD,0x5F,0xC1,
  0xF9,0x18,0x65,0x5A,0xE2,0x5C,0xEF,0x21,0x81,0x1C,0x3C,0x42,0x8B,0x01,0x8E,0x4F,
  0x05,0x84,0x02,0xAE,0xE3,0x6A,0x8F,0xA0,0x06,0x0B,0xED,0x98,0x7F,0xD4,0xD3,0x1F,
  0xEB,0x34,0x2C,0x51,0xEA,0xC8,0x48,0xAB,0xF2,0x2A,0x68,0xA2,0xFD,0x3A,0xCE,0xCC,
  0xB5,0x70,0x0E,0x56,0x08,0x0C,0x76,0x12,0xBF,0x72,0x13,0x47,0x9C,0xB7,0x5D,0x87,
  0x15,0xA1,0x96,0x29,0x10,0x7B,0x9A,0xC7,0xF3,0x91,0x78,0x6F,0x9D,0x9E,0xB2,0xB1,
  0x32,0x75,0x19,0x3D,0xFF,0x35,0x8A,0x7E,0x6D,0x54,0xC6,0x80,0xC3,0xBD,0x0D,0x57,
  0xDF,0xF5,0x24,0xA9,0x3E,0xA8,0x43,0xC9,0xD7,0x79,0xD6,0xF6,0x7C,0x22,0xB9,0x03,
  0xE0,0x0F,0xEC,0xDE,0x7A,0x94,0xB0,0xBC,0xDC,0xE8,0x28,0x50,0x4E,0x33,0x0A,0x4A,
  0xA7,0x97,0x60,0x73,0x1E,0x00,0x62,0x44,0x1A,0xB8,0x38,0x82,0x64,0x9F,0x26,0x41,
  0xAD,0x45,0x46,0x92,0x27,0x5E,0x55,0x2F,0x8C,0xA3,0xA5,0x7D,0x69,0xD5,0x95,0x3B,
  0x07,0x58,0xB3,0x40,0x86,0xAC,0x1D,0xF7,0x30,0x37,0x6B,0xE4,0x88,0xD9,0xE7,0x89,
  0xE1,0x1B,0x83,0x49,0x4C,0x3F,0xF8,0xFE,0x8D,0x53,0xAA,0x90,0xCA,0xD8,0x85,0x61,
  0x20,0x71,0x67,0xA4,0x2D,0x2B,0x09,0x5B,0xCB,0x9B,0x25,0xD0,0xBE,0xE5,0x6C,0x52,
  0x59,0xA6,0x74,0xD2,0xE6,0xF4,0xB4,0xC0,0xD1,0x66,0xAF,0xC2,0x39,0x4B,0x63,0xB6
]);

const Tau = Uint8Array.from([
  0,8,16,24,32,40,48,56,
  1,9,17,25,33,41,49,57,
  2,10,18,26,34,42,50,58,
  3,11,19,27,35,43,51,59,
  4,12,20,28,36,44,52,60,
  5,13,21,29,37,45,53,61,
  6,14,22,30,38,46,54,62,
  7,15,23,31,39,47,55,63
]);

const A = [
  0x8e,0x20,0xfa,0xa7,0x2b,0xa0,0xb4,0x60,
  0x5c,0x3a,0x79,0x6f,0x98,0x8b,0x1d,0xd5,
  0x4a,0xfc,0x28,0x6c,0x3e,0xd7,0x7f,0x9e,
  0xa3,0x64,0x8d,0x5a,0x59,0x17,0x7b,0x4e,
  0x1c,0x2f,0x6b,0x91,0xd1,0x44,0xb7,0xed,
  0xce,0x0b,0x3b,0x84,0x5f,0x3d,0x0d,0x09,
  0xff,0x7e,0xe0,0x13,0xdb,0xf2,0x1b,0x87,
  0x69,0x7a,0x12,0x2a,0x59,0xab,0x78,0x01
];

const C = [];
for (let i = 0; i < 12; i++) {
  C.push(new Uint8Array(64));
  C[i][63] = i + 1;
}

function X_transform(a, b) {
  const out = new Uint8Array(64);
  for (let i = 0; i < 64; i++) out[i] = a[i] ^ b[i];
  return out;
}

function S_transform(X) {
  const out = new Uint8Array(64);
  for (let i = 0; i < 64; i++) out[i] = S[X[i]];
  return out;
}

function P_transform(X) {
  const out = new Uint8Array(64);
  for (let i = 0; i < 64; i++) out[i] = X[Tau[i]];
  return out;
}

function L_transform(X) {
  const out = new Uint8Array(64);
  for (let i = 0; i < 8; i++) {
    let v = new Uint8Array(8);
    for (let k = 0; k < 8; k++) v[k] = X[i * 8 + k];
    let res = new Uint8Array(8);
    for (let k = 0; k < 8; k++) {
      let aByte = v[k];
      for (let bit = 0; bit < 8; bit++) {
        if ((aByte >>> (7 - bit)) & 1) {
          const idx = bit * 8 + k;
          for (let m = 0; m < 8; m++) {
            res[m] ^= A[idx * 8 + m] || 0;
          }
        }
      }
    }
    for (let m = 0; m < 8; m++) out[i * 8 + m] = res[m];
  }
  return out;
}

function LPS(X) {
  return L_transform(P_transform(S_transform(X)));
}

function add512(a, b) {
  const out = new Uint8Array(64);
  let carry = 0;
  for (let i = 63; i >= 0; i--) {
    const sum = a[i] + b[i] + carry;
    out[i] = sum & 0xFF;
    carry = sum >>> 8;
  }
  return out;
}

function addBitsLE(N, bits) {
  const add = new Uint8Array(64);
  let val = bits >>> 0;
  for (let i = 0; i < 8; i++) {
    add[i] = val & 0xFF;
    val >>>= 8;
  }
  return add512(N, add);
}

function keySchedule(K, round) {
  let tmp = X_transform(K, C[round]);
  tmp = LPS(tmp);
  return tmp;
}

function E(K, m) {
  let state = m.slice();
  let Kcur = K.slice();
  for (let i = 0; i < 12; i++) {
    state = X_transform(state, Kcur);
    state = LPS(state);
    Kcur = keySchedule(Kcur, i);
  }
  state = X_transform(state, Kcur);
  state = X_transform(state, m);
  return state;
}

function g(h, N, m) {
  let K = X_transform(h, N);
  K = LPS(K);
  const t = E(K, m);
  return X_transform(X_transform(t, h), m);
}

function gost3411(buf) {
  const h = new Uint8Array(64);
  for (let i = 0; i < 64; i++) h[i] = 0x01;
  let N = new Uint8Array(64);
  let Sigma = new Uint8Array(64);
  let ptr = 0;
  while (ptr + 64 <= buf.length) {
    const m = Uint8Array.from(buf.slice(ptr, ptr + 64));
    const newH = g(h, N, m);
    for (let i = 0; i < 64; i++) h[i] = newH[i];
    N = addBitsLE(N, 512);
    Sigma = add512(Sigma, m);
    ptr += 64;
  }
  const rem = buf.length - ptr;
  const last = new Uint8Array(64);
  if (rem > 0) {
    for (let i = 0; i < rem; i++) last[i] = buf[ptr + i];
  }
  last[rem] = 0x01;
  const newH1 = g(h, N, last);
  for (let i = 0; i < 64; i++) h[i] = newH1[i];
  N = addBitsLE(N, rem * 8);
  Sigma = add512(Sigma, last);
  const newH2 = g(h, N, Sigma); 
  for (let i = 0; i < 64; i++) h[i] = newH2[i];
  const out = Buffer.alloc(64);
  for (let i = 0; i < 64; i++) out[i] = h[i];
  return out;
}

function verifyDigestFromFile(inputBuf, filePath, algorithm) {
  try {
    const saved = fs.readFileSync(filePath);
    const savedHex = toHex(saved).toLowerCase();
    let recomputed;
    if (algorithm === 'sha1') recomputed = sha1(inputBuf);
    else if (algorithm === 'gost3411') recomputed = gost3411(inputBuf);
    else return false;
    const recomputedHex = toHex(recomputed).toLowerCase();
    return savedHex === recomputedHex;
  } catch (e) {
    return false;
  }
}

(function main() {
  const inputPath = path.join(__dirname, 'input.txt');
  if (!fs.existsSync(inputPath)) {
    console.error('input.txt не найден');
    process.exit(2);
  }
  const input = fs.readFileSync(inputPath);
  
  const sha1Digest = sha1(input);
  fs.writeFileSync(path.join(__dirname, 'sha1.bin'), sha1Digest);
  fs.writeFileSync(path.join(__dirname, 'sha1.txt'), Buffer.from(toHex(sha1Digest)));
  console.log('SHA-1:');
  console.log(toHex(sha1Digest));
  console.log('sha1.bin записан, байт:', sha1Digest.length);

  const gostDigest = gost3411(input);
  fs.writeFileSync(path.join(__dirname, 'gost3411.bin'), gostDigest);
  fs.writeFileSync(path.join(__dirname, 'gost3411.txt'), Buffer.from(toHex(gostDigest)));
  console.log('');
  console.log('ГОСТ 34.11:');
  console.log(toHex(gostDigest));
  console.log('gost3411.bin записан, байт:', gostDigest.length);

  console.log('');
  const sha1OK = verifyDigestFromFile(input, path.join(__dirname, 'sha1.bin'), 'sha1');
  const gostOK = verifyDigestFromFile(input, path.join(__dirname, 'gost3411.bin'), 'gost3411');
  console.log('Проверка целостности SHA-1:', sha1OK ? 'OK' : 'FAIL');
  console.log('Проверка целостности GOST3411:', gostOK ? 'OK' : 'FAIL');
})();
