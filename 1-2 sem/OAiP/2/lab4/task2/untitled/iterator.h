template <typename T = char>
class const_iterator
{
private:
    const T* it;
public:
    const_iterator()
    {
        it = nullptr;
    }
    const_iterator(T* other)
    {
        it = other;
    }
    const_iterator(const const_iterator& other)
    {
        this->it = other.it;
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

template <typename T = char>
class iterator
{
private:
    T* it;
public:
    iterator()
    {
        it = nullptr;
    }
    iterator(T* other)
    {
        it = other;
    }
    iterator(const iterator& other)
    {
        this->it = other.it;
    }
    T operator*()
    {
        return *it;
    }
    iterator<T>& operator++()
    {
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
    T* get_pointer()
    {
        return it;
    }
};

template <typename T = char>
class reverse_iterator
{
private:
    T* it;
public:
    reverse_iterator()
    {
        it = nullptr;
    }
    reverse_iterator(T* other)
    {
        it = other;
    }
    T operator*()
    {
        return *it;
    }
    reverse_iterator(const reverse_iterator& other)
    {
        this->it = other.it;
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
    T* get_pointer()
    {
        return it;
    }
};

