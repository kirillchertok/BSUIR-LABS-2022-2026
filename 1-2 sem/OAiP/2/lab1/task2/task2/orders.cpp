#include "orders.h"
#include <string>
Orders::Orders()
{
    ordernum = 0;
    tablenum = 0;
    amount = 0;
}

int Orders::getordernum()
{
    return ordernum;
}

int Orders::gettablenum()
{
    return tablenum;
}

int Orders::getamount()
{
    return amount;
}

std::string Orders::getdishname()
{
    return dishname;
}

void Orders::settablenum(int num)
{
    tablenum = num;
}

void Orders::setordernum(int num)
{
    ordernum = num;
}

void Orders::setamount(int n)
{
    amount = n;
}

void Orders::setdishname(std::string s)
{
    this->dishname = s;
}
