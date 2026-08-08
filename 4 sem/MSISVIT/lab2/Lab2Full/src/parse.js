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
    {name:'if',quantity:0, type: 'operator'},
    {name:'else',quantity:0, type: 'operator'},
    {name:'switch',quantity:0, type: 'operator'},
    {name:'case',quantity:0, type: 'operator'},
    {name:'default',quantity:0, type: 'operator'},
    {name:'for',quantity:0, type: 'operator'},
    {name:'while',quantity:0, type: 'operator'},
    {name:'break',quantity:0, type: 'operator'},
    {name:'continue',quantity:0, type: 'operator'},
    {name:'throw',quantity:0, type: 'operator'},
    {name:'try',quantity:0, type: 'operator'},
    {name:'catch',quantity:0, type: 'operator'},
    {name:'finally',quantity:0, type: 'operator'}
]

let count = 0;

function findOperators(JavaCode){
    const operators = ["+", "-", "*", "/", "%", "<", ">", "=", "==", "!=", ">=", "<=", "&&", "||", "|", "&", "<<", ">>",
        "^", "+=", "-=", "*=", "/=", "&=", "%=", "|=", "^=", ">>=", "<<=","++","--","if","else","switch","case","default","for","while","break","continue","return","throw","try","catch","finally"]

    JavaCode.map((str) => {

        const regIncr = /\w+\+\+/
        const regDecr = /\w+\-\-/
        const regpreInc = /\+\+\w+/
        const regpreDecr = /\-\-\w+/
        for(let i = 0 ; i < operators.length ; i++){
            if(str.includes("\"")){
                str = str.replace(/("[^"]*")/g, '');
            }
            if(operators[i].length >=3){
                if(str.includes(operators[i])){
                    res.map((item) => {
                        if(item.name === operators[i]){
                            item.quantity++
                        }
                    })
                }
            }
            else if(operators[i] === "++")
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

    return res;
}

function getBranches(JavaCode, index, depthBranching){
    let reg = new RegExp("((while|if|else if|else)\s?\(.+\)\s*\{)|(for\s?\(.+\)\s*\{)|(case\s?\(.+\)\:)","g")
    let match
    if(JavaCode[index] !== null) {
        match = JavaCode[index].match(reg)
    }
    if(match !== null){
        if(match[0].includes("case")){
            depthBranching[index]++
            let j = index + 1
            while(j < JavaCode.length - 1  && !JavaCode[j].includes("default")){
                getBranches(JavaCode, j, depthBranching)
                j++;
            }
        }
        else{
            depthBranching[index]++
            let j = index + 1
            while(j < JavaCode.length - 1  && (JavaCode[j].indexOf("}") + 1 !== JavaCode[index].indexOf(match[0]) + 1)){
                /* console.log(JavaCode[index])
                console.log(JavaCode[j])
                console.log(JavaCode[j].indexOf("}") + 1)
                console.log(JavaCode[index].indexOf(match[0]) + 1) */
                getBranches(JavaCode, j, depthBranching)
                j++;
            }
        }
    }
}

function findBranching(JavaCode, depthBranching){
    for(let i = 0 ; i < JavaCode.length; i++){
        getBranches(JavaCode, i, depthBranching)
    }
}

function findConditions(JavaCode){
    for(let i = 0 ; i < JavaCode.length; i++){
        let reg = new RegExp("((while|if|else if|else)\s?\(.+\)\s*\{)|(for\s?\(.+\)\s*\{)|(case\s?\(.+\)\:)","g")
        let match = null
        if(JavaCode[i] !== null) {
            match = JavaCode[i].match(reg)
        }
        if(match !== null){
            count++
        }
    }
}

export default function parser(JavaCode) {
    let depthBranching = Array(JavaCode.length + 1).fill(0)

    findOperators(JavaCode)
    findBranching(JavaCode,depthBranching)
    findConditions(JavaCode)
    count--

    let maxBranching = Math.floor(Math.log(Math.max(...depthBranching) * 2)/Math.log(2)) - 1

    let amountOperators = 0
    res.map((operator) => {
        amountOperators += operator.quantity
    })

    let saturation = count / amountOperators

    console.log(count)
    console.log(saturation)
    console.log(maxBranching)
    console.log(depthBranching)

    count = 12
    return ({
        count: count,
        saturation: saturation,
        maxBranching: maxBranching
    })
}

/* // let javaCode =
//     `import java.util.Scanner;
//
// public class Main {
//     public static void main(String[] args) {
//         Scanner scanner = new Scanner(System.in);
//         int x;
//         int a = 1;
//         x = scanner.nextInt();
//
//         while (x > a) {
//             System.out.println(a);
//
//             if (a == 8) {
//                 System.out.println("a == 8");
//             }
//
//             a *= 2;
//         }
//
//         if (x == 0) {
//             System.out.println("x is null");
//         }
//
//         switch (x) {
//             case 1:
//                 System.out.println("x = 1");
//                 break;
//             case 2:
//                 System.out.println("x = 2");
//                 break;
//             case 3:
//                 System.out.println("x = 3");
//                 break;
//             case 4:
//                 System.out.println("x = 4");
//                 int input;
//                 input = scanner.nextInt();
//
//                 if (input == 1) {
//                     System.out.println("you enter 1");
//                     if (input == 2) {
//                         System.out.println("you enter 2");
//                         if (input == 3) {
//                             System.out.println("you enter 3");
//                         } else {
//                             System.out.println("impossible");
//                         }
//                     }
//                 }
//                 break;
//             default:
//                 System.out.println("Cant");
//         }
//     }
// }`
// let arrayStr = javaCode.split('\n') */