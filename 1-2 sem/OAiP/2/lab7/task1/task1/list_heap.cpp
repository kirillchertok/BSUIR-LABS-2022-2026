#include "iostream"
#include "weak_ptr+shared_ptr.cpp"
template <typename T>
class list_heap
{
private:
    struct element
    {
        shared_ptr<element> next;
        weak_ptr<element> prev;
        T inf;
        element()
        {
            next = nullptr;
            prev = next;
            inf = T();
        }
        element(const T& other)
        {
            inf = other.inf;
            next = nullptr;
            prev = next;
        }
    };
    shared_ptr<element> begin;
    shared_ptr<element> end;
    size_t count;
public:
    list_heap()
    {
        begin = nullptr;
        end = nullptr;
        count = 0;
    }
    size_t size()
    {
        return count;
    }
    void Up(const shared_ptr<T>& elem)
    {
        if(!(elem->prev.lock()))
        {
            return;
        }
        else if(elem->inf < elem->prev.lock()->inf)
        {
            auto prev = elem->prev.lock();
            auto tmp = elem->inf;
            elem->data = prev->inf;
            prev->inf = tmp;
            Up(elem->prev.lock());
        }
    }
    void Down(const shared_ptr<T>& elem)
    {
        if(!elem->next)
        {
            return;
        }
        auto next = elem->next;
        if(next->next.get() && next->next->inf < next->inf)
        {
            next = next->next;
        }
        if(next->inf < elem->inf)
        {
            auto tmp = elem->inf;
            elem->data = next->data;
            next->data = tmp;
            Down(next);
        }
    }
    void insert(const T& value)
    {
        auto newelem = make_shared<T>(value);
        if(count == 0)
        {
            begin = end = newelem;
        }
        else
        {
            end->next = newelem;
            newelem->prev = end;
            end = newelem;
            Up(newelem);
        }
        count++;
    }
    T min()
    {
        if(count == 0)
        {
            return;
        }
        auto res = begin->inf;
        if(begin == end)
        {
            begin.clean();
            end = nullptr;
            begin = nullptr;
        }
        else
        {
            begin->inf = end->inf;
            end = end->prev.lock();
            end->next = nullptr;
            Down(begin);
        }
        count--;
        return res;
    }
};






















