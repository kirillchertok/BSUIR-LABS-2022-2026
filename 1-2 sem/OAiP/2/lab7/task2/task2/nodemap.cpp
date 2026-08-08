#include <iostream>
#include <memory>
template <typename Key, typename Value>
struct Node
{
    std::shared_ptr<Node<Key,Value>> left;
    std::shared_ptr<Node<Key,Value>> right;
    std::weak_ptr<Node<Key,Value>> parent;
    std::pair<Key,Value> inf;
    bool color; // red - false , black - true
    Node()
    {
        left = nullptr;
        right = nullptr;
        parent = nullptr;
        inf.first = Key();
        inf.second = Value();
        color = false;
    }
    Node(const Key& key , const Value& value , std::shared_ptr<Node<Key,Value>> parent)
    {
        left = nullptr;
        right = nullptr;
        this->parent = parent;
        color = false;
        inf.first = key;
        inf.second = value;
    }
};
