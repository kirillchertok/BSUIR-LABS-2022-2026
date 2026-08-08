#include "product.h"

product::product()
{
    cost = 0;
    amount = 0;
}

std::string product::getname()
{
    return name;
}

int product::getamount()
{
    return amount;
}

int product::getcost()
{
    return cost;
}

std::string product::getdate()
{
    return date;
}

void product::setname(std::string s)
{
    name = s;
}

void product::setamount(int a)
{
    amount = a;
}

void product::setcost(int s)
{
    cost = s;
}

void product::setdate(std::string s)
{
    date = s;
}
