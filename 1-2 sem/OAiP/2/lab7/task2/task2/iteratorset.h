#ifndef ITERATORSET_H
#define ITERATORSET_H
#include <iostream>
#include <memory>
#include "nodeset.h"
template <typename Key>
class iterator
{
private:
    std::shared_ptr<Node<Key>> current;
    std::shared_ptr<Node<Key>> root;
public:
    iterator(const std::shared_ptr<Node<Key>>& ptr, const std::shared_ptr<Node<Key>>& root)
    {
        current = ptr;
        this->root = root;
    }
    Key& operator*()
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
            std::shared_ptr<Node<Key>> p = current->parent;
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
            std::shared_ptr<Node<Key>> p = current->parrent;
            while(p && current == p->left)
            {
                current = p;
                p = p->parent   ;
            }
            current = p;
        }
    }
};
#endif // ITERATORSET_H
