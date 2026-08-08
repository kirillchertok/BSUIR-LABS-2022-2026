#ifndef VECTOR_H
#define VECTOR_H
#include "iterator.h"
#include <cstdint>
#include <memory>
#include <stdexcept>
template <typename T>
class vector : public reverse_iterator<T> , public iterator<T> , public const_iterator<T>
{
private:
    T* arr;
    size_t _size;
    size_t _capacity;
public:
    vector()
    {
        arr = reinterpret_cast<T*>(new int8_t[sizeof(T)]);
        _capacity = 1;
        _size = 0;
    }
    ~vector()
    {
        for(size_t i = 0 ; i < _size ; ++i)
        {
            (arr + i)->~T();
        }
        delete[] reinterpret_cast<int8_t*>(arr);
    }
    vector(const vector<T> &other)
    {
        try {
            arr = reinterpret_cast<T*>(new int8_t[other._capacity * sizeof(T)]);
            for(size_t i = 0 ; i < other._size ; i++)
            {
                new(arr + i) T(other.arr[i]);
            }
            _size = other._size;
            _capacity = other._capacity;
;        } catch (...) {
            clear();
            throw;
        }
    }
    vector<T> operator=(vector<T> other)
    {
        try {
            clear();
            arr = reinterpret_cast<T*>(new int8_t[other._capacity * sizeof(T)]);
            for(size_t i = 0 ; i < other._size ; i++)
            {
                new(arr + i) T(other.arr[i]);
            }
            _size = other._size;
            _capacity = other._capacity;
        } catch (...) {
            clear();
            throw;
        }
        return *this;
    }
    bool checkindex(size_t ind)
    {
        return (ind < 0 ) || (ind > _size);
    }
    bool empty()
    {
        if(_size == 0)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    size_t size()
    {
        return _size;
    }
    size_t capacity()
    {
        return _capacity;
    }
    size_t max_size()
    {
        return LLONG_MAX;
    }
    void clear()
    {
        for(size_t i = 0 ; i < _size ; i++)
        {
            (arr + i)->~T();
        }
        _size = 0;
        _capacity = 1;
    }
    void reserve(size_t n)
    {
        if(n <= _capacity)
        {
            return;
        }
        T* newarr = reinterpret_cast<T*>(new int8_t[n*sizeof(T)]);
        size_t i = 0;
        try {
            for(; i < _size ; i++)
            {
                new(newarr + i) T(arr[i]);
            }
        } catch (...) {
            for(size_t j = 0 ; j < i ; j++)
            {
                (newarr + j)->~T();
            }
            delete[] reinterpret_cast<int8_t*>(newarr);
            throw;
        }
        //delete[] reinterpret_cast<int8_t*>(arr);
        arr = newarr;
        _capacity = n;
    }
    void resize(size_t n , const T& value = T())
    {
        reserve(n);
        if(n < _size)
        {
            for(size_t i = n - 1 ; i < _size ; i++)
            {
                (arr+ i)->~T();
            }
        }
        if(n > _capacity)
        {
            for(size_t i = _size; i < n ; i++)
            {
                new(arr+ i) T(value);
            }
        }
        _size = n;
    }
    void push_back(const T& value)
    {
        if(_size >= _capacity)
        {
            reserve(2 * _capacity);
        }
        new(arr + _size) T(value);
        _size++;
    }
    void pop_back()
    {
        _size--;
        (arr+ _size)->~T();
    }
    iterator<T> begin() const
    {
        return iterator(arr);
    }
    iterator<T> end() const
    {
        return iterator(arr + _size);
    }
    void erase(iterator<T> ind)
    {
        T* newarr = reinterpret_cast<T*>(new int8_t[(_size - 1) * sizeof(T)]);
        size_t index = 0;
        iterator<T> i = begin();
        while(i != ind)
        {
            index++;
            i++;
        }
        for(size_t i = 0; i < index - 1; ++i)
        {
            new (newarr + i) T(arr[i]);
        }
        for(size_t i = index; i < _size; ++i)
        {
            new (newarr + i - 1) T(arr[i]);
        }
        for(size_t i = 0; i < _size; ++i)
        {
            (arr + i)->~T();
        }
        for(size_t i = 0; i < _size - 1; ++i)
        {
            new (arr + i) T(newarr[i]);
        }
            _size--;
    }
    void erase(iterator<T> start , iterator<T> end)
    {
        size_t indstart = 0;
        size_t indend = 0;
        for(iterator<T> i = begin() ; i != start && indstart < _size ; i++)
        {
            indstart++;
        }
        for(iterator<T> i = begin() ; i != end && indend < _size ; i++)
        {
            indend++;
        }
        if(checkindex(indstart) || checkindex(indend))
        {
            return;
        }
        try {
            T* newarr = reinterpret_cast<T*>(new int8_t[(_size - (indend  - indstart) - 1) * sizeof(T)]);
            size_t index = 0;
            for(size_t i = 0 ; i < _size ; i++)
            {
                if(i < indstart || i > indend)
                {
                    new(newarr + index) T(arr[i]);
                    index++;
                }
            }
            for(size_t i = 0 ; i < _size ; i++)
            {
                (arr + i)->~T();
            }
            //delete[] reinterpret_cast<int8_t*>(arr);
            arr = newarr;
            _size = _size - (indend  - indstart) - 1;
        } catch (...) {
            throw;
        }
    }
    void insert(iterator<T> ind , const T& value)
    {
        if(_size == _capacity)
        {
            reserve(2 * _capacity);
        }
        size_t index = 0;
        for(iterator<T> i = begin() ; i != ind && index < _size ; i++)
        {
            index++;
        }
        if(checkindex(index))
        {
            return;
        }
        try {
            T* newarr = reinterpret_cast<T*>(new int8_t[(_size + 1) * sizeof(T)]);
            for(size_t i = 0; i < index; i++)
            {
                new(newarr + i) T(arr[i]);
            }
            new(newarr + index) T(value);
            for(size_t i = index ; i < _size ; i++)
            {
                new(newarr + i + 1) T(arr[i]);
            }
            for(size_t i = 0 ; i < _size ; i++)
            {
                (arr + i)->~T();
            }
            delete[] reinterpret_cast<int8_t*>(arr);
            arr = newarr;
            _size++;
        } catch (...) {
            throw;
        }
    }
    template <typename name>
    void insert(iterator<T> pos , name inputstart, name inputend)
    {
        auto help = inputstart;
        size_t count = 0;
        while(help != inputend)
        {
            count++;
            help++;
        }
        help = inputstart;
        if(_size + count >= _capacity)
        {
            reserve(2*_capacity);
        }
        size_t indpos = 0;
        for(iterator<T> i = begin() ; i != pos && indpos < _size; i++)
        {
            indpos++;
        }
        if(checkindex(indpos))
        {
            return;
        }
        try {
            T* newarr = reinterpret_cast<T*>(new int8_t[_size + (inputend - inputstart) * sizeof(T)]);
            for(size_t i = 0 ; i < indpos; i++)
            {
                new(newarr + i) T(arr[i]);
            }
            for(size_t i = indpos ; help != inputend ; i++)
            {
                new(newarr + i) T(*(help++));
            }
            for(size_t i = indpos +(inputend - inputstart) ; i < _size + (inputend - inputstart); i++)
            {
                 new(newarr + i) T(arr[i]);
            }
            for(size_t i = 0 ; i < _size ; i++)
            {
                (arr + i)->~T();
            }
            delete[] reinterpret_cast<int8_t*>(arr);
            arr = newarr;
            _size = _size + (inputend - inputstart);
        } catch (...) {
            throw;
        }
    }
    template <typename... arg>
    void emplace_back(arg &&... args)
    {
        T inf(args...);
        push_back(inf);
    }
    template <typename... arg>
    void emplace(arg&&... args , iterator<T> index)
    {
        index.get_pointer()->~T();
        new(index.get_pointer()) T(args...);
    }
    T* data()
    {
        return &arr[0];
    }
    void assign(size_t amount , const T& value)
    {
        clear();
        for(size_t i = 0 ; i < amount ; i++)
        {
            push_back(value);
        }
    }
    T& at(size_t index)
    {
        return arr[index];
    }
    T& back()
    {
        return arr[_size - 1];
    }
    const_iterator<T> cbegin()
    {
        return const_iterator(arr);
    }
    T& front()
    {
        return arr[0];
    }
    reverse_iterator<T> rbegin()
    {
        return reverse_iterator(arr + _size - 1);
    }
    reverse_iterator<T> rend()
    {
        return reverse_iterator(arr - 1);
    }
    void swap(vector<T>& othervector)
    {
        size_t size = _size;
        size_t othersize = othervector.size();
        T value = T();
        if(size > othersize)
        {
            othervector.resize(size);
            othersize = size;
        }
        if(othersize > size)
        {
            resize(othersize);
            size = othersize;
        }
        T inf1;
        T inf2;
        for(size_t i = 0 ; i < size ; i++)
        {
            new(inf1) T(arr[i]);
            new(inf2) T(othervector[i]);
            new(arr + i) T(inf2);
            new(othervector + i) T(inf1);
        }
    }
    T& operator [](size_t ind)
    {
        return arr[ind];
    }
};
#endif // VECTOR_H
