#ifndef ORDERS_H
#define ORDERS_H
#include <string>

class Orders
{
private:
    int ordernum;
    int tablenum;
    std::string dishname;
    int amount;
public:
    Orders();
    int getordernum();
    int gettablenum();
    int getamount();
    std::string getdishname();
    void setordernum(int num);
    void settablenum(int num);
    void setdishname(std::string name);
    void setamount(int n);
};

#endif // ORDERS_H
