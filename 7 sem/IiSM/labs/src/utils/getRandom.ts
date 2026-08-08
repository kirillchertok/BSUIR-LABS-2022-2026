import XorShift128Plus from './generator';

export function getRand(k: number, n: number = 1_000_000): boolean[] {
    const r = new XorShift128Plus();
    const result: boolean[] = [];
    for (let i = 0; i < n; i++) {
        result.push(r.nextDouble() <= k);
    }
    return result;
}

export function* getRandGen(probabilityList: number[]): Generator<boolean[]> {
    const sumList: number[] = [0];
    for (let i = 0; i < probabilityList.length; i++) {
        sumList.push(sumList[sumList.length - 1] + probabilityList[i]);
    }

    const N = 1_000_000;
    for (let i = 0; i < N; i++) {
        const event = Math.random();
        for (let j = 1; j < sumList.length; j++) {
            if (event <= sumList[j]) {
                const ans = Array(probabilityList.length).fill(false);
                ans[j - 1] = true;
                yield ans;
                break;
            }
        }
    }
}
