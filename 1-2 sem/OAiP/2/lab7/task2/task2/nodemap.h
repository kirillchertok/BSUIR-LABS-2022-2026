#ifndef NODEMAP_H
#define NODEMAP_H
#include <iostream>
#include <memory>
template <typename Key, typename Value>
struct Node
{
    std::shared_ptr<Node<Key,Value>> left;
    std::shared_ptr<Node<Key,Value>> right;
    std::shared_ptr<Node<Key,Value>> parent;
    std::pair<Key,Value> inf;
    bool color; // red - false , black - true
    Node() : inf(Key(),Value())
    {
        left = nullptr;
        right = nullptr;
        parent = nullptr;
        color = false;
    }
    Node(const Key& key,const Value& value)
        :inf(key,value)
    {
        left = nullptr;
        right = nullptr;
        parent = nullptr;
        color = false;
    }
    Node(const Key& key , const Value& value , std::shared_ptr<Node<Key,Value>> parent)
        :inf(key,value)
    {
        left = nullptr;
        right = nullptr;
        this->parent = parent;
        color = false;
    }
};

#endif // NODEMAP_H
