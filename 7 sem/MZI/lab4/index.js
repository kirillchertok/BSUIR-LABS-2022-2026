const fs = require("fs");
const path = require("path");

const n = 64;
const k = 32;
const t = 3;

function randBit() {
  return Math.random() < 0.5 ? 1 : 0;
}

function zeros(rows, cols) {
  const m = new Array(rows);
  for (let i = 0; i < rows; i++) {
    m[i] = new Array(cols).fill(0);
  }
  return m;
}

function matMul(A, B) {
  const rows = A.length;
  const colsB = B[0].length;
  const colsA = A[0].length;
  const C = zeros(rows, colsB);

  for (let i = 0; i < rows; i++) {
    for (let j = 0; j < colsB; j++) {
      let s = 0;
      for (let r = 0; r < colsA; r++) {
        s ^= A[i][r] & B[r][j];
      }
      C[i][j] = s;
    }
  }
  return C;
}

function rowMulVecMat(row, mat) {
  const cols = mat[0].length;
  const L = row.length;
  const out = new Array(cols).fill(0);

  for (let j = 0; j < cols; j++) {
    let s = 0;
    for (let i = 0; i < L; i++) {
      s ^= row[i] & mat[i][j];
    }
    out[j] = s;
  }
  return out;
}

function matMulVec(mat, vec) {
  const rows = mat.length;
  const cols = mat[0].length;
  const out = new Array(rows).fill(0);

  for (let i = 0; i < rows; i++) {
    let s = 0;
    for (let j = 0; j < cols; j++) {
      s ^= mat[i][j] & vec[j];
    }
    out[i] = s;
  }
  return out;
}

function invertBinaryMatrix(A) {
  const n = A.length;
  const M = zeros(n, 2 * n);

  for (let i = 0; i < n; i++) {
    for (let j = 0; j < n; j++) M[i][j] = A[i][j];
    M[i][n + i] = 1;
  }

  let row = 0;
  for (let col = 0; col < n; col++) {
    let sel = -1;
    for (let r = row; r < n; r++) {
      if (M[r][col] === 1) {
        sel = r;
        break;
      }
    }
    if (sel === -1) continue;

    if (sel !== row) {
      const tmp = M[sel];
      M[sel] = M[row];
      M[row] = tmp;
    }

    for (let r = 0; r < n; r++) {
      if (r !== row && M[r][col] === 1) {
        for (let c = col; c < 2 * n; c++) {
          M[r][c] ^= M[row][c];
        }
      }
    }
    row++;
  }

  for (let i = 0; i < n; i++) {
    for (let j = 0; j < n; j++) {
      if ((i === j && M[i][j] !== 1) || (i !== j && M[i][j] !== 0)) return null;
    }
  }

  const inv = zeros(n, n);
  for (let i = 0; i < n; i++) for (let j = 0; j < n; j++) inv[i][j] = M[i][n + j];
  return inv;
}

function randomInvertibleMatrix(k) {
  for (;;) {
    const M = zeros(k, k);
    for (let i = 0; i < k; i++) for (let j = 0; j < k; j++) M[i][j] = randBit();
    const inv = invertBinaryMatrix(M);
    if (inv) return { M, inv };
  }
}

function randomPermutation(n) {
  const perm = [...Array(n).keys()];
  for (let i = n - 1; i > 0; i--) {
    const j = Math.floor(Math.random() * (i + 1));
    [perm[i], perm[j]] = [perm[j], perm[i]];
  }
  const inv = new Array(n);
  for (let i = 0; i < n; i++) inv[perm[i]] = i;
  return { perm, inv };
}

function applyInversePermutation(v, inv) {
  const o = new Array(v.length);
  for (let j = 0; j < v.length; j++) o[j] = v[inv[j]];
  return o;
}

function generateSystematicG(k, n) {
  const Qcols = n - k;
  const G = zeros(k, n);

  for (let i = 0; i < k; i++) G[i][i] = 1;
  for (let i = 0; i < k; i++) for (let j = 0; j < Qcols; j++) G[i][k + j] = randBit();

  return G;
}

function parityCheckFromG(G, k, n) {
  const Qcols = n - k;
  const H = zeros(Qcols, n);

  for (let i = 0; i < Qcols; i++) {
    for (let j = 0; j < k; j++) H[i][j] = G[j][k + i];
    H[i][k + i] = 1;
  }
  return H;
}

function xorVectors(a, b) {
  const o = new Array(a.length);
  for (let i = 0; i < a.length; i++) o[i] = a[i] ^ b[i];
  return o;
}

