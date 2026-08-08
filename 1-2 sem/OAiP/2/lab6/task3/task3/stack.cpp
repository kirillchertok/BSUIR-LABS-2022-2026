template <class T>
class Stack{
private:
    struct element
    {
        element * next;
        T inf;
        element()
        {
            next = nullptr;
            inf = T();
        }
        explicit element(const T& data)
        {
            inf = data;
            next = nullptr;
        }
    };
    element * top;
    int size;
public:
    Stack()
    {
        size = 0;
        top = new element();
    }
    ~Stack()
    {
        size = 0;
        element * help = top;
        for(int i = 0 ; i < size ; i++)
        {
            element* zxc = help->next;
            delete help;
            help = zxc;
        }
    }
    Stack(const Stack &other) {
            if (!other.top) {
                top = nullptr;
                size = 0;
            } else {
                auto tmp = other.top;
                auto tmp2 = new element(tmp->inf);
                tmp = tmp->next;
                top = tmp2;
                size = other.size;
                while (tmp) {
                    tmp2->next = new element();
                    tmp2 = tmp2->next;
                    tmp2->inf = tmp->inf;
                    tmp = tmp->next;
                }
                tmp2->next = nullptr;
            }
        }
    Stack &operator=(const Stack &other) {
            if (this != &other) {
                clear();
                delete top;
                if (!other._top) {
                    top = nullptr;
                    size = 0;
                } else {
                    auto tmp = other._top;
                    auto tmp2 = new element(tmp->_data);
                    tmp = tmp->_next;
                    top = tmp2;
                    size = other._size;
                    while (tmp) {
                        tmp2->_next = new element();
                        tmp2 = tmp2->_next;
                        tmp2->_data = tmp->_data;
                        tmp = tmp->_next;
                    }
                    tmp2->_next = nullptr;
                }
            }
            return *this;
        }
    void push_back(T newinf)
    {
        auto newelement = new element(newinf);
        if(size > 0)
        {
            newelement->next = top;
            top = newelement;
        }
        else
        {
            newelement->next = nullptr;
            top = newelement;
        }
        size++;
    }
    void pop()
    {
        if(size > 0)
        {
            element *tmp = top->next;
            delete top;
            top = tmp;
            size--;
        }
    }
    void clear()
    {
        while(size != 0)
        {
            pop();
        }
        top = new element();
    }
    int getsize()
    {
        return size;
    }
    T gettop()
    {
        if(top)
        {
            return top->inf;
        }
        else
        {
            top = new element();
            return top->inf;
        }
    }
};
