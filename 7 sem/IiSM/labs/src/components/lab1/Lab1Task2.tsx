import { useState } from 'react';

import { getRand } from '@/utils/getRandom';

function isFloat(str: string): boolean {
    return /^-?\d*\.\d+$/.test(str.trim());
}

export default function Lab1Task2() {
    const [input, setInput] = useState<string>('');
    const [output, setOutput] = useState<string>('');
    const [error, setError] = useState<string>('');

    const handleCalculate = () => {
        setError('');
        setOutput('');

        const probabilities = input.split(',').map(p => p.trim());
        const checker = probabilities.map(s => isFloat(s));

        if (checker.includes(false)) {
            setError('Please enter valid float values separated by commas');
            return;
        }

        const nums = probabilities.map(p => parseFloat(p));
        const generators: boolean[][] = [];

        for (const probability of nums) {
            if (probability >= 0 && probability <= 1) {
                generators.push(getRand(probability));
            } else {
                setError('All probabilities must be in range [0, 1]');
                return;
            }
        }

        const practical = generators.map(g => g.filter(v => v).length / g.length);

        setOutput(
            `
Theoretical probabilities: [${nums.map(p => p.toFixed(3)).join(', ')}]
Practical probabilities:  [${practical.map(p => p.toFixed(6)).join(', ')}]
        `.trim()
        );
    };

    return (
        <div>
            <h2>Task 2</h2>
            <div style={{ marginBottom: '15px' }}>
                <label>Enter probabilities separated by commas: </label>
                <input
                    type='text'
                    value={input}
                    onChange={e => setInput(e.target.value)}
                    placeholder='e.g. 0.2, 0.5, 0.8'
                    style={{ marginLeft: '10px', padding: '5px', width: '200px' }}
                />
                <button
                    onClick={handleCalculate}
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

            {output && (
                <div
                    style={{
                        padding: '15px',
                        backgroundColor: '#f0f8ff',
                        border: '1px solid #d1e7ff',
                        borderRadius: '5px',
                    }}
                >
                    <div style={{ fontWeight: 'bold', marginBottom: '10px' }}>Results:</div>
                    <div style={{ fontFamily: 'monospace', whiteSpace: 'pre-wrap' }}>{output}</div>
                </div>
            )}
        </div>
    );
}
