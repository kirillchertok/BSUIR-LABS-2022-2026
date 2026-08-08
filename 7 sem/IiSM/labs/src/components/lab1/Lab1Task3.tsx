import { useState } from 'react';

export const Lab1Task3 = () => {
    const [input, setInput] = useState('');
    const [error, setError] = useState<string>('');
    const [result, setResult] = useState('');

    const handleClick = () => {
        setError('');
        setResult('');

        const probabilities = input.split(',').map(s => s.trim());
        if (probabilities.length !== 2) {
            setError('Please enter two numbers separated by a comma');
            return;
        }

        const nums = probabilities.map(s => parseFloat(s));
        if (nums.some(n => isNaN(n))) {
            setError('Input values must be numbers');
            return;
        }

        const [pA, pBA] = nums;
        if (pA < 0 || pA > 1 || pBA < 0 || pBA > 1) {
            setError('Probabilities must be in range [0,1]');
            return;
        }

        const pBnotA = 1 - pBA;
        const pAB = pA * pBA;
        const pA_notB = pA * (1 - pBA);
        const pNotA_B = (1 - pA) * pBnotA;
        const pNotA_notB = (1 - pA) * (1 - pBnotA);

        const events: Record<number, number> = { 0: 0, 1: 0, 2: 0, 3: 0 };
        const N = 1_000_000;

        for (let i = 0; i < N; i++) {
            const A = Math.random() < pA;
            let B: boolean;
            if (A) {
                B = Math.random() < pBA;
            } else {
                B = Math.random() < pBnotA;
            }

            if (A && B) events[0]++;
            else if (A && !B) events[1]++;
            else if (!A && B) events[2]++;
            else events[3]++;
        }

        const freq = Object.values(events).map(val => +(val / N).toFixed(6));

        setResult(
            `
Theoretical probabilities:
P(AB) = ${pAB.toFixed(6)}    P(A¬B) = ${pA_notB.toFixed(6)}
P(¬AB) = ${pNotA_B.toFixed(6)}    P(¬A¬B) = ${pNotA_notB.toFixed(6)}

Practical probabilities:
P(AB) = ${freq[0]}    P(A¬B) = ${freq[1]}
P(¬AB) = ${freq[2]}    P(¬A¬B) = ${freq[3]}
        `.trim()
        );
    };

    return (
        <div>
            <h2>Task 3</h2>
            <div style={{ marginBottom: '15px' }}>
                <label>Enter P(A) and P(B|A) separated by comma: </label>
                <input
                    value={input}
                    onChange={e => setInput(e.target.value)}
                    placeholder='e.g. 0.5, 0.7'
                    style={{ marginLeft: '10px', padding: '5px' }}
                />
                <button
                    onClick={handleClick}
                    style={{ marginLeft: '10px', padding: '5px 15px' }}
                >
                    Calculate
                </button>
            </div>

            {error && (
                <div
                    style={{
                        color: 'red',
                        marginBottom: '15px',
                        padding: '10px',
                        backgroundColor: '#ffe6e6',
                        border: '1px solid #ffcccc',
                    }}
                >
                    {error}
                </div>
            )}

            {result && (
                <div
                    style={{
                        padding: '15px',
                        backgroundColor: '#f0f8ff',
                        border: '1px solid #d1e7ff',
                        borderRadius: '5px',
                    }}
                >
                    <div style={{ fontWeight: 'bold', marginBottom: '10px' }}>Results:</div>
                    <div style={{ fontFamily: 'monospace', whiteSpace: 'pre-wrap' }}>{result}</div>
                </div>
            )}
        </div>
    );
};
