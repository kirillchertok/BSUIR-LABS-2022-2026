const fs = require("fs");
const path = require("path");
const crypto = require("crypto");

function mod(a, m) {
  const r = a % m;
  return r >= 0n ? r : r + m;
}

function modInv(a, m) {
  let [a0, m0] = [mod(a, m), m];
  let [x0, x1] = [1n, 0n];
  while (m0 !== 0n) {
    const q = a0 / m0;
    [a0, m0] = [m0, a0 - q * m0];
    [x0, x1] = [x1, x0 - q * x1];
  }
  if (a0 !== 1n) throw new Error("modInv: no inverse");
  return mod(x0, m);
}

function pointAdd(P, Q, curve) {
  const p = curve.p;
  const a = curve.a;
  if (P === null) return Q;
  if (Q === null) return P;
  let [x1, y1] = P;
  let [x2, y2] = Q;
  x1 = mod(x1, p);
  y1 = mod(y1, p);
  x2 = mod(x2, p);
  y2 = mod(y2, p);
  if (x1 === x2 && y1 === mod(-y2, p)) return null;
  let lambda;
  if (x1 === x2 && y1 === y2) {
    const num = mod(3n * x1 * x1 + a, p);
    const den = modInv(mod(2n * y1, p), p);
    lambda = mod(num * den, p);
  } else {
    const num = mod(y2 - y1, p);
    const den = modInv(mod(x2 - x1, p), p);
    lambda = mod(num * den, p);
  }
  const xr = mod(lambda * lambda - x1 - x2, p);
  const yr = mod(lambda * (x1 - xr) - y1, p);
  return [xr, yr];
}

function scalarMult(k, P, curve) {
  let N = P;
  let R = null;
  let kk = k;
  while (kk > 0n) {
    if (kk & 1n) R = pointAdd(R, N, curve);
    N = pointAdd(N, N, curve);
    kk >>= 1n;
  }
  return R;
}

function bigIntTo32BufferBE(x) {
  const hex = x.toString(16).padStart(64, "0");
  return Buffer.from(hex, "hex");
}
function buf32ToBigIntBE(buf) {
  return BigInt("0x" + Buffer.from(buf).toString("hex"));
}

function randomBigIntBelow(q) {
  const bytes = Math.ceil(q.toString(16).length / 2);
  while (true) {
    const rnd = BigInt("0x" + crypto.randomBytes(bytes).toString("hex"));
    const r = (rnd % (q - 1n)) + 1n;
    if (r > 0n && r < q) return r;
  }
}

