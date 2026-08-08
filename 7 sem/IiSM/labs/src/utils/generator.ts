export default class XorShift128Plus {
    state: [bigint, bigint];

    constructor() {
        const now = BigInt(Date.now());
        const s0 = now;
        const s1 = now / 2n;
        this.state = [s0, s1];
    }

    next(): bigint {
        let s1 = this.state[0];
        const s0 = this.state[1];

        this.state[0] = s0;
        s1 ^= s1 << 23n;
        s1 &= 0xffffffffffffffffn;
        this.state[1] = s1 ^ s0 ^ (s1 >> 17n) ^ (s0 >> 26n);

        return (this.state[1] + s0) & 0xffffffffffffffffn;
    }

    nextDouble(): number {
        return Number(this.next() & 0x1fffffffffffffn) / 2 ** 53;
    }
}
