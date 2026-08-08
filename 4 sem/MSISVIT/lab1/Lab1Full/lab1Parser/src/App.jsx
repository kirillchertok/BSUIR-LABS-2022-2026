import {parser} from "./parse";
import React, {useState} from "react";
import {observer} from "mobx-react-lite";

function App() {
  const [code, setCode] = useState('');
  const [result, setResult] = useState([]);
  const [showResult, setShowResult] = useState(false);
  const [stringArray, setStringArray] = useState([]);

  const [etto1, setEtto1] = useState(0);
  const [etto2, setEtto2] = useState(0);
  const [n1, setN1] = useState(0);
  const [n2, setN2] = useState(0);
  const [v, setV] = useState(0);
  const [etto, setEtto] = useState(0);
  const [n, setN] = useState(0);



  const handleParse = (codeToParse) => {
    const tempResult = parser(codeToParse);
    setResult(tempResult.filter(item => item.quantity !== 0));
    setEtto1(tempResult.filter(item => item.type === 'operator' && item.quantity !== 0).length);

    setEtto2(tempResult.filter((item, index) => item.type === 'operand' && checkPrevious(tempResult, index, item.name)).length);

    setN1(tempResult.filter(item => item.type === 'operator').reduce((a, b) => a + b.quantity, 0));

    setN2(tempResult.filter((item, index) => item.type === 'operand' && checkPrevious(tempResult, index, item.name)).reduce((a, b) => a + b.quantity, 0));

    setEtto(tempResult.filter(item => item.type === 'operator' && item.quantity !== 0).length +
        tempResult.filter((item, index) => item.type === 'operand' && checkPrevious(tempResult, index, item.name)).length);

    setN(tempResult.filter(item => item.type === 'operator').reduce((a, b) => a + b.quantity, 0) +
        tempResult.filter((item, index) => item.type === 'operand' && checkPrevious(tempResult, index, item.name)).reduce((a, b) => a + b.quantity, 0));

    const Etto = tempResult.filter(item => item.type === 'operator' && item.quantity !== 0).length +
        tempResult.filter((item, index) => item.type === 'operand' && checkPrevious(tempResult, index, item.name)).length;

    const NBig = tempResult.filter(item => item.type === 'operator').reduce((a, b) => a + b.quantity, 0) +
        tempResult.filter((item, index) => item.type === 'operand' && checkPrevious(tempResult, index, item.name)).reduce((a, b) => a + b.quantity, 0)

    setV(Math.round(NBig * Math.log2(Etto)));
    setShowResult(true);
  }

  const handleBlur = () => {
    setEtto(0);
    setEtto1(0);
    setEtto2(0);
    setN(0);
    setN1(0);
    setN2(0);
    setV(0);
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
              <div className='table'>
                <a className='labelTable'>Operators</a>
                <div className='dataContainer'>
                  {result.map((item, index) => (
                      item.type === 'operator' &&
                      <li key={index} className='objectContainer'>
                        <p className='textObject'>{item.name} : <a style={{fontWeight: 700}}>{item.quantity}</a></p>
                      </li>
                  ))}
                </div>
              </div>
              <div className='table'>
                <a className='labelTable'>Operands</a>
                <div className='dataContainer'>
                {result.map((item, index) => (
                      item.type === 'operand' && checkPrevious(result, index, item.name) &&
                      <li key={index} className='objectContainer'>
                        <p className='textObject'>{item.name} : <a style={{fontWeight: 700}}>{item.quantity}</a></p>
                      </li>
                  ))}
                </div>
              </div>
              <div className='resultData'>
                <a>Vocabulary(1): {etto1}</a>
                <a>Vocabulary(2): {etto2}</a>
                <a>Vocabulary(H): {etto}</a>
                <a>Length(1): {n1}</a>
                <a>Length(2): {n2}</a>
                <a>Length(N): {n}</a>
                <a>Volume(V): {v}</a>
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
