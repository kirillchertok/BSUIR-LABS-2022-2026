using System;
using static System.Runtime.InteropServices.JavaScript.JSType;

namespace _253502_Chertok_lab1
{
    public partial class MainPage : ContentPage
    {
        bool divideZero = false;
        bool WasSpecialOperationBefore = false;
        bool WasAnyOperationBefore = false;
        bool WasEqualsOperationBefore = false;

        public MainPage()
        {
            InitializeComponent();
        }

        private void OnBtnClicked(object sender, EventArgs e)
        {
            if (divideZero)
            {
                this.currentLabel.Text = "0";
                this.memoryLabel.Text = "";
            }
            var button = sender as Button;
            string buttonText = button != null ? button.Text : string.Empty;
            if(buttonText == "1" 
                || buttonText == "2" 
                || buttonText == "3" 
                || buttonText == "4" 
                || buttonText == "5" 
                || buttonText == "6" 
                || buttonText == "7" 
                || buttonText == "8" 
                || buttonText == "9" 
                || buttonText == "0")
            {
                divideZero = false;
                SetActive();
                if (WasEqualsOperationBefore)
                {
                    this.memoryLabel.Text = "";
                    this.currentLabel.Text = "0";
                }
                if(this.currentLabel.Text == "0" || WasAnyOperationBefore)
                {
                    this.currentLabel.Text = buttonText;
                }
                else
                {
                    this.currentLabel.Text += buttonText;
                }
                WasEqualsOperationBefore = false;
                WasAnyOperationBefore = false;
            }
            else if (buttonText == "%")
            {
                if(this.memoryLabel.Text == "" || this.memoryLabel.Text == "0" || this.currentLabel.Text == "0")
                {
                    this.memoryLabel.Text = "0";
                    this.currentLabel.Text = "0";
                }
                else
                {
                    string numStr = GetNumberMemory();
                    double num;
                    if(numStr.Contains(','))
                    {
                        numStr.Replace(",", ".");
                    }
                    num = Double.Parse(numStr);
                    int persent = Int32.Parse(this.currentLabel.Text);
                    double PersentNum = (num * persent) / 100;

                    this.memoryLabel.Text += PersentNum.ToString();
                    this.currentLabel.Text = PersentNum.ToString();
                }
                WasAnyOperationBefore = true;
            }
            else if (buttonText == "CE")
            {
                if (divideZero)
                {
                    divideZero = false;
                    SetActive();
                }
                if (WasEqualsOperationBefore)
                {
                    this.memoryLabel.Text = "";
                    WasSpecialOperationBefore = false;
                    WasAnyOperationBefore = false;
                    WasEqualsOperationBefore = false;
                }
                this.currentLabel.Text = "0";
            }
            else if (buttonText == "C")
            {
                if (divideZero)
                {
                    divideZero = false;
                    SetActive();
                }
                WasSpecialOperationBefore = false;
                WasAnyOperationBefore = false;
                WasEqualsOperationBefore = false;
                this.currentLabel.Text = "0";
                this.memoryLabel.Text = "";
            }
            else if (buttonText == "BACK")
            {
                if (divideZero)
                {
                    divideZero = false;
                    SetActive();
                }
                if (this.currentLabel.Text.Length == 1)
                {
                    this.currentLabel.Text = "0";
                }
                else
                {
                    this.currentLabel.Text = this.currentLabel.Text.Substring(0, this.currentLabel.Text.Length - 1);
                }
            }
            else if (buttonText == "1/x")
            {
                if(WasEqualsOperationBefore)
                {
                    this.memoryLabel.Text = "";
                    WasEqualsOperationBefore = false;
                }
                if(this.currentLabel.Text == "0")
                {
                    DivideZero();
                    this.memoryLabel.Text = "1/(0)";
                }
                else
                {
                    string numStr = this.currentLabel.Text;
                    if (numStr.Contains(','))
                    {
                        numStr.Replace(",", ".");
                    }

                    this.memoryLabel.Text += "1/(" + this.currentLabel.Text + ")";
                    this.currentLabel.Text = (Math.Round((1/double.Parse(numStr)),9)).ToString().Replace(".", ",");

                    WasSpecialOperationBefore = true;
                }
                WasAnyOperationBefore = true;
            }
            else if (buttonText == "x^2")
            {
                if (WasEqualsOperationBefore)
                {
                    this.memoryLabel.Text = "";
                    WasEqualsOperationBefore = false;
                }
                string numStr = this.currentLabel.Text;
                if (numStr.Contains(','))
                {
                    numStr = numStr.Replace(",", ".");
                }
                double num = Double.Parse(numStr);

                this.currentLabel.Text = (num * num).ToString().Replace(".", ",");
                this.memoryLabel.Text += "(" + num.ToString().Replace(".", ",") + ")^2";

                WasSpecialOperationBefore = true;
                WasAnyOperationBefore = true;
            }
            else if (buttonText == "sqrt")
            {
                if (WasEqualsOperationBefore)
                {
                    this.memoryLabel.Text = "";
                    WasEqualsOperationBefore = false;
                }
                string numStr = this.currentLabel.Text;
                if (numStr.Contains(','))
                {
                    numStr = numStr.Replace(",", ".");
                }
                double num = Double.Parse(numStr);

                this.currentLabel.Text = (Math.Round(Math.Sqrt(num),9)).ToString().Replace(".", ",");
                this.memoryLabel.Text += "sqrt(" + num.ToString().Replace(".", ",") + ")";

                WasSpecialOperationBefore = true;
                WasAnyOperationBefore = true;
            }
            else if (buttonText == "/")
            {
                if (this.memoryLabel.Text == "" || WasEqualsOperationBefore)
                {
                    this.memoryLabel.Text = "";
                    this.memoryLabel.Text += this.currentLabel.Text + " / ";
                    WasEqualsOperationBefore = false;
                }
                else if(this.memoryLabel.Text.Contains('/'))
                {

                }
                else if (this.memoryLabel.Text == GetNumberMemory())
                {
                    this.memoryLabel.Text += " / ";
                }
                else
                {
                    if (this.currentLabel.Text == GetNumberMemory())
                    {
                        if (this.memoryLabel.Text.Contains('+'))
                        {
                            this.memoryLabel.Text.Replace("+", "/");
                        }
                        else if (this.memoryLabel.Text.Contains('-'))
                        {
                            this.memoryLabel.Text.Replace("-", "/");
                        }
                        else if (this.memoryLabel.Text.Contains('*'))
                        {
                            this.memoryLabel.Text.Replace("*", "/");
                        }
                    }
                    else
                    {

                    }
                }
                WasAnyOperationBefore = true;
            }
            else if (buttonText == "*")
            {
                if (this.memoryLabel.Text == "" || WasEqualsOperationBefore)
                {
                    this.memoryLabel.Text = "";
                    this.memoryLabel.Text += this.currentLabel.Text + " * ";
                    WasEqualsOperationBefore = false;
                }
                else if (this.memoryLabel.Text.Contains('*'))
                {

                }
                else if (this.memoryLabel.Text == GetNumberMemory())
                {
                    this.memoryLabel.Text += " * ";
                }
                else
                {
                    if(this.currentLabel.Text == GetNumberMemory())
                    {
                        if (this.memoryLabel.Text.Contains('+'))
                        {
                            this.memoryLabel.Text.Replace("+", "*");
                        }
                        else if (this.memoryLabel.Text.Contains('-'))
                        {
                            this.memoryLabel.Text.Replace("-", "*");
                        }
                        else if (this.memoryLabel.Text.Contains('/'))
                        {
                            this.memoryLabel.Text.Replace("/", "*");
                        }
                    }
                    else
                    {

                    }
                }
                WasAnyOperationBefore = true;
            }
            else if (buttonText == "-")
            {
                if (this.memoryLabel.Text == "" || WasEqualsOperationBefore)
                {
                    this.memoryLabel.Text = "";
                    this.memoryLabel.Text += this.currentLabel.Text + " - ";
                    WasEqualsOperationBefore = false;
                }
                else if (this.memoryLabel.Text.Contains('-'))
                {

                }
                else if (this.memoryLabel.Text == GetNumberMemory())
                {
                    this.memoryLabel.Text += " - ";
                }
                else
                {
                    if (this.currentLabel.Text == GetNumberMemory())
                    {
                        if (this.memoryLabel.Text.Contains('+'))
                        {
                            this.memoryLabel.Text.Replace("+", "-");
                        }
                        else if (this.memoryLabel.Text.Contains('*'))
                        {
                            this.memoryLabel.Text.Replace("*", "-");
                        }
                        else if (this.memoryLabel.Text.Contains('/'))
                        {
                            this.memoryLabel.Text.Replace("/", "-");
                        }
                    }
                    else
                    {

                    }
                }
                WasAnyOperationBefore = true;
            }
            else if (buttonText == "+")
            {
                if (this.memoryLabel.Text == "" || WasEqualsOperationBefore)
                {
                    this.memoryLabel.Text = "";
                    this.memoryLabel.Text += this.currentLabel.Text + " + ";
                    WasEqualsOperationBefore = false;
                }
                else if (this.memoryLabel.Text.Contains('+'))
                {
                    
                }
                else if (this.memoryLabel.Text == GetNumberMemory())
                {
                    this.memoryLabel.Text += " + ";
                }
                else
                {
                    if (this.currentLabel.Text == GetNumberMemory())
                    {
                        if (this.memoryLabel.Text.Contains('-'))
                        {
                            this.memoryLabel.Text.Replace("-", "+");
                        }
                        else if (this.memoryLabel.Text.Contains('*'))
                        {
                            this.memoryLabel.Text.Replace("*", "+");
                        }
                        else if (this.memoryLabel.Text.Contains('/'))
                        {
                            this.memoryLabel.Text.Replace("/", "+");
                        }
                    }
                    else
                    {

                    }
                }
                WasAnyOperationBefore = true;
            }
            else if(buttonText == "=")
            {
                if(WasEqualsOperationBefore)
                {

                }
                else
                {
                    Calculate();
                    WasEqualsOperationBefore = true;
                }
            }
            else if(buttonText == ",")
            {
                this.currentLabel.Text += ",";
            }
            else if(buttonText == "+/-")
            {
                if(this.currentLabel.Text.Contains('-'))
                {
                    this.currentLabel.Text.Remove(0);
                }
                else
                {
                    this.currentLabel.Text.Insert(0, "-");
                }
            }
            else if (buttonText == "10^x")
            {
                if (WasEqualsOperationBefore)
                {
                    this.memoryLabel.Text = "";
                    WasEqualsOperationBefore = false;
                }
                string numStr = this.currentLabel.Text;
                if (numStr.Contains(','))
                {
                    this.currentLabel.Text = "В данной функции нельзя использовать числа с плавающей точкой";
                    this.memoryLabel.Text = "";
                    WasSpecialOperationBefore = false;
                    WasAnyOperationBefore = false;
                    WasEqualsOperationBefore = false;
                }
                else
                {
                    int num = Int32.Parse(numStr);

                    this.currentLabel.Text = (Math.Pow(10,num)).ToString();
                    this.memoryLabel.Text += "(10)^" + num.ToString();

                    WasSpecialOperationBefore = true;
                    WasAnyOperationBefore = true;
                }
            }
        }
        private void Calculate()
        {
            double numMem;
            int buffStr = 0;
            int anotherbuffStr = 0;
            if (WasSpecialOperationBefore)
            {
                if (WasSpecialOperationBefore)
                {
                    buffStr = 2;
                }
                WasSpecialOperationBefore = false;
                buffStr += GetNumberMemory().Length;
                anotherbuffStr = this.memoryLabel.Text.Length;
                int findIndex = 0;
                if (buffStr != anotherbuffStr)
                {
                    findIndex = buffStr + 2;
                }
                string operation = this.memoryLabel.Text;
                string num = "";
                if (operation.Contains(")^2"))
                {
                    if (buffStr == anotherbuffStr)
                    {
                        findIndex += 1;
                    }
                    else
                    {
                        findIndex -= 1;
                    }
                    while (operation[findIndex] != ')')
                    {
                        num += operation[findIndex];
                        findIndex++;
                    }
                    if(num.Contains(','))
                    {
                        num = num.Replace(",", ".");
                    }
                    numMem = (Double.Parse(num)) * (Double.Parse(num));
                }
                else if (operation.Contains("1/("))
                {
                    if (buffStr == anotherbuffStr)
                    {
                        findIndex += 3;
                    }
                    else
                    {
                        findIndex += 1;
                    }
                    while (operation[findIndex] != ')')
                    {
                        num += operation[findIndex];
                        findIndex++;
                    }
                    if (num.Contains(','))
                    {
                        num = num.Replace(",", ".");
                    }
                    numMem = 1/(Double.Parse(num));
                }
                else if (operation.Contains("sqrt("))
                {
                    if (buffStr == anotherbuffStr)
                    {
                        findIndex += 5;
                    }
                    else
                    {
                        findIndex += 3;
                    }
                    while (operation[findIndex] != ')')
                    {
                        num += operation[findIndex];
                        findIndex++;
                    }
                    if (num.Contains(','))
                    {
                        num = num.Replace(",", ".");
                    }
                    numMem = Math.Sqrt(Double.Parse(num));
                }
                else if (operation.Contains("(10)^"))
                {
                    if (buffStr == anotherbuffStr)
                    {
                        findIndex += 5;
                    }
                    else
                    {
                        findIndex += 3;
                    }
                    while (operation[findIndex] != ')')
                    {
                        num += operation[findIndex];
                        findIndex++;
                    }
                    numMem = Math.Pow(10, Int32.Parse(num));
                }
                else
                {
                    findIndex = 0;
                    numMem = 0;
                }
            }
            else
            {
                string numMemStr = GetNumberMemory();
                numMem = Double.Parse(numMemStr.Contains(',') ? numMemStr.Replace(",",".") : numMemStr);
            }
            double res = 0;
            double numCur = Double.Parse(this.currentLabel.Text.Contains(',') ? this.currentLabel.Text.Replace(",", ".") : this.currentLabel.Text);
            if(buffStr != anotherbuffStr)
            {
                numCur = Double.Parse(this.memoryLabel.Text.Substring(0, buffStr - 3));
            }
            double numbuff;
            if(buffStr != anotherbuffStr)
            {
                numbuff = numCur;
                numCur = numMem;
                numMem = numbuff;

            }
            if (this.memoryLabel.Text.Contains('*'))
            {
                res = numMem * numCur;
            }
            else if (this.memoryLabel.Text.Contains('-'))
            {
                res = numMem - numCur;
            }
            else if (this.memoryLabel.Text.Contains('+'))
            {
                res = numMem + numCur;
            }
            else if (this.memoryLabel.Text.Contains('/'))
            {
                if (numCur == 0)
                {
                    DivideZero();
                }
                else
                {
                    res = numMem / numCur;
                }
            }
            res = Math.Round(res,7);
            if (buffStr != anotherbuffStr)
            {
                this.memoryLabel.Text += " =";
            }
            else
            {
                this.memoryLabel.Text += this.currentLabel.Text + " =";
            }
            string resStr = res.ToString();
            this.currentLabel.Text = resStr.Contains('.') ? resStr.Replace(".",",") : resStr;
        }
        private void DivideZero()
        {

            this.currentLabel.Text = "Деление на ноль невозможно";
            this.Btn1DivideX.IsEnabled = false;
            this.BtnChangeSign.IsEnabled = false;
            this.BtnCreateDouble.IsEnabled = false;
            this.BtnDivide.IsEnabled = false;
            this.BtnMinus.IsEnabled = false;
            this.BtnPlus.IsEnabled = false;
            this.BtnMulti.IsEnabled = false;
            this.BtnPersent.IsEnabled = false;
            this.BtnPow2.IsEnabled = false;
            this.BtnSqrt.IsEnabled = false;
            divideZero = true;
        }
        private void SetActive()
        {
            this.Btn1DivideX.IsEnabled = true;
            this.BtnChangeSign.IsEnabled = true;
            this.BtnCreateDouble.IsEnabled = true;
            this.BtnDivide.IsEnabled = true;
            this.BtnMinus.IsEnabled = true;
            this.BtnPlus.IsEnabled = true;
            this.BtnMulti.IsEnabled = true;
            this.BtnPersent.IsEnabled = true;
            this.BtnPow2.IsEnabled = true;
            this.BtnSqrt.IsEnabled = true;
        }
        private string GetNumberMemory()
        {
            string buffStr = this.memoryLabel.Text;
            int index = 0;
            while (buffStr[index] != ' ' && (index + 1) != buffStr.Length)
            {
                index++;
            }
            return index + 1 == buffStr.Length ? buffStr : buffStr.Substring(0,index+1);
        }
    }

}
