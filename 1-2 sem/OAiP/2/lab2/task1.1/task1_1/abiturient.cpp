#include "abiturient.h"

abiturient::abiturient()
{
    russian = 0;
    math = 0;
    physics = 0;
}

std::string abiturient::getname()
{
    return name;
}

std::string abiturient::getadress()
{
    return adress;
}

int abiturient::getmath()
{
    return math;
}

int abiturient::getphyisics()
{
    return physics;
}

int abiturient::getrussian()
{
    return russian;
}

double abiturient::getaverage()
{
    return average;
}

void abiturient::setname(std::string s)
{
    name = s;
}

void abiturient::setadress(std::string s)
{
    adress = s;
}

void abiturient::setmath(int n)
{
    math = n;
}

void abiturient::setphysics(int n)
{
    physics = n;
}

void abiturient::setrussian(int n)
{
    russian = n;
}

void abiturient::setaverage(double n)
{
    average = n;
}














