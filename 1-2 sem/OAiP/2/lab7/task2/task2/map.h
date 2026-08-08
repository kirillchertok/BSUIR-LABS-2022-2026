#ifndef MAP_H
#define MAP_H
#include <iostream>
#include <memory>
#include "nodemap.h"
#include "iterator.h"
template <typename Key, typename Value>
class map
{
protected:
    std::shared_ptr<Node<Key,Value>> root;
    size_t size;
    std::shared_ptr<Node<Key,Value>> grandparent(std::shared_ptr<Node<Key,Value>> node)
    {
        std::shared_ptr<Node<Key,Value>> tmp = node->parent;
        if(tmp && tmp->parent)
        {
            return tmp->parent;
        }
        else
        {
            return std::shared_ptr<Node<Key,Value>>();
        }
    }
    std::shared_ptr<Node<Key,Value>> uncle(std::shared_ptr<Node<Key,Value>> node)
    {
        std::shared_ptr<Node<Key,Value>> tmp = grandparent(node);
        if(tmp)
        {
            if(tmp->left == node->parent)
            {
                return tmp->right;
            }
            else
            {
                return tmp->left;
            }
        }
        else
        {
            return std::shared_ptr<Node<Key,Value>>();
        }
    }
    std::shared_ptr<Node<Key,Value>> sibling(std::shared_ptr<Node<Key,Value>> node)
    {
        if(!node->parent)
        {
            return std::shared_ptr<Node<Key,Value>>();
        }
        std::shared_ptr<Node<Key,Value>> p = p->parent;
        if(node == p->left)
        {
            return p->right;
        }
        else
        {
            return p->left;
        }
    }
    void RightRotate(std::shared_ptr<Node<Key,Value>> node)
    {
        std::shared_ptr<Node<Key,Value>> left = node->left;
        left->parent = node->parent;
        if(node->parent)
        {
            std::shared_ptr<Node<Key,Value>> p = node->parent;
            if(p->left == node)
            {
                p->left = left;
            }
            else
            {
                p->right = left;
            }
        }
        else
        {
            root = left;
        }
        node->left = left->right;
        if(left->right)
        {
            left->right->parent = node;
        }
        node->parent = left;
        left->right = node;
    }
    void LeftRotate(std::shared_ptr<Node<Key,Value>> node)
    {
        std::shared_ptr<Node<Key,Value>> right = node->right;
        right->parent = node->parent;
        if(node->parent)
        {
            std::shared_ptr<Node<Key,Value>> p = node->parent;
            if(p->left == node)
            {
                p->left = right;
            }
            else
            {
                p->right = right;
            }
        }
        else
        {
            root = right;
        }
        node->right = right->left;
        if(right->left)
        {
            right->left->parent = node;
        }
        node->parent = right;
        right->left = node;
    }
    void InsertCase1(std::shared_ptr<Node<Key,Value>> node)
    {
        if(!node->parent)
        {
            node->color = 1;
            return;
        }
        else
        {
            InsertCase2(node);
        }
    }
    void InsertCase2(std::shared_ptr<Node<Key,Value>> node)
    {
        if(node->parent->color == 1)
        {
            return;
        }
        else
        {
            InsertCase3(node);
        }
    }
    void InsertCase3(std::shared_ptr<Node<Key,Value>> node)
    {
        std::shared_ptr<Node<Key,Value>> u = uncle(node);
        if(u && !u->color)
        {
            node->parent->color = 1;
            u->color = 1;
            std::shared_ptr<Node<Key,Value>> g = grandparent(node);
            g->color = 0;
            InsertCase1(g);
        }
        else
        {
            InsertCase4(node);
        }
    }
    void InsertCase4(std::shared_ptr<Node<Key,Value>> node)
    {
        std::shared_ptr<Node<Key,Value>> g = grandparent(node);
        std::shared_ptr<Node<Key,Value>> tmp = node;
        std::shared_ptr<Node<Key,Value>> p = node->parent;
        if(node == p->right && p == g->left)
        {
            LeftRotate(p);
            tmp = node->left;
        }
        else if(node == p->left && p == g->right)
        {
            RightRotate(p);
            tmp = node->right;
        }
        InsertCase5(tmp);
    }
    void InsertCase5(std::shared_ptr<Node<Key,Value>> node)
    {
        std::shared_ptr<Node<Key,Value>> g = grandparent(node);
        std::shared_ptr<Node<Key,Value>> p = node->parent;
        p->color = 1;
        g->color = 0;
        if(node == p->left)
        {
            RightRotate(g);
        }
        else
        {
            LeftRotate(g);
        }
    }
    void DeleteCase1(std::shared_ptr<Node<Key,Value>>& node)
    {
        if(node->parent)
        {
            DeleteCase2(node);
        }
    }
    void DeleteCase2(std::shared_ptr<Node<Key,Value>>& node)
    {
        std::shared_ptr<Node<Key,Value>> s = sibling(node);
        std::shared_ptr<Node<Key,Value>> p = node->parent;
        bool scol = s ? s->color : 1;
        if(!scol)
        {
            p->color = 0;
            s->color = 1;
            if(node == p->left)
            {
                LeftRotate(p);
            }
            else
            {
                RightRotate(p);
            }
        }
        else
        {
            DeleteCase3(node);
        }
    }
    void DeleteCase3(std::shared_ptr<Node<Key,Value>>& node)
    {
        std::shared_ptr<Node<Key,Value>> s = sibling(node);
        std::shared_ptr<Node<Key,Value>> p = node->parent;
        bool scol = s ? s->color : 1;
        bool lcol = s && s->left ? s->left->color : 1;
        bool rcol = s && s->right ? s->right->color : 1;
        if(p->color && scol && lcol && rcol)
        {
            if(s)
            {
                s->color = 0;
                DeleteCase1(p);
            }
        }
        else
        {
            DeleteCase4(node);
        }
    }
    void DeleteCase4(std::shared_ptr<Node<Key,Value>>& node)
    {
        std::shared_ptr<Node<Key,Value>> s = sibling(node);
        std::shared_ptr<Node<Key,Value>> p = node->parent;
        bool scol = s ? s->color : 1;
        bool lcol = s && s->left ? s->left->color : 1;
        bool rcol = s && s->right ? s->right->color : 1;
        if(p->color && scol && lcol && rcol)
        {
            if(s)
            {
                s->color = 0;
                p->color = 1;
            }
        }
        else
        {
            DeleteCase5(node);
        }
    }
    void DeleteCase5(std::shared_ptr<Node<Key,Value>>& node)
    {
        std::shared_ptr<Node<Key,Value>> s = sibling(node);
        std::shared_ptr<Node<Key,Value>> p = node->parent;
        bool lcol = s && s->left ? s->left->color : 1;
        bool rcol = s && s->right ? s->right->color : 1;
        if(s->color)
        {
            if(node == p->left && rcol && !lcol)
            {
                s->color = 0;
                s->left->color = 1;
                RightRotate(s);
            }
            else if(node == p->right && lcol && !rcol)
            {
                s->color = 0;
                s->right->color = 1;
                LeftRotate(s);
            }
        }
        DeleteCase6(node);
    }
    void DeleteCase6(std::shared_ptr<Node<Key,Value>>& node)
    {
        std::shared_ptr<Node<Key,Value>> s = sibling(node);
        std::shared_ptr<Node<Key,Value>> p = node->parent;
        s->color = p->color;
        p->color = 1;
        if(node == p->left)
        {
            if(s->right)
            {
                s->right->color = 1;
            }
            LeftRotate(p);
        }
        else
        {
            if(s->left)
            {
                s->left->color = 1;
                RightRotate(p);
            }
        }
    }
    void copymap(std::shared_ptr<Node<Key,Value>> node)
    {
        if(!node)
        {
            return;
        }
        copymap(node->left);
        insert(node->inf.first,node->inf.second);
        copymap(node->right);
    }
public:
    typedef iterator<Key,Value> iterator;
    map()
    {
        root = nullptr;
        size = 0;
    }
    map(const map& other)
    {
        root = nullptr;
        size = 0;
        copymap(other.root);
    }
    map& operator=(const map& other)
    {
        if(this != & other)
        {
            root = nullptr;
            size = 0;
            copymap(other.root);
        }
    }
    iterator begin()
    {
        std::shared_ptr<Node<Key,Value>> tmp = root;
        while(tmp->left)
        {
            tmp = tmp->left;
        }
        return iterator(tmp,root);
    }
    iterator end()
    {
        return iterator(nullptr,root);
    }
    iterator find(const Key& key)
    {
        std::shared_ptr<Node<Key,Value>> tmp = root;
        while(tmp)
        {
            if(tmp->inf.first > key)
            {
                tmp = tmp->left;
            }
            else if(tmp->inf.first < key)
            {
                tmp = tmp->right;
            }
            else
            {
                return {tmp,root};
            }
        }
        return {nullptr,root};
    }
    map& operator[](const Key& key)
    {
        std::shared_ptr<Node<Key,Value>> tmp = root;
        while(tmp)
        {
            if(tmp->inf.first > key)
            {
                tmp = tmp->left;
            }
            else if(tmp->inf.first < key)
            {
                tmp = tmp->right;
            }
            else
            {
                return tmp->inf.sevond;
            }
        }
        insert(key,Value()); //?
        return (*this)[key]; //?
    }
    void clean(std::shared_ptr<Node<Key,Value>> node)
    {
        if(!node)
        {
            return;
        }
        clean(node->left);
        clean(node->right);
        node.reset();
    }
    void clean()
    {
        clean(root);
        size = 0;
    }
    size_t getsize()
    {
        return size;
    }
    std::shared_ptr<Node<Key,Value>>& getroot()
    {
        return root;
    }
    void insert(const Key& key , const Value& value)
    {
        std::shared_ptr<Node<Key,Value>> tmp = root;
        std::shared_ptr<Node<Key,Value>> p = std::shared_ptr<Node<Key,Value>>();
        while(tmp)
        {
            p = tmp;
            if(tmp->inf.first > key)
            {
                tmp = tmp->left;
            }
            else if(tmp->inf.first < key)
            {
                tmp = tmp->right;
            }
            else
            {
                return;
            }
        }
        tmp = std::shared_ptr<Node<Key,Value>>(new Node<Key,Value>(key,value));
        tmp->parent = p;
        if(p)
        {
            if(tmp->inf.first > p->inf.first)
            {
                p->right = tmp;
            }
            else
            {
                p->left = tmp;
            }
        }
        else
        {
            root = tmp;
        }
        InsertCase1(tmp);
        size++;
        return;
    }
    void erase(const Key& key)
    {
        if(!size)
        {
            return;
        }
        std::shared_ptr<Node<Key,Value>> tmp = root;
        while(tmp)
        {
            if(tmp->inf.first == key)
            {
                break;
            }
            else if(key < tmp->inf.first)
            {
                tmp = tmp->left;
            }
            else
            {
                tmp = tmp->right;
            }
        }
        if(!tmp)
        {
            return;
        }
        if(!tmp->parent && !tmp->left && !tmp->right)
        {
            root = std::shared_ptr<Node<Key,Value>>();
            return;
        }
        if(tmp->left && tmp->right)
        {
            std::shared_ptr<Node<Key,Value>> removed = tmp->left;
            while(removed->right)
            {
                removed = removed->right;
            }
            tmp->inf.first = removed->inf.first;
            tmp->inf.second = removed->inf.second;
            tmp = removed;
        }
        std::shared_ptr<Node<Key,Value>> child = tmp->left ? tmp->left : tmp->right;
        if(!child)
        {
            if(tmp->color)
            {
                DeleteCase1(tmp);
            }
            std::shared_ptr<Node<Key,Value>> p = tmp->parent;
            if(p->left == tmp)
            {
                p->left = child;
            }
            else
            {
                p->right = child;
            }
        }
        else
        {
            child->parent = tmp->parent;
            std::shared_ptr<Node<Key,Value>> p = tmp->parent;
            if(tmp->parent  )
            {
                if(tmp == p->left)
                {
                    p->left = child;
                }
                else
                {
                    p->right = child;
                }
            }
            else
            {
                root = child;
            }
            if(tmp->color)
            {
                if(!child->color)
                {
                    child->color = 1;
                }
                else
                {
                    DeleteCase1(child);
                }
            }
        }
    }
};
#endif // MAP_H
