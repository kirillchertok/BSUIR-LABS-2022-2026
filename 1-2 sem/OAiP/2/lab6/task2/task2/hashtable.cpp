#include <iostream>
template <typename T, size_t K = 2048>
class hashtable
{
private:
    struct element
    {
        T inf;
        size_t key;
        bool state;
        element() : inf(T())
        {
            state = false;
            key = 0;
        }
        element(const element& value)
        {
            key = value.key;
            inf = value.inf;
            state = value.state;
        }
        element(const T& value , size_t key)
        {
            inf = value;
            this->key = key;
            state = true;
        }
    };
    element* base;
    size_t size;
    size_t h1(size_t key)
    {
        return key % K;
    }
    size_t h2(size_t key)
    {
        return 1 + (key % (K - 1));
    }
public:
    hashtable()
    {
        size = 0;
        base = new element[K];
    }
    hashtable(const hashtable& other)
    {
        base = reinterpret_cast<element>(new int8_t[sizeof(element) * K]);
        for(size_t i = 0 ; i < K  ;i++)
        {
            new (base + i) element(other.base[i]);
        }
        size = other.size;
    }
    hashtable operator=(const hashtable& other)
    {
        if(this != &other)
        {
            base = reinterpret_cast<element>(new int8_t[sizeof(element) * K]);
            for(size_t i = 0 ; i < K  ;i++)
            {
                new (base + i) element(other.base[i]);
            }
            size = other.size;
        }
    }
    void insert(const T& value , size_t key)
    {
        if(size == K)
        {
            return;
        }
        size_t hash1 = h1(key);
        size_t hash2 = h2(key);
        size_t index = hash1;
        size_t i = 1;
        while(base[index].state)
        {
            index = (hash1 + i * hash2) % K;
            i++;
        }
        new (base + index) T(value);
        base[index].state = true;
        size++;
    }
    void erase(size_t key)
    {
        if(size == 0)
        {
            return;
        }
        size_t hash1 = h1(key);
        size_t hash2 = h2(key);
        size_t index = hash1;
        size_t i = 1;
        while(base[index].key != key && base[index].state && i <= K)
        {
            index = (hash1 + i * hash2) % K;
            i++;
        }
        if(base[index].key == key && base[index].state)
        {
            base[index].state = false;
            size--;
        }
    }
    T operator[](const size_t& key)
    {
        size_t hash1 = h1(key);
        size_t hash2 = h2(key);
        size_t index = hash1;
        size_t i = 1;
        while(base[index].key != key && base[index].state && i <= K)
        {
            index = (hash1 + i * hash2) % K;
            i++;
        }
        if(base[index].key == key && base[index].state)
        {
            return base[index].inf;
        }
        else
        {
            new (base + index) element(key,T());
            return *(new T());
        }
    }

};
