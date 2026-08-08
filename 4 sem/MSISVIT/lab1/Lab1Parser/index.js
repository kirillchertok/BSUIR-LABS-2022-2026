/* res.push({name:'qwe',quantity:13}) */
let res = [
    {name:'+',quantity:0, type: 'operator'},
    {name:'-',quantity:0, type: 'operator'},
    {name:'*',quantity:0, type: 'operator'},
    {name:'/',quantity:0, type: 'operator'},
    {name:'%',quantity:0, type: 'operator'},
    {name:'<',quantity:0, type: 'operator'},
    {name:'>',quantity:0, type: 'operator'},
    {name:'=',quantity:0, type: 'operator'},
    {name:'==',quantity:0, type: 'operator'},
    {name:'!=',quantity:0, type: 'operator'},
    {name:'>=',quantity:0, type: 'operator'},
    {name:'<=',quantity:0, type: 'operator'},
    {name:'&&',quantity:0, type: 'operator'},
    {name:'||',quantity:0, type: 'operator'},
    {name:'|',quantity:0, type: 'operator'},
    {name:'&',quantity:0, type: 'operator'},
    {name:'<<',quantity:0, type: 'operator'},
    {name:'>>',quantity:0, type: 'operator'},
    {name:'^',quantity:0, type: 'operator'},
    {name:'+=',quantity:0, type: 'operator'},
    {name:'-=',quantity:0, type: 'operator'},
    {name:'*=',quantity:0, type: 'operator'},
    {name:'/=',quantity:0, type: 'operator'},
    {name:'&=',quantity:0, type: 'operator'},
    {name:'%=',quantity:0, type: 'operator'},
    {name:'|=',quantity:0, type: 'operator'},
    {name:'^=',quantity:0, type: 'operator'},
    {name:'>>=',quantity:0, type: 'operator'},
    {name:'<<=',quantity:0, type: 'operator'},
    {name:'++',quantity:0, type: 'operator'},
    {name:'--',quantity:0, type: 'operator'},
    {name:'{}',quantity:0, type: 'operator'},
    {name:'[]',quantity:0, type: 'operator'},
    {name:'()',quantity:0, type: 'operator'},
    {name:';',quantity:0, type: 'operator'},
    {name:'while',quantity:0, type: 'operator'},
    {name:'for',quantity:0, type: 'operator'},
    {name:'if',quantity:0, type: 'operator'},
    {name:'else',quantity:0, type: 'operator'},
    {name:'elseif',quantity:0, type: 'operator'},
    {name:'switch',quantity:0, type: 'operator'},
]

function AddOperands(javaCode){
    const reg = /\b(?:int|short|byte|long|float|double|boolean|char|String)(?:\[)?(?:\])?\s+(\w+)\s*=/
    const testReg = new RegExp('\\b(?:int|short|byte|long|float|double|boolean|char|String)(?:\\[)?(?:\\])?\\s+(\\w+)\\s*=')
    /* console.log(testReg) */
    javaCode.map((str) => {
        let match = str.match(testReg)
        if(match){
            res.push({name:match[1] , quantity:0 , type: 'operand'})
        }
    })
    /* console.log(res) */
}

function FindOperands(javaCode){
    javaCode.map((str) => {
        for(let i = 41 ; i < res.length ; i++)
        {
            let reg = new RegExp("\\w*\\W(" + res[i].name + ")\\W\\w*" , "g")
            let match = str.match(reg)
            if(match){
                res[i].quantity += match.length
            }
        }
    })
}

function parser(JavaCode) {
    const operators = ["+", "-", "*", "/", "%", "<", ">", "=", "==", "!=", ">=", "<=", "&&", "||", "|", "&", "<<", ">>",
    "^", "+=", "-=", "*=", "/=", "&=", "%=", "|=", "^=", ">>=", "<<=","++","--","{}","[]","()",";","while","for","if","else","elseif","switch"]

    JavaCode.map((str) => {

        const regIncr = /\w+\+\+/
        const regDecr = /\w+\-\-/
        const regpreInc = /\+\+\w+/
        const regpreDecr = /\-\-\w+/
        /* console.log(str) */
        for(let i = 0 ; i < operators.length ; i++){
            //reg = new RegExp('\w*(\s)?\\' + operators[i] + '\(\s)?\w*')
            if(operators[i] === "++")
            {
                if(regIncr.test(str) || regpreInc.test(str)){
                    res.map((item) => {
                        if(item.name === operators[i]){
                            item.quantity++
                        }
                    })
                }
            }
            else if(operators[i] === "--"){
                if(regDecr.test(str) || regpreDecr.test(str)){
                    res.map((item) => {
                        if(item.name === operators[i]){
                            item.quantity++
                        }
                    })
                }
            }
            else if(operators[i] === "for" || operators[i] === "while" || operators[i] === ";" || operators[i] === "else" || operators[i] === "if" || operators[i] === "elseif" || operators[i] === "switch"  ){
                if(str.includes(operators[i])){
                    res.map((item) => {
                        if(item.name === operators[i]){
                            item.quantity++
                        }
                    })
                }
            }
            else if(operators[i] === "{}"){
                if(str.includes(operators[i][0]) || str.includes(operators[i][1])){
                    res.map((item) => {
                        if(item.name === operators[i]){
                            item.quantity++
                        }
                    })
                }
            }
            else if(operators[i] === "[]" || operators[i] === "()" ){
                let reg = new RegExp("\\" + operators[i][0],"g")
                let match = str.match(reg)
                if(match){
                    res.map((item) => {
                        if(item.name === operators[i]){
                            item.quantity += match.length
                        }
                    })
                }
            }
            else if(operators[i] === "||"){
                if(str.includes(operators[i])){
                    res.map((item) => {
                        if(item.name === operators[i]){
                            item.quantity++
                        }
                    })
                }
            }
            else{
                let reg = new RegExp("(\\w+)?\\s(\\" + operators[i] + ")\\s(\\w+)?","g")
                let match = str.match(reg)
                if(match){
                    res.map((item) => {
                        if(item.name === operators[i]){
                            item.quantity += match.length
                        }
                    })
                }
            }
        }
    })

    AddOperands(JavaCode)
    FindOperands(JavaCode)

    res.map((item) => {
        if( item.name === "{}"){
            item.quantity /= 2
        }
    })

    console.log(res.filter((item) => {
        return item.quantity !== 0
    }));
    console.log(res)
    return res;

}
let javacode = [
    "int result = 0",
    "long temp = 12",
    "for(int i = 0; i < source.length(); i++)",
    "if(source.charAt(i) == ch.charAt(temp) && source.charAt(i - 1 - temp) == ' ')",
    "temp++;",
    "if(temp == ch.length() && source.charAt(i - temp) == ' ' && source.charAt(i + 1) == ' ')",
    "result++;",
    "public static int CountOperator(String source, String ch)",
    "if(a > 10 || a > 123)"
]
parser(javacode)
