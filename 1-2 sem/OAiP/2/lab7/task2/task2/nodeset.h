#ifndef NODESET_H
#define NODESET_H
#include <iostream>
#include <memory>
template <typename Key>
struct Node
{
    std::shared_ptr<Node<Key>> left;
    std::shared_ptr<Node<Key>> right;
    std::shared_ptr<Node<Key>> parent;
    Key key;
    bool color; // red - false , black - true
    Node()
        : key(Key())
    {
        left = nullptr;
        right = nullptr;
        parent = nullptr;
        color = false;
    }
    Node(const Key& key)
        :key(key)
    {
        left = nullptr;
        right = nullptr;
        parent = nullptr;
        color = false;
    }
    Node(const Key& key , std::shared_ptr<Node<Key>> parent)
        :key(key)
    {
        left = nullptr;
        right = nullptr;
        this->parent = parent;
        color = false;
    }
};
#endif // NODESET_H
