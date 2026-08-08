#ifndef ABITURIENT_H
#define ABITURIENT_H
#include <string>

class abiturient
{
private:
    std::string name;
    std::string adress;
    int math;
    int physics;
    int russian;
    double average;
public:
    abiturient();
    std::string getname();
    std::string getadress();
    int getmath();
    int getphyisics();
    int getrussian();
    double getaverage();
    void setname(std::string s);
    void setadress(std::string s);
    void setmath(int math);
    void setphysics(int physics);
    void setrussian(int russian);
    void setaverage(double average);
};

#endif // ABITURIENT_H
