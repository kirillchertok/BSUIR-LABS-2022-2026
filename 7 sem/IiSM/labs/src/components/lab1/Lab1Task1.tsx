import { useState } from 'react';

import { getRand } from '@/utils/getRandom';

function isFloat(str: string): boolean {
    return /^-?\d*\.\d+$/.test(str);
}

export default function Lab1Task1() {
    const [input, setInput] = useState<string>('');
    const [output, setOutput] = useState<string>('');
    const [error, setError] = useState<string>('');

    const handleCalculate = () => {
        setError('');
        setOutput('');

        if (isFloat(input)) {
            const ans = parseFloat(input);
            if (ans >= 0 && ans <= 1) {
                const randomValues = getRand(ans);
                const practicalProbability =
                    randomValues.filter(v => v).length / randomValues.length;
                setOutput(
                    `Theoretical probability = ${ans}\nPractical probability = ${practicalProbability.toFixed(
                        6
                    )}`
                );
            } else {
                setError('Value must be in range [0, 1]');
            }
        } else {
            setError('Please enter a valid float value');
        }
    };

    return (
        <div>
            <h2>Task 1</h2>
            <div style={{ marginBottom: '15px' }}>
                <label>Enter probability (0..1): </label>
                <input
                    type='text'
                    value={input}
                    onChange={e => setInput(e.target.value)}
                    placeholder='e.g. 0.5'
                    style={{ marginLeft: '10px', padding: '5px' }}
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
                    <div style={{ fontFamily: 'monospace' }}>
                        {output.split('\n').map((line, index) => (
                            <div key={index}>{line}</div>
                        ))}
                    </div>
                </div>
            )}
        </div>
    );
}