function combinationsIndices(n, w) {
  const res = [];
  function rec(s, l, c) {
    if (l === 0) {
      res.push(c.slice());
      return;
    }
    for (let i = s; i <= n - l; i++) {
      c.push(i);
      rec(i + 1, l - 1, c);
      c.pop();
    }
  }
  rec(0, w, []);
  return res;
}

function buildSyndromeTable(H, n, t) {
  const r = H.length;
  const m = new Map();
  const z = new Array(r).fill(0);
  m.set(z.join(''), new Array(n).fill(0));

  for (let w = 1; w <= t; w++) {
    const combs = combinationsIndices(n, w);
    for (const comb of combs) {
      const e = new Array(n).fill(0);
      for (const idx of comb) e[idx] = 1;
      const s = matMulVec(H, e);
      m.set(s.join(''), e);
    }
  }
  return m;
}

function textToBitsUtf8(str) {
  const buf = Buffer.from(str, 'utf8');
  const bits = [];
  for (let b of buf) for (let i = 7; i >= 0; i--) bits.push((b >> i) & 1);
  return bits;
}

function bitsToBuffer(bits) {
  const bytes = [];
  for (let i = 0; i < bits.length; i += 8) {
    let byte = 0;
    for (let j = 0; j < 8; j++) {
      const bit = (i + j < bits.length) ? bits[i + j] : 0;
      byte = (byte << 1) | bit;
    }
    bytes.push(byte);
  }
  return Buffer.from(bytes);
}

function bitsToUtf8String(bits) {
  const buf = bitsToBuffer(bits);
  return buf.toString('utf8').replace(/\0+$/, '');
}

function randomErrorVector(n, t) {
  const w = Math.floor(Math.random() * (t + 1));
  const idxs = [];
  const used = new Set();

  while (idxs.length < w) {
    const r = Math.floor(Math.random() * n);
    if (!used.has(r)) {
      used.add(r);
      idxs.push(r);
    }
  }
  const e = new Array(n).fill(0);
  for (const i of idxs) e[i] = 1;
  return e;
}

function extractMessageFromCodeword(v, k) {
  return v.slice(0, k);
}

function multiplyRowByMatrixRowMajor(row, mat) {
  return rowMulVecMat(row, mat);
}

(async () => {
  const G = generateSystematicG(k, n);
  const { M: S, inv: S_inv } = randomInvertibleMatrix(k);
  const { perm: P, inv: P_inv } = randomPermutation(n);

  const SG = matMul(S, G);
  const G1 = zeros(k, n);
  for (let i = 0; i < k; i++) for (let j = 0; j < n; j++) G1[i][j] = SG[i][P[j]];

  const H = parityCheckFromG(G, k, n);
  const syndromeTable = buildSyndromeTable(H, n, t);

  const input = fs.readFileSync(path.join(__dirname, "input.txt"), "utf8");
  const bits = textToBitsUtf8(input);

  const blocks = [];
  for (let i = 0; i < bits.length; i += k) {
    const b = bits.slice(i, i + k);
    while (b.length < k) b.push(0);
    blocks.push(b);
  }

  const cipherBits = [];
  for (const m of blocks) {
    const cNoErr = rowMulVecMat(m, G1);
    const z = randomErrorVector(n, t);
    const c = xorVectors(cNoErr, z);
    cipherBits.push(...c);
  }

  fs.writeFileSync("ciphertext.bin", bitsToBuffer(cipherBits));
  console.log("S =", S.map(r => r.join('')).slice(0, 3).join(''), "...");
  console.log("P =", P.join(','));
  console.log("G1 (первая строка) =", G1[0].join(''));

  const cipherRead = fs.readFileSync("ciphertext.bin");
  const cbits = [];
  for (let byte of cipherRead) for (let i = 7; i >= 0; i--) cbits.push((byte >> i) & 1);

  const cipherBlocks = [];
  for (let i = 0; i < cbits.length; i += n) {
    const b = cbits.slice(i, i + n);
    while (b.length < n) b.push(0);
    cipherBlocks.push(b);
  }

  const recBits = [];
  for (const c of cipherBlocks) {
    const c1 = applyInversePermutation(c, P_inv);
    const s = matMulVec(H, c1);
    const e = syndromeTable.get(s.join('')) || new Array(n).fill(0);
    const v = xorVectors(c1, e);
    const mS = extractMessageFromCodeword(v, k);
    const m = multiplyRowByMatrixRowMajor(mS, S_inv);
    recBits.push(...m);
  }

  const decrypted = bitsToUtf8String(recBits);
  fs.writeFileSync("decrypted.txt", decrypted);

  console.log("Зашифрованный текст (hex):", fs.readFileSync("ciphertext.bin").toString("hex"));
  console.log("Расшифрованный текст:", decrypted);
})();
