#ifndef MENU_H
#define MENU_H

#include <QString>

class Menu
{
private:
    std::string name;
    std::string description;
    int cost;
public:
    Menu();
    std::string getname();
    std::string getdescription();
    int getcost();
    void setname(const std::string &s);
    void setdescription(const std::string &s);
    void setcost(int n);
};

#endif // MENU_H
