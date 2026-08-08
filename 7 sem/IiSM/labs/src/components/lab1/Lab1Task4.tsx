import { useState } from 'react';

import { getRandGen } from '@/utils/getRandom';

export const Lab1Task4 = () => {
    const [input, setInput] = useState('');
    const [error, setError] = useState<string>('');
    const [result, setResult] = useState('');

    const handleClick = () => {
        setError('');
        setResult('');

        const probabilities = input.split(',').map(s => s.trim());
        if (probabilities.length < 2) {
            setError('Please enter at least two probabilities');
            return;
        }

        const nums = probabilities.map(s => parseFloat(s));
        if (nums.some(n => isNaN(n))) {
            setError('Input values must be numbers');
            return;
        }

        if (Math.abs(nums.reduce((a, b) => a + b, 0) - 1) > 1e-7) {
            setError('The sum of probabilities must be equal to 1');
            return;
        }

        if (nums.some(n => n < 0 || n > 1)) {
            setError('All probabilities must be in range [0,1]');
            return;
        }

        const gen = getRandGen(nums);
        const events = Array(nums.length).fill(0);
        console.log(events);
        const N = 1_000_000;

        for (let i = 0; i < N; i++) {
            const event = gen.next().value as boolean[];
            const ind = event.findIndex(v => v);
            if (ind >= 0) events[ind]++;
        }

        console.log(events);
        const practical = events.map(v => +(v / N).toFixed(6));

        setResult(
            `
Theoretical: [${nums.map(p => p.toFixed(3)).join(', ')}]
Practical:   [${practical.join(', ')}]
        `.trim()
        );
    };

    return (
        <div>
            <h2>Task 4</h2>
            <div style={{ marginBottom: '15px' }}>
                <label>Enter probabilities (sum=1): </label>
                <input
                    value={input}
                    onChange={e => setInput(e.target.value)}
                    placeholder='e.g. 0.2, 0.3, 0.5'
                    style={{ marginLeft: '10px', padding: '5px', width: '200px' }}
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
