const fs = require('fs');
const path = require('path');

const S = Uint8Array.from([
    0xfc, 0xee, 0xdd, 0x11, 0xcf, 0x6e, 0x31, 0x16, 0xfb, 0xc4, 0xfa, 0xda, 0x23, 0xc5, 0x04, 0x4d,
    0xe9, 0x77, 0xf0, 0xdb, 0x93, 0x2e, 0x99, 0xba, 0x17, 0x36, 0xf1, 0xbb, 0x14, 0xcd, 0x5f, 0xc1,
    0xf9, 0x18, 0x65, 0x5a, 0xe2, 0x5c, 0xef, 0x21, 0x81, 0x1c, 0x3c, 0x42, 0x8b, 0x01, 0x8e, 0x4f,
    0x05, 0x84, 0x02, 0xae, 0xe3, 0x6a, 0x8f, 0xa0, 0x06, 0x0b, 0xed, 0x98, 0x7f, 0xd4, 0xd3, 0x1f,
    0xeb, 0x34, 0x2c, 0x51, 0xea, 0xc8, 0x48, 0xab, 0xf2, 0x2a, 0x68, 0xa2, 0xfd, 0x3a, 0xce, 0xcc,
    0xb5, 0x70, 0x0e, 0x56, 0x08, 0x0c, 0x76, 0x12, 0xbf, 0x72, 0x13, 0x47, 0x9c, 0xb7, 0x5d, 0x87,
    0x15, 0xa1, 0x96, 0x29, 0x10, 0x7b, 0x9a, 0xc7, 0xf3, 0x91, 0x78, 0x6f, 0x9d, 0x9e, 0xb2, 0xb1,
    0x32, 0x75, 0x19, 0x3d, 0xff, 0x35, 0x8a, 0x7e, 0x6d, 0x54, 0xc6, 0x80, 0xc3, 0xbd, 0x0d, 0x57,
    0xdf, 0xf5, 0x24, 0xa9, 0x3e, 0xa8, 0x43, 0xc9, 0xd7, 0x79, 0xd6, 0xf6, 0x7c, 0x22, 0xb9, 0x03,
    0xe0, 0x0f, 0xec, 0xde, 0x7a, 0x94, 0xb0, 0xbc, 0xdc, 0xe8, 0x28, 0x50, 0x4e, 0x33, 0x0a, 0x4a,
    0xa7, 0x97, 0x60, 0x73, 0x1e, 0x00, 0x62, 0x44, 0x1a, 0xb8, 0x38, 0x82, 0x64, 0x9f, 0x26, 0x41,
    0xad, 0x45, 0x46, 0x92, 0x27, 0x5e, 0x55, 0x2f, 0x8c, 0xa3, 0xa5, 0x7d, 0x69, 0xd5, 0x95, 0x3b,
    0x07, 0x58, 0xb3, 0x40, 0x86, 0xac, 0x1d, 0xf7, 0x30, 0x37, 0x6b, 0xe4, 0x88, 0xd9, 0xe7, 0x89,
    0xe1, 0x1b, 0x83, 0x49, 0x4c, 0x3f, 0xf8, 0xfe, 0x8d, 0x53, 0xaa, 0x90, 0xca, 0xd8, 0x85, 0x61,
    0x20, 0x71, 0x67, 0xa4, 0x2d, 0x2b, 0x09, 0x5b, 0xcb, 0x9b, 0x25, 0xd0, 0xbe, 0xe5, 0x6c, 0x52,
    0x59, 0xa6, 0x74, 0xd2, 0xe6, 0xf4, 0xb4, 0xc0, 0xd1, 0x66, 0xaf, 0xc2, 0x39, 0x4b, 0x63, 0xb6,
]);
const Tau = Uint8Array.from([
    0, 8, 16, 24, 32, 40, 48, 56, 1, 9, 17, 25, 33, 41, 49, 57, 2, 10, 18, 26, 34, 42, 50, 58, 3,
    11, 19, 27, 35, 43, 51, 59, 4, 12, 20, 28, 36, 44, 52, 60, 5, 13, 21, 29, 37, 45, 53, 61, 6, 14,
    22, 30, 38, 46, 54, 62, 7, 15, 23, 31, 39, 47, 55, 63,
]);
const A = [
    0x8e, 0x20, 0xfa, 0xa7, 0x2b, 0xa0, 0xb4, 0x60, 0x5c, 0x3a, 0x79, 0x6f, 0x98, 0x8b, 0x1d, 0xd5,
    0x4a, 0xfc, 0x28, 0x6c, 0x3e, 0xd7, 0x7f, 0x9e, 0xa3, 0x64, 0x8d, 0x5a, 0x59, 0x17, 0x7b, 0x4e,
    0x1c, 0x2f, 0x6b, 0x91, 0xd1, 0x44, 0xb7, 0xed, 0xce, 0x0b, 0x3b, 0x84, 0x5f, 0x3d, 0x0d, 0x09,
    0xff, 0x7e, 0xe0, 0x13, 0xdb, 0xf2, 0x1b, 0x87, 0x69, 0x7a, 0x12, 0x2a, 0x59, 0xab, 0x78, 0x01,
];
const CARR = [];
for (let i = 0; i < 12; i++) {
    CARR.push(new Uint8Array(64));
    CARR[i][63] = i + 1;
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
            for (let m = 0; m < 8; m++) out[i * 8 + m] = res[m];
        }
        return out;
    }
}
function LPS(X) {
    return L_transform(P_transform(S_transform(X)));
}
function add512(a, b) {
    const out = new Uint8Array(64);
    let carry = 0;
    for (let i = 63; i >= 0; i--) {
        const sum = a[i] + b[i] + carry;
        out[i] = sum & 0xff;
        carry = sum >>> 8;
    }
    return out;
}
function addBitsLE(N, bits) {
    const add = new Uint8Array(64);
    let val = bits >>> 0;
    for (let i = 0; i < 8; i++) {
        add[i] = val & 0xff;
        val >>>= 8;
    }
    return add512(N, add);
}
function keySchedule(K, round) {
    let tmp = X_transform(K, CARR[round]);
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
    if (a0 !== 1n) throw new Error('no inv');
    return mod(x0, m);
}
function pointAdd(P, Q, curve) {
    const p = curve.p,
        a = curve.a;
    if (P === null) return Q;
    if (Q === null) return P;
    const [x1, y1] = P;
    const [x2, y2] = Q;
    if (x1 === x2 && y1 === mod(-y2, p)) return null;
    let lambda;
    if (x1 === x2 && y1 === y2) {
        const num = (3n * x1 * x1 + a) % p;
        const den = modInv((2n * y1) % p, p);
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

const curve = {
    p: BigInt('0xFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFEFFFFFC2F'),
    a: 0n,
    b: 7n,
    Gx: BigInt('0x79BE667EF9DCBBAC55A06295CE870B07029BFCDB2DCE28D959F2815B16F81798'),
    Gy: BigInt('0x483ADA7726A3C4655DA4FBFC0E1108A8FD17B448A68554199C47D08FFB10D4B8'),
    q: BigInt('0xFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFEBAAEDCE6AF48A03BBFD25E8CD0364141'),
};

function randomBigIntBelow(n) {
    const hexLen = Math.ceil(Number(n.toString(16).length));
    let r;
    do {
        let hex = '';
        for (let i = 0; i < hexLen; i++) {
            const d = Math.floor(Math.random() * 16);
            hex += d.toString(16);
        }
        r = BigInt('0x' + hex);
        r = (r % (n - 1n)) + 1n;
    } while (r >= n);
    return r;
}
function bytesFromString(s) {
    return new TextEncoder().encode(s);
}
function bigIntFromBytesBE(bytes) {
    let r = 0n;
    for (const b of bytes) r = (r << 8n) + BigInt(b);
    return r;
}

function generateKeyPair() {
    const d = randomBigIntBelow(curve.q - 1n);
    const Q = scalarMult(d, [curve.Gx, curve.Gy], curve);
    return { d, Q };
}

function signMessage(messageBytes, d) {
    const h = gost3411(messageBytes);
    let e = bigIntFromBytesBE(h) % curve.q;
    if (e === 0n) e = 1n;
    while (true) {
        const k = randomBigIntBelow(curve.q - 1n);
        const C = scalarMult(k, [curve.Gx, curve.Gy], curve);
        if (C === null) continue;
        const r = C[0] % curve.q;
        if (r === 0n) continue;
        const s = (k * e + d * r) % curve.q;
        if (s === 0n) continue;
        return { r, s };
    }
}

function verifyMessage(messageBytes, Q, signature) {
    const r = signature.r,
        s = signature.s;
    if (r <= 0n || r >= curve.q || s <= 0n || s >= curve.q) return false;
    const h = gost3411(messageBytes);
    let e = bigIntFromBytesBE(h) % curve.q;
    if (e === 0n) e = 1n;
    const v = modInv(e, curve.q);
    const z1 = (s * v) % curve.q;
    const z2 = ((curve.q - r) * v) % curve.q;
    const P1 = scalarMult(z1, [curve.Gx, curve.Gy], curve);
    const P2 = scalarMult(z2, Q, curve);
    const C = pointAdd(P1, P2, curve);
    if (C === null) return false;
    const R = C[0] % curve.q;
    return R === r;
}

(async () => {
    try {
        const inputPath = path.join(__dirname, 'input.txt');
        if (!fs.existsSync(inputPath)) {
            console.error('Place input.txt');
            process.exit(2);
        }
        const messageBytes = fs.readFileSync(inputPath);
        const { d, Q } = generateKeyPair();
        const signature = signMessage(messageBytes, d);
        const signatureObj = {
            publicKey: { x: Q[0].toString(16), y: Q[1].toString(16) },
            signature: { r: signature.r.toString(16), s: signature.s.toString(16) },
            privateKey: d.toString(16),
        };
        fs.writeFileSync('signature.json', JSON.stringify(signatureObj, null, 2), 'utf8');
        const ok = verifyMessage(messageBytes, Q, signature);
        console.log('Подпись проверена:', ok ? 'УСПЕХ' : 'НЕУДАЧА');
        console.log('private d =', d.toString(16));
        console.log('public Q.x =', Q[0].toString(16));
        console.log('public Q.y =', Q[1].toString(16));
        console.log('r =', signature.r.toString(16));
        console.log('s =', signature.s.toString(16));
    } catch (e) {
        console.error('Ошибка:', e);
        process.exit(1);
    }
})();
