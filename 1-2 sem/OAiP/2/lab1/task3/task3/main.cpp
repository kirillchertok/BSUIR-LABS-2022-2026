#include <iostream>

using namespace std;

class Expression
{
public :
    virtual double evaluate() = 0;
    virtual ~Expression() = default;
};

class Number : public Expression
{
private:
    double num;
public:
    double evaluate() override
    {
        return num;
    }
    Number(double number) : Expression()
    {
        num = number;
    }
};
class BinaryOperation : public Expression
{
private:
    Expression* left;
    Expression* right;
    char operation;
public:
    ~BinaryOperation () override
    {
        delete left;
        delete right;
    }
    BinaryOperation(Expression* numleft , Expression* numright , char oper) : Expression()
    {
        left = numleft;
        right = numright;
        operation = oper;
    }
    double evaluate() override
    {
        if(operation == '*')
        {
            double leftnum = left->evaluate();
            double rightnum = right->evaluate();
            return leftnum * rightnum;
        }
        else if(operation == '/')
        {
            double leftnum = left->evaluate();
            double rightnum = right->evaluate();
            return leftnum / rightnum;
        }
        else if(operation == '+')
        {
            double leftnum = left->evaluate();
            double rightnum = right->evaluate();
            return leftnum + rightnum;
        }
        else if(operation == '-')
        {
            double leftnum = left->evaluate();
            double rightnum = right->evaluate();
            return leftnum - rightnum;
        }
    }
};
bool check_equals(Expression const *left, Expression const *right)
{
    return (*((size_t*)left) == *((size_t*)right));
}
int main()
{
    Expression* sube = new BinaryOperation(new Number(4.5), new Number(5), '*');
    // потом используем его в выражении для +
    Expression* expr = new BinaryOperation(new Number(3), sube, '+');
    // вычисляем и выводим результат: 25.5
    std::cout << expr->evaluate() << std::endl;
    // тут освобождаются *все* выделенные объекты
    // (например, sube будет правым операндом expr, поэтому его удалять не нужно)
    delete expr;
}
