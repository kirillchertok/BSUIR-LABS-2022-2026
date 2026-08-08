import Lab1Task1 from './Lab1Task1';
import Lab1Task2 from './Lab1Task2';
import { Lab1Task3 } from './Lab1Task3';
import { Lab1Task4 } from './Lab1Task4';
import { Lab1Task5 } from './Lab1Task5';

interface Props {
    currentTask: number;
}

export const ChooseLab1Task = ({ currentTask }: Props) => {
    switch (currentTask) {
        case 1:
            return <Lab1Task1 />;
        case 2:
            return <Lab1Task2 />;
        case 3:
            return <Lab1Task3 />;
        case 4:
            return <Lab1Task4 />;
        case 5:
            return <Lab1Task5 />;
        default:
            return <div>No task</div>;
    }
};