const S_gost = Uint8Array.from([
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

const C_gost = [];
for (let i = 0; i < 12; i++) {
  C_gost.push(new Uint8Array(64));
  C_gost[i][63] = i + 1;
}

function X_transform(a, b) {
  const out = new Uint8Array(64);
  for (let i = 0; i < 64; i++) out[i] = a[i] ^ b[i];
  return out;
}

function S_transform(X) {
  const out = new Uint8Array(64);
  for (let i = 0; i < 64; i++) out[i] = S_gost[X[i]];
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
  let tmp = X_transform(K, C_gost[round]);
  tmp = LPS(tmp);
  return tmp;
}

function E_gost(K, m) {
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

function g_gost(h, N, m) {
  let K = X_transform(h, N);
  K = LPS(K);
  const t = E_gost(K, m);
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
    const newH = g_gost(h, N, m);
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
  const newH1 = g_gost(h, N, last);
  for (let i = 0; i < 64; i++) h[i] = newH1[i];
  N = addBitsLE(N, rem * 8);
  Sigma = add512(Sigma, last);
  const newH2 = g_gost(h, N, Sigma); 
  for (let i = 0; i < 64; i++) h[i] = newH2[i];
  const out = Buffer.alloc(64);
  for (let i = 0; i < 64; i++) out[i] = h[i];
  return out;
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

class Curve {
  constructor(params) {
    this.p = params.p;
    this.a = params.a;
    this.b = params.b;
    this.G = [params.Gx, params.Gy];
    this.q = params.q;
  }
}

const secp256k1 = new Curve({
  p: BigInt("0xFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFEFFFFFC2F"),
  a: 0n,
  b: 7n,
  Gx: BigInt("0x79BE667EF9DCBBAC55A06295CE870B07029BFCDB2DCE28D959F2815B16F81798"),
  Gy: BigInt("0x483ADA7726A3C4655DA4FBFC0E1108A8FD17B448A68554199C47D08FFB10D4B8"),
  q: BigInt("0xFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFEBAAEDCE6AF48A03BBFD25E8CD0364141"),
});

class ElGamalEC {
  constructor(curve) {
    this.curve = curve;
  }

  generateKeyPair() {
    const d = randomBigIntBelow(this.curve.q);
    const Q = scalarMult(d, this.curve.G, this.curve);
    return { d, Q };
  }

  deriveKeyFromSharedPoint(sharedPoint) {
    if (!sharedPoint) throw new Error("deriveKeyFromSharedPoint: null");
    const x = sharedPoint[0];
    const xbuf = Buffer.from(x.toString(16), "hex");
    
    const hash = gost3411(xbuf);
    
    return hash.slice(0, 32);
  }

  encrypt(plaintextBuf, publicKey) {
    const k = randomBigIntBelow(this.curve.q);
    const C1 = scalarMult(k, this.curve.G, this.curve);
    if (C1 === null) throw new Error("bad ephemeral point");
    const shared = scalarMult(k, publicKey, this.curve);    
    const symKey = this.deriveKeyFromSharedPoint(shared);
    
    const iv = crypto.randomBytes(16);
    const belt = new BelT(new Uint8Array(symKey));
    const ct = beltCFBEncrypt(belt, new Uint8Array(iv), new Uint8Array(plaintextBuf));
    
    const c1x = bigIntTo32BufferBE(C1[0]);
    const c1y = bigIntTo32BufferBE(C1[1]);
    const out = Buffer.concat([c1x, c1y, iv, Buffer.from(ct)]);
    return out;
  }

  decrypt(cipherBuf, privateKey) {
    const c1x = cipherBuf.slice(0, 32);
    const c1y = cipherBuf.slice(32, 64);
    const iv = cipherBuf.slice(64, 80);
    const ct = cipherBuf.slice(80);
    const C1 = [buf32ToBigIntBE(c1x), buf32ToBigIntBE(c1y)];
    const shared = scalarMult(privateKey, C1, this.curve);
    const symKey = this.deriveKeyFromSharedPoint(shared);
    
    const belt = new BelT(new Uint8Array(symKey));
    const pt = beltCFBDecrypt(belt, new Uint8Array(iv), new Uint8Array(ct));
    
    return Buffer.from(pt);
  }
}

(async () => {
  try {
    const curve = secp256k1;
    const eg = new ElGamalEC(curve);
    const inputPath = path.join(__dirname, "input.txt");
    if (!fs.existsSync(inputPath)) {
      console.error("Place input.txt in the same folder");
      process.exit(2);
    }
    const plaintext = fs.readFileSync(inputPath);

    const { d, Q } = eg.generateKeyPair();
    console.log("Private d =", d.toString(16));
    console.log("Public Q.x =", Q[0].toString(16));
    console.log("Public Q.y =", Q[1].toString(16));

    const ciphertext = eg.encrypt(plaintext, Q);
    fs.writeFileSync("ciphertext.bin", ciphertext);
    console.log("Зашифрованный текст (hex):", ciphertext.toString("hex"));

    const decrypted = eg.decrypt(ciphertext, d);
    fs.writeFileSync("decrypted.txt", decrypted);
    try {
      console.log("Расшифрованный текст:", decrypted.toString("utf8"));
    } catch {
      console.log("Расшифрованный бинарный (не-utf8) - записан в decrypted.txt");
    }
  } catch (e) {
    console.error("Ошибка:", e);
    process.exit(1);
  }
})();