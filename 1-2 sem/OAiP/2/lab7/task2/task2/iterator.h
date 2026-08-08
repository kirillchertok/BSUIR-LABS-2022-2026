#ifndef ITERATOR_H
#define ITERATOR_H
#include <iostream>
#include <memory>
#include "nodemap.h"
template <typename Key ,typename Value>
class iterator
{
private:
    std::shared_ptr<Node<Key,Value>> current;
    std::shared_ptr<Node<Key,Value>> root;
public:
    iterator(const std::shared_ptr<Node<Key,Value>>& ptr, const std::shared_ptr<Node<Key,Value>>& root)
    {
        current = ptr;
        this->root = root;
    }
    std::pair<Key,Value>& operator*()
    {
        return current->inf;
    }
    bool operator==(const iterator& other)
    {
        return current == other.current;
    }
    bool operator!=(const iterator& other)
    {
        return current != other.current;
    }
    iterator& operator++()
    {
        if(!current)
        {
            return *this;
        }
        if(current->right)
        {
            current = current->right;
            while(current->left)
            {
                current = current->left;
            }
        }
        else
        {
            std::shared_ptr<Node<Key,Value>> p = current->parent;
            while(p && current == p->right)
            {
                current = p;
                p = p->parent;
            }
            current = p;
        }
        return *this;
    }
    iterator& operator--()
    {
        if(!current)
        {
            if(!root)
            {
                return *this;
            }
            current = root;
            while(current->right)
            {
                current = current->right;
            }
            return *this;
        }
        if(current->left)
        {
            current = current->left;
            while(current->right)
            {
                current = current->right;
            }
        }
        else
        {
            std::shared_ptr<Node<Key,Value>> p = current->parrent;
            while(p && current == p->left)
            {
                current = p;
                p = p->parent   ;
            }
            current = p;
        }
    }
};
#endif // ITERATOR_H
