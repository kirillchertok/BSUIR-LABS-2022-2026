#include "expression.h"
#include "stack.cpp"
int expression::checkprior(QChar a)
{
    if(a == '*' || a == '/')
    {
        return 3;
    }
    else if(a == '+' || a == '-')
    {
        return 2;
    }
    else if(a == '(' )
    {
        return 1;
    }
}
expression::expression()
{
    a = b = c = e = d = 0;
}

void expression::setnormal(QString str)
{
    normal = str;
    postfix = setpostfix();
}

QString expression::getnormal()
{
    return normal;
}

QString expression::getpostfix()
{
    return postfix;
}

QString expression::setpostfix()
{
    QString post;
    Stack<QChar> operators;
    //bool circle = false;
    for(int i = 0 ; i < normal.length(); i++)
    {
        if(normal[i] == 'a' || normal[i] == 'b' || normal[i] == 'c' || normal[i] == 'd' || normal[i] == 'e')
        {
            post.push_back(normal[i]);
        }
        else if(normal[i] == '+' || normal[i] == '-' || normal[i] == '*' || normal[i] == '/')
        {
            if(operators.getsize() == 0)
            {
                operators.add(normal[i]);
            }
            else if(checkprior(normal[i]) > checkprior(operators.gettop()))
            {
                operators.add(normal[i]);
            }
            else if(checkprior(normal[i]) <= checkprior(operators.gettop()))
            {
                while(checkprior(normal[i]) <= checkprior(operators.gettop()))
                {
                    post.push_back(operators.gettop());
                    operators.pop();
                    if(operators.getsize() == 0)
                    {
                        break;
                    }
                }
                operators.add(normal[i]);
            }
        }
        else if(normal[i] == '(')
        {
            operators.add(normal[i]);
        }
        else if(normal[i] == ')')
        {
            while(operators.gettop() != '(')
            {
                post.push_back(operators.gettop());
                operators.pop();
            }
            operators.pop();
        }
    }
    while (operators.getsize()) {
            post.push_back(operators.gettop());
            operators.pop();
        }
    return post;
}

void expression::seta(double asd)
{
    a = asd;
}

void expression::setb(double asd)
{
    b = asd;
}

void expression::setc(double asd)
{
    c = asd;
}

void expression::setd(double asd)
{
    d = asd;
}

void expression::sete(double asd)
{
    e = asd;
}

double expression::geta()
{
    return a;
}

double expression::getb()
{
    return b;
}

double expression::getc()
{
    return c;
}

double expression::getd()
{
    return d;
}

double expression::gete()
{
    return e;
}

/*bool expression::isletter(QChar a , Stack<double> res)
{
    if(a == 'a' || a == 'b' || a == 'c' || a == 'd' || a == 'e')
    {
        return true;
    }
    else
    {
        return false;
    }
}*/
double expression::calculate()
{
    Stack<double> resault;
    double num1;
    double num2;
    double res;
    for(int i = 0 ; i < postfix.length(); i++)
    {
        if(postfix[i] == 'a')
        {
            resault.add(a);
        }
        else if(postfix[i] == 'b')
        {
            resault.add(b);
        }
        else if(postfix[i] == 'c')
        {
            resault.add(c);
        }
        else if(postfix[i] == 'd')
        {
            resault.add(d);
        }
        else if(postfix[i] == 'e')
        {
            resault.add(e);
        }
        else if(postfix[i] == '+')
        {
            num1 = resault.gettop();
            resault.pop();
            num2 = resault.gettop();
            resault.pop();
            res = num1 + num2;
            resault.add(res);
        }
        else if(postfix[i] == '-')
        {
            num1 = resault.gettop();
            resault.pop();
            num2 = resault.gettop();
            resault.pop();
            res = num2 - num1;
            resault.add(res);
        }
        else if(postfix[i] == '*')
        {
            num1 = resault.gettop();
            resault.pop();
            num2 = resault.gettop();
            resault.pop();
            res = num1 * num2;
            resault.add(res);
        }
        else if(postfix[i] == '/')
        {
            num1 = resault.gettop();
            resault.pop();
            num2 = resault.gettop();
            resault.pop();
            res = num2 / num1;
            resault.add(res);
        }
    }
    return resault.gettop();
}
























