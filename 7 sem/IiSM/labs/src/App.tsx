import { Route, Routes } from 'react-router-dom';

import { LABS } from './constants/labs';

function App() {
    return (
        <>
            <Routes>
                {LABS.map(lab => (
                    <Route
                        key={lab.path}
                        path={lab.path}
                        element={lab.element}
                    />
                ))}
            </Routes>
        </>
    );
}

export default App;
