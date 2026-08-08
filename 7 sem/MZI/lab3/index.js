const fs = require("fs");
const path = require("path");
const crypto = require("crypto");

class BI {
  static bytesToBigIntBE(buf) {
    let r = 0n;
    for (let i = 0; i < buf.length; i++) r = (r << 8n) + BigInt(buf[i]);
    return r;
  }
  static bigIntToBytesBE(x, len = null) {
    if (x === 0n) {
      if (len === null) return Uint8Array.from([0]);
      return new Uint8Array(len);
    }
    let v = x;
    const parts = [];
    while (v > 0n) {
      parts.push(Number(v & 0xffn));
      v >>= 8n;
    }
    parts.reverse();
    if (len === null) return Uint8Array.from(parts);
    if (parts.length > len) return Uint8Array.from(parts.slice(parts.length - len));
    const out = new Uint8Array(len);
    out.set(parts, len - parts.length);
    return out;
  }
  static bigIntToMinimalBytesBE(x) {
    if (x === 0n) return Uint8Array.from([0]);
    const parts = [];
    let v = x;
    while (v > 0n) {
      parts.unshift(Number(v & 0xffn));
      v >>= 8n;
    }
    return Uint8Array.from(parts);
  }
  static bitLength(n) {
    if (n === 0n) return 0;
    return n.toString(2).length;
  }
  static writeUint32BE(n) {
    const b = Buffer.alloc(4);
    b.writeUInt32BE(n >>> 0, 0);
    return b;
  }
  static readUint32BE(buf, off) {
    return buf.readUInt32BE(off);
  }
  static toHex(buf) {
    return Buffer.from(buf).toString("hex");
  }
  static utf8BytesToStr(u) {
    return new TextDecoder().decode(u);
  }
}

class CRC {
  static crc16(buf) {
    let crc = 0xFFFF;
    for (let i = 0; i < buf.length; i++) {
      crc ^= (buf[i] << 8);
      for (let j = 0; j < 8; j++) {
        crc = (crc & 0x8000) ? ((crc << 1) ^ 0x1021) & 0xFFFF : ((crc << 1) & 0xFFFF);
      }
    }
    return crc & 0xFFFF;
  }
  static toBytesBE(v) {
    return Uint8Array.from([(v >>> 8) & 0xff, v & 0xff]);
  }
}

class Rabin {
  constructor(p, q) {
    this.p = p;
    this.q = q;
    this.n = p * q;
  }
  static async generate(bitsPerPrime = 512) {
    const p = await Rabin._genPrime(bitsPerPrime);
    let q;
    do { q = await Rabin._genPrime(bitsPerPrime); } while (q === p);
    return new Rabin(p, q);
  }
  static async _genPrime(bits) {
    while (true) {
      const bytes = Math.ceil(bits / 8);
      const rnd = crypto.randomBytes(bytes);
      rnd[0] |= 0x80;
      rnd[rnd.length - 1] |= 1;
      let p = BigInt("0x" + rnd.toString("hex"));
      const mod4 = p % 4n;
      if (mod4 !== 3n) p += (3n - mod4);
      if (await Rabin._isProbablePrime(p, 16)) return p;
    }
  }
  static async _isProbablePrime(n, k = 12) {
    if (n < 2n) return false;
    const small = [2n,3n,5n,7n,11n,13n,17n,19n,23n,29n];
    for (const s of small) { if (n === s) return true; if (n % s === 0n) return false; }
    let d = n - 1n, s = 0n;
    while ((d & 1n) === 0n) { d >>= 1n; s++; }
    const bases = [2n,3n,5n,7n,11n,13n];
    for (let i = 0; i < k; i++) {
      let a = i < bases.length ? bases[i] : BigInt("0x" + crypto.randomBytes(6).toString("hex"));
      a = (a % (n - 3n)) + 2n;
      let x = Rabin._modPow(a, d, n);
      if (x === 1n || x === n - 1n) continue;
      let cont = false;
      for (let r = 1n; r < s; r++) {
        x = (x * x) % n;
        if (x === n - 1n) { cont = true; break; }
      }
      if (cont) continue;
      return false;
    }
    return true;
  }
  static _modPow(base, exp, mod) {
    base = ((base % mod) + mod) % mod;
    let result = 1n;
    while (exp > 0n) {
      if (exp & 1n) result = (result * base) % mod;
      base = (base * base) % mod;
      exp >>= 1n;
    }
    return result;
  }
  _egcd(a,b) {
    let [x0,x1] = [1n,0n];
    let [y0,y1] = [0n,1n];
    while (b !== 0n) {
      const q = a / b;
      [a,b] = [b, a - q*b];
      [x0,x1] = [x1, x0 - q*x1];
      [y0,y1] = [y1, y0 - q*y1];
    }
    return {g:a, x:x0, y:y0};
  }
  _inv(a,m) {
    const r = this._egcd(a,m);
    return ((r.x % m) + m) % m;
  }
  encryptBigInt(m) {
    return (m * m) % this.n;
  }
  sqrtAll(c) {
    const p = this.p, q = this.q;
    const mp = Rabin._modPow(c, (p + 1n) / 4n, p);
    const mq = Rabin._modPow(c, (q + 1n) / 4n, q);
    const yp = this._inv(p, q);
    const yq = this._inv(q, p);
    const n = this.n;
    const r1 = (mp * q * yq + mq * p * yp) % n;
    const r2 = (n - r1) % n;
    const r3 = (mp * q * yq - mq * p * yp) % n;
    const r4 = (n - r3) % n;
    return [r1,r2,r3,r4];
  }
}

