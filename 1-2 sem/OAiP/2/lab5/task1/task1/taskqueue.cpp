    //#include "iostream"
#include <memory>
#include "shared_ptr.cpp"
template <typename T>
struct element
{
    std::shared_ptr<element<T>> next;
    std::shared_ptr<element<T>> prev;
    T inf;
    element(const T& d) : inf(d), next(nullptr), prev(nullptr) {}
};
template <typename T>
class taskqueue
{
private:
    std::shared_ptr<element<T>> end;
    std::shared_ptr<element<T>> begin;
    size_t size;
public:
    taskqueue()
    {
        //begin = std::make_shared<element<T>>();
        //end = std::make_shared<element<T>>();
        //begin->next = nullptr;
        //begin->prev = nullptr;
        end = nullptr;
        begin = nullptr;
        size = 0;
    }
    /*~taskqueue()
    {
        std::shared_ptr<element<T>> help = begin;
        for(size_t i = 0 ; i < size; i++)
        {
            std::shared_ptr<element<T>> tmp = help->next;
            //delete help;
            help = tmp;
        }
        size = 0;
    }*/
    size_t getsize()
    {
        return size;
    }
    T getstart()
    {
        return begin->inf;
    }
    T getend()
    {
        return end->inf;
    }
    void push_back(T newinf)
    {
        /*shared_ptr<element<T>> newelem;
        newelem.make_shared(newinf);*/
        auto newelem = std::make_shared<element<T>>(newinf);
        if(size == 0)
        {
            begin = newelem;
            end = newelem;
            //newelem->next = begin;
            //newelem->prev = end;
        }
        else
        {
            newelem->prev = end;
            end->next = newelem;
            newelem->next = begin;
            end = newelem;
        }
        size++;
    }
    void pop()
    {
        if(size > 0)
        {
            if(size != 1)
            {
                auto tmp = std::make_shared<element<T>>(*(end->prev));
                /*shared_ptr<element<T>> tmp;
                tmp.make_shared(*(end->prev));
                shared_ptr<element<T>> tmp2;
                tmp.make_shared(*(end->next));*/
                auto tmp2 = std::make_shared<element<T>>(*(end->next));
                end = tmp;
                end->next = tmp2;
                size--;
            }
        }
    }
    std::pair<T,size_t> moveforward(size_t index)
    {
        if(size > 0)
        {
            auto tmp = std::make_shared<element<T>>(*(begin));
            /*shared_ptr<element<T>> tmp;
            tmp.make_shared(*(begin));*/
            size_t i = 0;
            size_t pos = 0;
            while(i != index)
            {
                tmp = tmp->next;
                i++;
                if(tmp == begin)
                {
                    pos = 0;
                }
                else
                {
                    pos++;
                }
            }
            return std::make_pair(tmp->inf,pos);
        }
    }
    std::pair<T,size_t> moveback(size_t index)
    {
        if(size > 0)
        {
            /*shared_ptr<element<T>> tmp;
            tmp.make_shared(*(end));*/
            auto tmp = std::make_shared<element<T>>(*(end));
            size_t i = 0;
            size_t pos = 0;
            while(i != index)
            {
                tmp = tmp->prev;
                i++;
                if(tmp == end)
                {
                    pos = 0;
                }
                else
                {
                    pos++;
                }
            }
            return std::make_pair(tmp->inf,pos);
        }
    }
};























