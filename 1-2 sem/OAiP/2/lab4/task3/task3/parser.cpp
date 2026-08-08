#include <set>
#include <regex>
#include <iostream>
#include <cmath>
class parser{
private:
    std::vector<std::string> input;
    std::vector<std::string> arrays;
    std::vector<std::string> classes;
    std::vector<std::string> structs;
    std::vector<std::pair<std::string , std::pair<size_t,size_t>>> types;
    std::vector<std::pair<std::pair<std::string,std::string>,std::pair<size_t,size_t>>> portotypes;
    std::vector<std::pair<std::string,std::pair<size_t,size_t>>> changes;
    std::pair<std::vector<std::pair<std::string,std::pair<size_t,size_t>>>,size_t> overloaded;
    std::vector<std::string> errors;
    std::vector<int> Depthofbranching;
    std::vector<std::string> deftypes{"int","double","long long","float","char","auto","void","bool","unsigned char","short","size_t","long double","unsigned long long","undigned int","unsigned long"};
public:
    template<typename T>
    void _deleteall()
    {
        input.clear();
        arrays.clear();
        classes.clear();
        structs.clear();
        types.clear();
        portotypes.clear();
        changes.clear();
        overloaded.first.clear();
    }
    void setinput(std::vector<std::string> line)
    {
        input = line;
        Depthofbranching.resize(input.size() + 1);
    }
    std::string deftypestoline()
    {
        std::string res;
        for(size_t i = 0 ; i < deftypes.size(); i++)
        {
            res += deftypes[i];
            if(i != deftypes.size() - 1)
            {
                res.push_back('|');
            }
        }
        return res;
    }
    std::vector<std::pair<std::string , std::pair<size_t,size_t>>> get_types()
    {
        for(size_t i = 0 ; i < input.size() ; i++)
        {
            std::string strtoreg = (R"(((const\s+)?()" + deftypestoline() + R"()(\*\s\w.*|\s\*\w.*)?((\s+)[a-zA-Z](\s+)?((\s+)?=(\s+)?(((')?[a-zA-Z]{1}('))|\d)(\s+)?)?)(;)))");
            std::regex reg (strtoreg);
            std::smatch matches;
            if(std::regex_search(input[i],matches,reg))
            {
                size_t row = i + 1;
                size_t col = input[i].find(matches[0]) + 1;
                std::pair<size_t,size_t> place = std::make_pair(row,col);
                types.emplace_back(matches[0],place);
            }
        }
        return types;
    }
    void get_classorstruct()
    {
        for(size_t i = 0 ; i < input.size();  i++)
        {
            std::string strtoreg = (R"((class|struct)\s+(\w.*)(\s*)?(\{)?)");
            std::regex reg (strtoreg);
            std::smatch matches;
            if(std::regex_search(input[i],matches,reg))
            {
                if(matches[1] == "class")
                {
                    classes.emplace_back(matches[2]);
                }
                else if(matches[1] == "struct")
                {
                    structs.emplace_back(matches[2]);
                }
            }
        }
    }
    std::vector<std::string> get_classes()
    {
        return classes;
    }
    std::vector<std::string> get_struct()
    {
        return structs;
    }
    std::vector<std::string> get_arrays()
    {
        for(size_t i = 0 ; i < input.size();  i++)
        {
            std::string strtoreg = ("((" + deftypestoline() + R"()\s+(\w+(\s+)?\[([\d])?\](\s+)?(\=|\;)(\s+)?(\{(.(\,|\}))*\;)?)))");
            std::regex reg (strtoreg);
            std::smatch matches;
            if(std::regex_search(input[i],matches,reg))
            {
                arrays.emplace_back(matches[1]);
            }
        }
        return arrays;
    }
    std::vector<std::pair<std::pair<std::string,std::string>,std::pair<size_t,size_t>>> get_prototypes()
    {
        for(size_t i = 0 ; i < input.size() ; i++)
        {
            std::string strtoreg = (R"(((const\s+)?()" + deftypestoline() + R"()(\s+)(\w+)(\s+)?(\(((\s+)?(()" + deftypestoline() + R"()(\s+)?(.(\s+)?(\,)?(\s+)?))*?\)))))");
            std::regex reg (strtoreg);
            std::smatch matches;
            if(std::regex_search(input[i],matches,reg))
            {
                size_t row = i + 1;
                size_t col = input[i].find(matches[0]) + 1;
                std::pair<size_t,size_t> place = std::make_pair(row,col);
                portotypes.emplace_back(std::make_pair(matches[0],matches[4]),place);
            }
        }
        return portotypes;
    }
    std::vector<std::pair<std::string,std::pair<size_t,size_t>>> get_changes()
    {
        for(size_t i = 0 ; i < input.size() ; i++)
        {
            std::string strtoreg = (R"(((([a-zA-Z]+(\+\+|\-\-))|([a-zA-Z]+(\s+)?(\+\=|\-\=|\=)(\s+)?\w+))(\;)?))");
            std::regex reg(strtoreg);
            std::smatch matches;
            if(std::regex_search(input[i],matches,reg))
            {
                size_t row = i + 1;
                size_t col = input[i].find(matches[0]) + 1;
                std::pair<size_t,size_t> place = std::make_pair(row,col);
                changes.emplace_back(matches[0],place);
            }
        }
        return changes;
    }
    bool unique(size_t ind)
    {
        for(size_t i = 0 ; i < portotypes.size() ; i++)
        {
            if(i != ind)
            {
                if(portotypes[i].first.second == portotypes[ind].first.second)
                {
                    return false;
                }
            }
        }
        return true;
    }
    bool check(size_t ind)
    {
        for(size_t i = 0 ; i < ind; i++)
        {
            if(portotypes[i].first.second == portotypes[ind].first.second)
            {
                return true;
            }
        }
        return false;
    }
    std::pair<std::vector<std::pair<std::string,std::pair<size_t,size_t>>>,size_t> get_overload()
    {
        size_t protamount = 0;
        for(size_t i = 0 ; i < portotypes.size() ; i++)
        {
            if(!unique(i) && !check(i))
            {
                protamount++;
            }
        }
        for(size_t i = 0 ; i < portotypes.size() ; i++)
        {
            if(!unique(i))
            {
                size_t row = portotypes[i].second.first;
                size_t col = portotypes[i].second.second;
                std::pair<size_t,size_t> place = std::make_pair(row,col);
                overloaded.first.emplace_back(portotypes[i].first.first,place);
            }
        }
        overloaded.second = protamount;
        return overloaded;
    }
    void _get_Depthofbranching(size_t ind)
    {
        std::string toreg = (R"(((while|if|else if|else)(\s+)?\(.+\)\s*\{)|(for\s?\(.+\)\s*\{))");
        std::regex reg(toreg);
        std::smatch matches;
        if(std::regex_search(input[ind],matches,reg))
        {
            Depthofbranching[ind]++;
            size_t j = ind + 1;
            auto matches_zero_storage = matches[0];
            auto input_storage = input[ind].find(matches[0]);
            auto zxc = input[j].find("{") + 1;
            int i =0;
            int qwe =0;
            int z =0;
            int y =0;
            while(j < input.size() - 1 && input[j].find("{") + 1 != input[ind].find(matches[0]) + 1)
            {
                _get_Depthofbranching(j);
                j++;
            }
        }
    }
    std::vector<int> get_Branching()
    {
        for(size_t i = 0; i < input.size() ; i++)
        {
            _get_Depthofbranching(i);
        }
        return Depthofbranching;
    }
    std::vector<std::string> get_errors()
    {
        for(size_t i = 0 ; i < input.size() ; i++)
        {
            std::string strtoreg = (R"((((else|if|while|esle if)(\s+)?\((true|false)\))|(for\s+?\;\s+\;)))");
            std::regex reg(strtoreg);
            std::smatch matches;
            if(std::regex_search(input[i],matches,reg))
            {
                errors.emplace_back(matches[0]);
            }
        }
        return errors;
    }
};
