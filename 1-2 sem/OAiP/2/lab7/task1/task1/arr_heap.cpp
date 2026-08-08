#include <iostream>
#include <vector>
template <typename T>
class arr_heap
{
private:
    std::vector<T> base;
public:
    arr_heap() = default;
    void Up(int num)
    {
        while(num)
        {
            if(num > 0 && base[(num - 1) / 2] < base[num])
            {
                std::swap(base[num - 1] / 2,base[num]);
                num = (num - 1) / 2;
            }
        }
    }
    void Down(int num)
    {
        T leftchild = 2 * num + 1;
        T rightchild = 2 * num + 2;
        T largest = num;
        if(leftchild < base.size() && base[leftchild] > base[largest])
        {
            largest = leftchild;
        }
        if(rightchild < base.size() && base[rightchild] > base[largest])
        {
            largest = rightchild;
        }
        if(largest != num)
        {
            std::swap(base[num],base[largest]);
            Down(largest);
        }
    }
    void insert(const T& inf)
    {
        base.push_back(inf);
        Up(base.size() - 1);
    }
    T max()
    {
        if(base.empty())
        {
            return T();
        }
        T res = base[0];
        base[0] = base[base.size() - 1];
        base.pop_back();
        return res;
    }
    void buildheap(std::vector<T> other)
    {
        base = other;
        for(size_t i = 0 ; i < base.size() / 2; i++)
        {
            Down(i);
        }
    }
};
