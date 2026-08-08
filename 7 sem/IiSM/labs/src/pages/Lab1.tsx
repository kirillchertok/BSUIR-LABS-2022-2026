import './labs.scss';

import { useState } from 'react';

import { ChooseLab1Task } from '@/components/lab1/chooseLab1Task';

export const Lab1 = () => {
    const [currentTask, setCurrentTask] = useState<number>(1);

    return (
        <>
            <div className='container'>
                <h1>LAB1</h1>
                <h2>Choose task</h2>
                <div className='choose'>
                    <button onClick={() => setCurrentTask(1)}>1</button>
                    <button onClick={() => setCurrentTask(2)}>2</button>
                    <button onClick={() => setCurrentTask(3)}>3</button>
                    <button onClick={() => setCurrentTask(4)}>4</button>
                    <button onClick={() => setCurrentTask(5)}>5</button>
                </div>
                <ChooseLab1Task currentTask={currentTask} />
            </div>
        </>
    );
};
