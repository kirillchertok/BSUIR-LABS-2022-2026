function decryptBuffer(cipherBuf) {
    let ptr = 0;
    const blocks = BI.readUint32BE(cipherBuf, ptr); ptr += 4;
    const chunks = [];
    const nBytes = Math.ceil(BI.bitLength(this.r.n)/8);

    for (let i=0;i<blocks;i++) {
      const L = BI.readUint32BE(cipherBuf, ptr); ptr += 4;
      const c = BI.bytesToBigIntBE(cipherBuf.slice(ptr, ptr+L)); ptr += L;
      const roots = this.r.sqrtAll(c);

      console.log(`Блок ${i+1}:`);
      let ok = false;
      for (const r of roots) {
        const rb = BI.bigIntToBytesBE(r, nBytes);
        const res = this._tryUnpackFromRootBytes(rb);
        const rb2 = BI.bigIntToMinimalBytesBE(r);
        const res2 = res ? null : this._tryUnpackFromRootBytes(rb2);

        if (res || res2) {
          console.log("Корень:", r.toString(16).slice(0, 15), "...<<=== выбранный");
          const payload = res ? res.payload : res2.payload;
          chunks.push(Buffer.from(payload));
          ok = true;
          break;
        } else {
          console.log("Корень:", r.toString(16).slice(0, 15), "...");
        }
      }
      if (!ok) throw new Error("Не удалось восстановить блок");
    }
    return Buffer.concat(chunks);
  }