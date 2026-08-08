#ifndef UNORDERED_MAP_H
#define UNORDERED_MAP_H
#include <forward_list>
#include <iostream>
template <typename Key>
struct hash{
    size_t operator()(const Key& key)
    {
        auto ptr = reinterpret_cast<const uint8_t*>(&key);
        size_t size = sizeof(Key);
        size_t hash = 0;
        for(size_t i = 0 ; i < size ; i++)
        {
            hash ^= static_cast<size_t>(*(ptr + i));
        }
        return hash;
    }
};
template <>
struct hash<std::string>{
    size_t operator()(const std::string& string)
    {
        size_t hash = 0;
        for(size_t i = 0 ; i < string.size() ; i++)
        {
            hash += static_cast<size_t>(string[i]) * (i + 1);
        }
        return hash;
    }
};
template <>
struct hash<int>{
    size_t operator()(int key)
    {
        return static_cast<size_t>(key);
    }
};
template <typename Key , typename Value , class Hash = hash<Key>>
class unordered_map
{
private:
    std::forward_list<std::pair<Key,Value>>* base;
    size_t size;
    size_t capacity;
public:
    size_t hash(const Key& key)
    {
        return Hash{}(key) % capacity;
    }
    unordered_map(size_t size = 32)
    {
        base = new std::forward_list<std::pair<Key,Value>>[size];
        capacity = 0;
        size = 0;
    }
    void rehash(size_t n)
    {
        if(n > capacity)
        {
            size_t oldcap = capacity;
            capacity = n;
            auto newbase = new std::forward_list<std::pair<Key,Value>>[n]{};
            for (size_t i = 0; i < oldcap; ++i)
            {
                for (const auto& element : base[i])
                {
                    size_t index = hash(element.first);
                    newbase[index].emplace_front(element.first, element.second);
                }
            }
            delete[] base;
            base = newbase;
        }
    }
    void insert(const Key& key , const Value& value)
    {
        size_t index = hash(key);
        if(size >= capacity * 0.8)
        {
            rehash(capacity * 2);;
        }
        base[index].emplace_front(value);
        size++;
    }
    void erase(const Key& key)
    {
        size_t index = hash(key);
        if(size == 0)
        {
            return;
        }
        auto& list = base[index];
        auto prev = base->before_begin();
        for(auto it = base->begin() ; it != base->end();++it)
        {
            if(it->first == key)
            {
                base->erase_after(prev);
                size--;
                return;
            }
            ++prev;
        }
        return;
    }
    Value operator[](const Key& key)
    {
        size_t index = hash(key);
        auto& list = base[index];
        for (auto& element : list)
        {
            if (element.first == key)
            {
                return element.second;
            }
        }
            insert(key, Value());
            return (*this)[key];
    }
    bool contains(const Key& key)
    {
        size_t index = hash(key);
        auto& list = base[index];
        for (auto& element : list)
        {
            if (element.first == key)
            {
                return true;
            }
        }
        return false;
    }
};

#endif // UNORDERED_MAP_H
