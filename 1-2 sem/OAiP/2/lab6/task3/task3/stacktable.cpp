#include <iostream>
#include <QString>
#include <QVector>
#include "stack.cpp"
template <typename T ,typename Key, size_t K = 2048>
class stacktable{
protected:
    Stack<std::pair<Key,T>> *table;
    size_t size;
    size_t hash(const Key& key)
    {
        return static_cast<size_t>(key % K);
    }
public:
    stacktable()
    {
        size = 0;
        table = new Stack<std::pair<Key,T>>[K];
    }
    ~stacktable()
    {
        delete[] table;
    }
    size_t getsize()
    {
        return size;
    }
    void insert(Stack<std::pair<Key,T>>& other,const T& value , const Key& key)
    {
        size_t index = hash(key);
        if(used(table[index],key))
        {
            Stack<std::pair<Key,T>> tmp;
            while(other.getsize() != 0 )
            {
                if(other.gettop().first == key)
                {
                    other.pop();
                    other.push_back(std::make_pair(key,value));
                    while(tmp.getsize() != 0)
                    {
                        other.push_back(tmp.gettop());
                        tmp.pop();
                    }
                    return;
                }
                tmp.push_back(table->gettop());
                other.pop();
            }
            while(tmp.getsize() != 0)
            {
                other.push_back(tmp.gettop());
                tmp.pop();
            }
        }
        else
        {
            table[index].push_back(std::make_pair(key,value));
            size++;
        }
    }
    void insert(const T& value , const Key& key)
    {
        insert(table[hash(key)],value,key);
    }
    void erase(Stack<std::pair<Key,T>>& other,const Key& key)
    {
        Stack<std::pair<Key,T>> tmp;
        while(other.getsize() != 0 )
        {
            if(other.gettop().first == key)
            {
                other.pop();
                size--;
                break;
            }
            tmp.push_back(other.gettop());
            other.pop();
        }
        while(tmp.getsize() != 0)
        {
            other.push_back(tmp.gettop());
            tmp.pop();
        }
    }
    void erase(const Key& key)
    {
        if(size > 0)
        {
            erase(table[hash(key)],key);
        }
    }
    T operator[](const Key& key)
    {
        return find(table[hash(key),key]);
    }
    bool used(Stack<std::pair<Key,T>>& other,const Key& key)
    {
        Stack<std::pair<Key,T>> tmp;
        while(other.getsize() != 0 )
        {
            if(other.gettop().first == key)
            {
                while(tmp.getsize() != 0)
                {
                    other.push_back(tmp.gettop());
                    tmp.pop();
                }
                return true;
            }
            tmp.push_back(other.gettop());
            other.pop();
        }
        while(tmp.getsize() != 0)
        {
            other.push_back(tmp.gettop());
            tmp.pop();
        }
        return false;
    }
    T find(Stack<std::pair<Key,T>>& other,const Key& key)
    {
        Stack<std::pair<Key,T>> tmp;
        while(other.getsize() != 0 )
        {
            if(other.gettop().first == key)
            {
                auto elem = other.gettop().second;
                while(tmp.getsize() != 0)
                {
                    other.push_back(tmp.gettop());
                    tmp.pop();
                }
                return elem;
            }
            tmp.push_back(table->gettop());
            other.pop();
        }
        while(tmp.getsize() != 0)
        {
            other.push_back(tmp.gettop());
            tmp.pop();
        }
        other.push_back(std::make_pair(key,T()));
        return other.gettop().second;
    }
    T find(const Key& key)
    {
        return find(table[hash(key)],key);
    }
    QVector<QString> getinf()
    {
        QVector<QString> stacks;
        for (size_t i = 0; i < K; ++i)
        {
            QString buf;
            auto tmp = table[i];
            while (tmp.getsize() != 0)
            {
                buf.append(QString::number(tmp.gettop().first) + " ");
                tmp.pop();
            }
            stacks.push_back(buf);
        }
        return stacks;
    }
};

class Solve : stacktable<int ,int ,15>
{
private:
    size_t K = 15;
public:
    Solve() = default;
    void createrandom()
    {
        srand(time(NULL));
        for(size_t i = 0 ; i < 16 ; i++)
        {
            int num = rand() % 100;
            insert(num,num);
        }
    }
    int getminkey()
    {
        int res = -1;
        int minkey = 1000000;
        for(int i = 0 ; i < K ; ++i)
        {
            auto tmp = table[i];
            while(tmp.getsize() != 0)
            {
                if(tmp.gettop().first < minkey)
                {
                    minkey = tmp.gettop().first;
                }
                tmp.pop();
            }
        }
        res = find(minkey);
        return res;
    }
    QVector<QString> getinfsolve()
    {
        QVector<QString> stacks;
        for (size_t i = 0; i < K; ++i)
        {
            QString buf;
            auto tmp = table[i];
            while (tmp.getsize() != 0)
            {
                buf.append(QString::number(tmp.gettop().first) + " ");
                tmp.pop();
            }
            stacks.push_back(buf);
        }
        return stacks;
    }
};






































