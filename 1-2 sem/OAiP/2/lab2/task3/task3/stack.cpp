template <class T>
class Stack{
private:
    struct element
    {
        element * next;
        T inf;
    };
    element * top;
    int size;
public:
    Stack()
    {
        size = 0;
        element* top = new element();
        top->next = nullptr;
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
    void add(T newinf)
    {
        element* newelement = new element();
        newelement->inf = newinf;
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
            element* help = top->next;
            if(top)
            {
                delete top;
                top = help;
                size--;
            }
        }
    }
    int getsize()
    {
        return size;
    }
    T gettop()
    {
        return top->inf;
    }
};
