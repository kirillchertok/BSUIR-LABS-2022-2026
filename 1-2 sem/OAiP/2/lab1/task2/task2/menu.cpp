#include "menu.h"

Menu::Menu()
{
    cost = 0;
}

std::string Menu::getname()
{
    return name;
}

std::string Menu::getdescription()
{
    return description;
}

int Menu::getcost()
{
    return cost;
}

void Menu::setname(const std::string &name)
{
    this->name = name;
}

void Menu::setdescription(const std::string &description)
{
    this->description = description;
}

void Menu::setcost(int n)
{
    cost = n;
}
