#include <iostream>
#include <QString>
#include <QTreeWidget>
struct fields
{
    std::string str;
    size_t num;
};
class tree
{
private:
    struct element
    {
        fields inf;
        element* left;
        element* right;
        element(const std::string& str,const size_t& num)
        {
            inf.num = num;
            inf.str = str;
        }
        element()
        {
            left = nullptr;
            right = nullptr;
        }
    };
    void addelement(element* &node,std::string s , size_t n)
    {
        if(node == nullptr)
        {
            node = new element();
            node->inf.num = n;
            node->inf.str = s;
            //node->right = nullptr;
            //node->left = nullptr;
        }
        else if(n < node->inf.num)
        {
            addelement(node->left,s,n);
            node = balance(node);
        }
        else
        {
            addelement(node->right,s,n);
            node = balance(node);
        }
    }
    element* minvalue(element* node)
    {
        element* current = node;
        while(current && current->left != nullptr)
        {
            current = current->left;
        }
        return current;
    }
    element* deleteelem(element* &node,size_t index)
    {
        if(node == nullptr)
        {
            return node;
        }
        else
        {
            if(index == node->inf.num)
            {
                if(node->left == nullptr && node->right == nullptr)
                {
                    delete node;
                    node = nullptr;
                }
                else if(node->left == nullptr)
                {
                    element* tmp = node->right;
                    delete node;
                    return tmp;
                }
                else if(node->right == nullptr)
                {
                    element* tmp = node->left;
                    delete node;
                    return tmp;
                }
                else
                {
                    element* tmp = minvalue(node->right);
                    node->inf.num = tmp->inf.num;
                    node->right = deleteelem(node->right,tmp->inf.num);
                }
            }
            else if(index < node->inf.num)
            {
                deleteelem(node->left,index);
            }
            else if(index > node->inf.num)
            {
                deleteelem(node->right,index);
            }
        }
        if(node == nullptr)
        {
            return nullptr;
        }
        return balance(node);
    }
    element* findelem(element* node , size_t n)
    {
        if(node == nullptr || node->inf.num == n)
        {
            return node;
        }
        else if (n < node->inf.num)
        {
            return findelem(node->left,n);
        }
        else
        {
            return findelem(node->right,n);
        }
    }
    int height(element* node)
    {
        if(node == nullptr)
        {
            return 0;
        }
        return std::max(height(node->right),height(node->left)) + 1;
    }
    element* rightrotate(element*& node)
    {
        element* help = node->left;
        node->left = help->right;
        help->right = node;
        return help;
    }
    element* leftrotate(element*& node)
    {
        element* help = node->right;
        node->right = help->left;
        help->left = node;
        return help;
    }
    /*int balancefactor(element* node)
    {
        if(node == nullptr)
        {
            return 0;
        }
        return height(node->left) - height(node->right);
    }*/
    element* balance(element*& node)
    {
        int leftheight = height(node->left);
        int rightreight = height(node->right);
        if(/*balancefactor(node) == 2*/leftheight - rightreight > 1)
        {
            if(height(node->left->left) >= height(node->left->right))
            {
                node = rightrotate(node);
            }
            else
            {
                node->left = leftrotate(node->left);
                node = rightrotate(node);
            }
        }
        else if(/*balancefactor(node) == 2*/rightreight - leftheight > 1)
        {
            if(height(node->right->right) >= height(node->right->left))
            {
                node = leftrotate(node);
            }
            else
            {
                node->right = rightrotate(node->right);
                node = leftrotate(node);
            }
        }
        return node;
    }
    int countnodes(element* node)
    {
        if(node->right == nullptr && node->left == nullptr)
        {
            return 1;
        }
        int left, right;
        if (node->left != nullptr)
        {
            left = countnodes(node->left);
        }
        else
        {
            left = 0;
        }
        if (node->right != nullptr)
        {
            right = countnodes(node->right);
        }
        else
        {
            right = 0;
        }
        return right+1;
    }
    element* root;
public:
    tree()
    {
        root = nullptr;
    }
    void insert(std::string s, size_t n)
    {
        addelement(root,s,n);
    }
    void erase(size_t n)
    {
        root = deleteelem(root,n);
        root = balance(root);
    }
    QString find(size_t n)
    {
        QString tmp = QString::fromStdString(findelem(root,n)->inf.str);
        return tmp;
    }
    void printinorder(element* node , QString &res)
    {
        if(node == nullptr)
        {
            return;
        }
        printinorder(node->left,res);
        res.push_back(QString::number(node->inf.num) + " ");
        printinorder(node->right,res);
    }
    void printpostorder(element* node , QString &res)
    {
        if(node == nullptr)
        {
            return;
        }
        printpostorder(node->left,res);
        printpostorder(node->right,res);
        res.push_back(QString::number(node->inf.num) + " ");
    }
    void printpreorder(element* node , QString &res)
    {
        if(node == nullptr)
        {
            return;
        }
        res.push_back(QString::number(node->inf.num) + " ");
        printpreorder(node->left,res);
        printpreorder(node->right,res);
    }
    int countright()
    {
        return countnodes(root);
    }
    void addNode(element* node, QTreeWidgetItem *parentItem)
    {
        if (!node) return;
        QTreeWidgetItem *item = new QTreeWidgetItem(parentItem, QStringList(QString::number(node->inf.num)));
        addNode(node->left, item);
        addNode(node->right, item);
    }
    element* get_root()
    {
        return root;
    }
    void clear(element* node)
    {
        if (!node) {
                return;
            }
            clear(node->right);
            clear(node->left);
            delete node;
    }
    void clear()
    {
        clear(root);
        root = nullptr;
    }
};
