template <typename T>
class const_iterator
{
private:
    const T* it;
public:
    const_iterator()
    {
        it = nullptr;
    }
    const T operator*()
    {
        return *it;
    }
    const T *operator->()
    {
        return it;
    }
    bool operator!=(const_iterator other)
    {
        return it != other.it;
    }
    bool operator==(const_iterator other)
    {
        return it == other.it;
    }
    const_iterator<T> operator=(const_iterator<T> &other)
    {
        it = other.it;
        return *this;
    }
    const_iterator<T> operator=(const_iterator<T> *other)
    {
        it = other->it;
        return *this;
    }
    const T* get_pointer()
    {
        return it;
    }
};

template <typename T>
class iterator :
{
private:
    T* it;
public:
    iterator()
    {
        it = nullptr;
    }
    T operator*()
    {
        return *it;
    }
    iterator<T> (T* iter){
        it = iter;
    }
    iterator<T> operator++()
    {
        it++;
        return *this;
    }
    iterator<T> operator++(int){
        it++;
        return *this;
    }
    iterator<T> operator--()
    {
        it--;
        return *this;
    }
    bool operator!=(iterator other)
    {
        return it != other.it;
    }
    bool operator==(iterator other)
    {
        return it == other.it;
    }
    iterator<T> operator+(int n)
    {
        it = it + n;
        return *this;
    }
    iterator<T> operator-(int n)
    {
        it = it - n;
        return *this;
    }
    iterator<T> operator=(iterator<T> &other)
    {
        it = other.it;
        return *this;
    }
    iterator<T> operator=(iterator<T> *other)
    {
        it = other->it;
        return *this;
    }
    T* get_pointer() const
    {
        return it;
    }
};

template <typename T>
class reverse_iterator
{
private:
    T* it;
public:
    reverse_iterator()
    {
        it = nullptr;
    }
    T operator*()
    {
        return *it;
    }
    reverse_iterator<T> operator++()
    {
        it--;
        return *this;
    }
    reverse_iterator<T> operator--()
    {
        it++;
        return *this;
    }
    bool operator!=(reverse_iterator other)
    {
        return it != other.it;
    }
    bool operator==(reverse_iterator other)
    {
        return it == other.it;
    }
    iterator<T> operator+(int n)
    {
        it = it + n;
        return *this;
    }
    iterator<T> operator-(int n)
    {
        it = it - n;
        return *this;
    }
    iterator<T> operator=(iterator<T> &other)
    {
        it = other.it;
        return *this;
    }
    iterator<T> operator=(iterator<T> *other)
    {
        it = other->it;
        return *this;
    }
    T* get_pointer() const
    {
        return it;
    }
};

