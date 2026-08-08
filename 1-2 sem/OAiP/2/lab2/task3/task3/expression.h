#ifndef EXPRESSION_H
#define EXPRESSION_H
#include <QString>
class expression
{
private:
    QString normal;
    QString postfix;
    double a;
    double b;
    double c;
    double d;
    double e;
public:
    expression();
    void setnormal(QString str);
    QString setpostfix();
    QString getnormal();
    QString getpostfix();
    void seta(double a);
    void setb(double b);
    void setc(double c);
    void setd(double d);
    void sete(double e);
    double geta();
    double getb();
    double getc();
    double getd();
    double gete();
    double calculate();
    int checkprior(QChar a);
    //bool isletter(QChar a , Stack<double> res);
};

#endif // EXPRESSION_H
