import parser from './parse'
import React, {useState} from "react";
import {observer} from "mobx-react-lite";

function App() {
  const [code, setCode] = useState('');
  const [result, setResult] = useState([]);
  const [showResult, setShowResult] = useState(false);
  const [stringArray, setStringArray] = useState([]);

  const [count, setCount] = useState(0);
  const [saturation, setSaturation] = useState(0);
  const [maxBranching, setMaxBranching] = useState(0);



  const handleParse = (codeToParse) => {
    const tempResult = parser(codeToParse);
    setCount(tempResult.count);
    setSaturation(tempResult.saturation);
    setMaxBranching(tempResult.maxBranching);
    setResult(tempResult);
    setShowResult(true);
  }

  const handleBlur = () => {
    setCount(0);
    setSaturation(0);
    setMaxBranching(0);
    setShowResult(false);
  }

  const handleChange = (event) => {
    setCode(event.target.value);
    setStringArray(event.target.value.split('\n'));
  }

  const checkPrevious = (array, index, name) => {
    for(let i = 0; i < index; ++i) {
      if(array[i].name === name) {
        return false;
      }
    }
    return true;
  }

  return (
    <div className='background'>
      {showResult &&
          <div className='backgroundModal' onClick={() => handleBlur()}>
            <div className='modalWindow' onClick={(event) => event.stopPropagation()}>
              {/*<div className='table'>*/}
              {/*  <span className='labelTable'>Operators</span>*/}
              {/*  <div className='dataContainer'>*/}
              {/*    {result.map((item, index) => (*/}
              {/*        item.type === 'operator' &&*/}
              {/*        <li key={index} className='objectContainer'>*/}
              {/*          <p className='textObject'>{item.name} : <a style={{fontWeight: 700}}>{item.quantity}</a></p>*/}
              {/*        </li>*/}
              {/*    ))}*/}
              {/*  </div>*/}
              {/*</div>*/}
              {/*<div className='table'>*/}
              {/*  <span className='labelTable'>Operands</span>*/}
              {/*  <div className='dataContainer'>*/}
              {/*  {result.map((item, index) => (*/}
              {/*        item.type === 'operand' && checkPrevious(result, index, item.name) &&*/}
              {/*        <li key={index} className='objectContainer'>*/}
              {/*          <p className='textObject'>{item.name} : <a style={{fontWeight: 700}}>{item.quantity}</a></p>*/}
              {/*        </li>*/}
              {/*    ))}*/}
              {/*  </div>*/}
              {/*</div>*/}
              <div className='resultData'>
                <span>Абсолютная сложность CL (кол-во усл. опер): {count}</span>
                <span>Отн. Сложность (cl = CL/N): {saturation}</span>
                <span>Макс уровень вложенности (CLI): {maxBranching}</span>
              </div>
            </div>
          </div>
      }
      <textarea
          value={code}
          onChange={(event) => handleChange(event)}
          placeholder='Enter the code here...'
          className='textarea'
      />
      <button className='btnProceed' onClick={() => handleParse(stringArray)}>
        Proceed
      </button>
    </div>
  );
}

export default observer(App);
