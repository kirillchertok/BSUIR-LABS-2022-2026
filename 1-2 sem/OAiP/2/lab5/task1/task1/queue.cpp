#include <iostream>
#include <memory>
template <typename T>
struct element
{
   T* inf;
   std::shared_ptr<element<T>> next;
};
template <typename T>
class Queue{
private:
    std::shared_ptr<element<T>> begin;
    std::shared_ptr<element<T>> end;
    size_t size;
public:
    Queue()
    {
        begin = new (std::shared_ptr<element<T>>);
        end = new (std::shared_ptr<element<T>>);
        begin->next = nullptr;
        size = 0;
    }
    ~Queue()
    {
        std::shared_ptr<element<T>> help = begin;
        for(size_t i = 0 ; i < size; i++)
        {
            std::shared_ptr<element<T>> tmp = help->next;
            delete help;
            help = tmp;
        }
        size = 0;
    }
    void push_back(T newinf)
    {
        if(size == 0)
        {
            element<T>* newelem;
            newelem->inf = newinf;
            newelem->next = nullptr;
            begin = std::make_shared(newelem);
            end = std::make_shared(newelem);
        }
        else
        {
            element<T> newelem;
            newelem->inf = newinf;
            newelem->next = end;
            end = std::make_shared(newelem);
        }
        size++;
    }
    int getsize()
    {
        return size;
    }
    element<T> getfront()
    {
        return end->inf;
    }
    element<T> getback()
    {
        return begin->inf;
    }
    void pop()
    {
        if(size > 0)
        {
            std::shared_ptr<element<T>> help = std::make_shared(*(end->next));
            end = help;
            size--;
        }
    }
};