class RabinFile {
  constructor(rabin, header = Buffer.from("RBN")) {
    this.r = rabin;
    this.header = header;
  }
  maxPayloadBytes() {
    const bits = BI.bitLength(this.r.n) - 1;
    return Math.floor(bits / 8) - (this.header.length + 2 + 2);
  }
  package(payload) {
    const lenBuf = Buffer.alloc(2);
    lenBuf.writeUInt16BE(payload.length, 0);
    const crc = CRC.crc16(payload);
    const crcBuf = CRC.toBytesBE(crc);
    return Buffer.concat([this.header, lenBuf, payload, crcBuf]);
  }
  encryptBuffer(buf) {
    const max = this.maxPayloadBytes();
    const blocks = [];
    for (let off = 0; off < buf.length; off += max) {
      const chunk = buf.slice(off, Math.min(off + max, buf.length));
      const pkg = this.package(chunk);
      const m = BI.bytesToBigIntBE(pkg);
      const c = this.r.encryptBigInt(m);
      blocks.push(BI.bigIntToMinimalBytesBE(c));
    }
    const out = [];
    out.push(BI.writeUint32BE(blocks.length));
    for (const b of blocks) {
      out.push(BI.writeUint32BE(b.length));
      out.push(Buffer.from(b));
    }
    return Buffer.concat(out);
  }
  _tryUnpackFromRootBytes(bytes) {
    for (let off = 0; off <= bytes.length - (this.header.length+2+2); off++) {
      if (bytes[off] !== this.header[0]) continue;
      if (!Buffer.from(bytes.slice(off, off+this.header.length)).equals(this.header)) continue;
      const buf = Buffer.from(bytes.slice(off));
      const res = this._unpackage(buf);
      if (res) return res;
    }
    return null;
  }
  _unpackage(buf) {
    if (!Buffer.from(buf.slice(0, this.header.length)).equals(this.header)) return null;
    const len = buf.readUInt16BE(this.header.length);
    const expected = this.header.length + 2 + len + 2;
    if (buf.length < expected) return null;
    const payload = buf.slice(this.header.length+2, this.header.length+2+len);
    const crcGot = buf.readUInt16BE(this.header.length+2+len);
    if (crcGot !== CRC.crc16(payload)) return null;
    return {payload};
  }
  decryptBuffer(cipherBuf) {
    let ptr = 0;
    const blocks = BI.readUint32BE(cipherBuf, ptr); ptr += 4;
    const chunks = [];
    const nBytes = Math.ceil(BI.bitLength(this.r.n)/8);
    for (let i=0;i<blocks;i++) {
      const L = BI.readUint32BE(cipherBuf, ptr); ptr += 4;
      const c = BI.bytesToBigIntBE(cipherBuf.slice(ptr, ptr+L)); ptr += L;
      const roots = this.r.sqrtAll(c);
      let ok = false;
      for (const r of roots) {
        const rb = BI.bigIntToBytesBE(r, nBytes);
        const res = this._tryUnpackFromRootBytes(rb);
        if (res) {chunks.push(res.payload); ok = true; break;}
        const rb2 = BI.bigIntToMinimalBytesBE(r);
        const res2 = this._tryUnpackFromRootBytes(rb2);
        if (res2) {chunks.push(res2.payload); ok = true; break;}
      }
      if (!ok) throw new Error("Не удалось восстановить блок");
    }
    return Buffer.concat(chunks);
  }
}

(async () => {
  const bits = Number(process.argv[2]) || 512;
  const input = fs.readFileSync(path.join(__dirname,"input.txt"));
  const rabin = await Rabin.generate(bits);
  console.log("p =", rabin.p.toString(16));
  console.log("q =", rabin.q.toString(16));
  console.log("n =", rabin.n.toString(16));
  const rf = new RabinFile(rabin);
  const cipher = rf.encryptBuffer(input);
  fs.writeFileSync("ciphertext.bin", cipher);
  console.log("Зашифрованный текст (hex):", cipher.toString("hex"));
  const dec = rf.decryptBuffer(cipher);
  fs.writeFileSync("decrypted.txt", dec);
  console.log("Расшифрованный текст:", BI.utf8BytesToStr(dec));
})();
