#ifndef PRODUCT_H
#define PRODUCT_H
#include <string>

class product
{
private:
    std::string name;
    int amount;
    int cost;
    std::string date;
public:
    product();
    std::string getname();
    int getamount();
    int getcost();
    std::string getdate();
    void setname(std::string s);
    void setamount(int a);
    void setcost(int s);
    void setdate(std::string s);
};

#endif // PRODUCT_H
