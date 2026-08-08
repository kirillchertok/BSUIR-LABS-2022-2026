#include <iostream>
template <typename T>
class Deque
{    
private:
    //!a -> a = 0
    const size_t numcell = 2;
    T** deque;
    size_t size;
    size_t capacity;
    size_t _end;
    size_t _begin;
public:
    class iter
        {
        private:
            Deque<T>* pointer;
            size_t index;
        public:
            iter()
            {
                pointer = nullptr;
                index = 0;
            }
            bool operator!=(const iter& other)
            {
                return index != other.index;
            }
            explicit iter(Deque<T>* ptr, size_t ind)
            {
                this->pointer = ptr;
                index = ind;
            }
            iter(const iter& other)
            {
                pointer = other.pointer;
                index =  other.index;
            }
            iter operator=(const iter& other)
            {
                pointer = other.pointer;
                index =  other.index;
            }
            iter(iter && other)
            {
                pointer = other.pointer;
                index =  other.index;
                other.pointer = nullptr;
                other.index = 0;
            }
            iter operator=(iter&& other)
            {
                pointer = other.pointer;
                index =  other.index;
                other.pointer = nullptr;
                other.index = 0;
            }
            bool operator==(const iter& other)
            {
                return index == other.index;
            }
            iter operator++()
            {
                iter old = *this;
                index++;
                return old;
            }
            iter operator--()
            {
                index--;
                return *this;
            }
            iter operator+(int n)
            {
                index += n;
                return *this;
            }
            iter operator-(int n)
            {
                index -= n;
                return *this;
            }
            T operator*()
            {
                return (*pointer)[index];
            }
            T* operator->()
            {
                return *pointer + index;
            }
        };
    size_t iaFromID(size_t id)
    {
        return (id + _begin) % (numcell * capacity);
    }
    size_t ibFromIA(size_t ia)
    {
        return ia / numcell;
    }
    size_t icFromIA(size_t ia)
    {
        return ia % numcell;
    }
    iter end()
    {
        return iter(this, size);
    }
    iter begin()
    {
        return iter(this,0);
    }
    Deque()
    {
        size = 0;
        capacity = 1;
        _begin = 0;
        _end = 0;
        deque = new T*[numcell]{nullptr};
        deque[0] = static_cast<T*>(::operator new(numcell * sizeof(T)));
    }
    T operator[](size_t index)
    {
        return deque[ibFromIA(iaFromID(index))][icFromIA(iaFromID(index))];
    }
    size_t getsize()
    {
        return size;
    }
    size_t getcapacity()
    {
        return capacity * numcell;
    }
    bool empty()
    {
        return !size;
    }
    void push_front(T inf)
    {
            if(_begin)
            {
                _begin--;
            }
            else
            {
                _begin = (numcell * capacity) - 1;
            }
            if((ibFromIA(_begin) == ibFromIA(_end) && size >= numcell - 1) || size == capacity * numcell)
            {
                auto newdeque = new T*[capacity * 2]{ nullptr };
                size_t help = 0;
                for(size_t i = ibFromIA(_begin); help < capacity ; i++)
                {
                    i %= capacity;
                    newdeque[help] = deque[i];
                    help++;
                }
                delete[] deque;
                deque = newdeque;
                capacity *= 2;
                _begin = icFromIA(_begin);
                _end = iaFromID(size);
            }
            if (!deque[ibFromIA(_begin)]) {
                deque[ibFromIA(_begin)] = reinterpret_cast<T*>(new int8_t[numcell * sizeof(T)]);
            }
            new (deque[ibFromIA(_begin)] + icFromIA(_begin)) T(inf);
            size++;
    }
    void push_back(T inf)
    {
        if ((size == capacity * numcell) || ((_end / numcell) == (_begin / numcell) && size >= numcell - 1)) {
            T** newdeque = new T* [capacity * 2] { nullptr };
            size_t counter = 0;
            for (size_t i = _begin / numcell; counter < capacity; i++) {
                i %= capacity;
                newdeque[counter] = deque[i];
                counter++;
            }
            delete[] deque;
            deque = newdeque;
            capacity *= 2;
            _begin %= numcell;
            }
            size_t ind = iaFromID(size);
            size_t ibhelp = ibFromIA(ind);
            size_t ichelp = icFromIA(ind);
            if (!deque[ibhelp])
            {
                deque[ibhelp] = reinterpret_cast<T*>(new int8_t[numcell * sizeof(T)]);
            }
            new (deque[ibhelp] + ichelp) T(inf);
            ++size;
            _end = iaFromID(_end);
    }
    void pop_back()
    {
        if(size != 0)
        {
            size_t ichelp = icFromIA(_end);
            size_t ibhelp = ibFromIA(_end);
            (deque[ibhelp] + ichelp - 1)->~T();
            if(_end != 0)
            {
                _end--;
            }
            size--;
            if(size == 0)
            {
                _begin = 0;
                _end = 0;
            }
        }
    }
    void pop_front()
    {
        if(size != 0)
        {
            size_t ichelp = icFromIA(_begin);
            size_t ibhelp = ibFromIA(_begin);
            /*if(sizeof(T) == 4)
            {
                int kostyl = -1;
                new (deque[0] + icFromIA(0)) T(kostyl);
            }
            else
            {*/
                (deque[ibhelp] + ichelp)->~T();
            //}
            _begin++;
            size--;
            if(size == 0)
            {
                _begin = 0;
            }
        }
    }
    void clear()
    {
        for(size_t i = 0 ; i < size ; i++)
        {
            pop_back();
        }
        size = 0;
    }
};
































































