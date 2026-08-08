/*#include <iostream>
template <class T>
struct element
{
    T information;
    element<T>* next;
    element<T>* prev;
};
template <typename T>
class list
{
private:
    element<T>* begin;
    element<T>* end;
    int count;
public:
    list<T>()
    {
        begin = nullptr;
        end = nullptr;
        count = 0;
    }
    ~list<T>()
    {
        clear();
    }
    int getcount()
    {
        return count;
    }
    bool checkindex(int index)
    {
        return (index >= 0) && (index < count);
    }
    void changeelem(T inf, int index)
    {
        element<T>* item = move(index);
        item->information = inf;
    }
    void _delete(int index)
    {
        if (count == 0) return;
        if (!(checkindex(index))) return;
        element<T>* item = move(index);
        element<T>* itemnext = item->next;
        element<T>* itemprev = item->prev;
        if ((count > 1) && (itemnext != nullptr))
        {
            itemnext->prev = itemprev;
        }
        if ((count > 1) && (itemprev != nullptr))
        {
            itemprev->next = itemnext;
        }
        if (index == 0)
        {
            begin = itemnext;
        }
        if (index == count - 1)
        {
            end = itemprev;
        }
        delete item;
        count--;
    }
    void clear()
    {
        int n = count;
        for (int i = 0; i < n; i++)
        {
            _delete(0);
        }
        begin = nullptr;
        end = nullptr;
        count = 0;
    }
    void create(T inf)
    {
        element<T>* elem = new element<T>;
        if (count == 0)
        {
            elem->next = nullptr;
            elem->prev = nullptr;
            elem->information = inf;
            begin = end = elem;
            count++;
        }
        else
        {
            elem->next = nullptr;
            elem->information = inf;
            elem->prev = end;
            end->next = elem;
            end = elem;
            count++;
        }
    }
    void insert(T inf, int index)
    {
        if (!(checkindex(index))) return;
        if (index == 0)
        {
            element<T>* item = new element<T>;
            item->information = inf;
            item->next = begin;
            item->prev = nullptr;
            begin->prev = item;
            begin = item;
            count++;
        }
        if (index == count)
        {
            element<T>* item = new element<T>;
            item->information = inf;
            item->next = nullptr;
            item->prev = end;
            if (end != nullptr)
            {
                end->next = item;
            }
            end = item;
            count++;
        }
        if (index != 0 && index != count)
        {
            element<T>* itemprev = move(index - 1);
            element<T>* itemnow = move(index);
            element<T>* item = new element<T>;
            item->prev = itemprev;
            item->next = itemnow;
            item->information = inf;
            itemprev->next = item;
            itemnow->prev = item;
            count++;
        }

    }
    element<T>* move(int index)
    {
        element<T>* t;
        if (count / 2 >= index)
        {
            t = begin;
            for (int i = 0; i < index; ++i)
            {
                t = t->next;
            }
        }
        else
        {
            t = end;
            for (int i = count - 1; i > index; i--)
            {
                t = t->prev;
            }
        }
        return t;
    }
    T getelemnt(int index)
    {
        if (!(checkindex(index)))
        {
            throw "Incorrect index";
        }
        element<T>* item = move(index);
        return item->information;
    }
    T& operator [](int ind)
    {
        return getelemnt(ind);
    }
};
template <typename T = char>
class iterator
{
private:
    T* it;
public:
    iterator()
    {
        it = nullptr;
    }
    iterator(T* other)
    {
        it = other;
    }
    iterator(const iterator& other)
    {
        this->it = other.it;
    }
    T operator*()
    {
        return *it;
    }
    iterator<T>& operator++()
    {
        it++;
        return *this;
    }
    iterator<T> operator--()
    {
        it--;
        return *this;
    }
    bool operator!=(iterator other)
    {
        return it != other.it;
    }
    bool operator==(iterator other)
    {
        return it == other.it;
    }
    iterator<T> operator+(int n)
    {
        it = it + n;
        return *this;
    }
    iterator<T> operator-(int n)
    {
        it = it - n;
        return *this;
    }
    iterator<T> operator=(iterator<T>& other)
    {
        it = other.it;
        return *this;
    }
    iterator<T> operator=(iterator<T>* other)
    {
        it = other->it;
        return *this;
    }
    T* get_pointer()
    {
        return it;
    }
    list<list<char>>* skipempty()
    {
        if (*(it))
        {
            return it;
        }
        else
        {
            return;
        }
    }
    list<std::string> depper(list<list<char>> a)
    {
        int i = 0;
        std::string str;
        list<std::string> newlist;
        while (a.getcount() < i)
        {
            list<char> other;
            other = a.getelemnt();
            for (int j = 0; j < other.getcount(); j++)
            {
                str.push_back(other.getelement(j))
            }
            if()
            {

            }
            newlist.create(str);
        }
    }
};
int main()
{
    std::string input;
    const long long zxc = 109745084771;
    std::cin >> input;
    list<list<char>>* arr;
    list<char> in;
    int i = 0;
    int sum = 0;
    while (i < input.size())
    {
        while (input[i] != ' ')
        {
            sum += input[i];
            i++;
            in.create(input[i]);
        }
        int index = sum % zxc;
        arr[index].create(in);
        sum = 0;
        in.clear();
    }

}*/
#include <iostream>

template<class T>
struct element {
    T data;
    element* next;
    element* prev;
};

template<class T>
class list {
private:
    element<T>* begin;
    element<T>* end;
    int size;
    //O(i) - i - индекс элемента
    element<T>* Move(int ind) {
        element<T>* it = begin;
        for (int i = 0; i < ind; ++i) {
            it = it->next;
        }
        return it;
    }
    //O(1)
    bool IsCorrectIndex(int i) {
        return (i <= size) && (i >= 0);
    }

public:
    list() {
        begin = nullptr;
        end = nullptr;
        size = 0;
    }

    list(const list& lst) {
        begin = lst.begin;
        end = lst.end;
        size = lst.size;
    }
    //O(1 / )
    void addEnd(const T& data) {
        auto elem = new element<T>();
        elem->data = data;
        if (!size) {
            elem->prev = nullptr;
            elem->next = nullptr;
            begin = end = elem;
        }
        else {
            elem->prev = end;
            elem->next = nullptr;
            end->next = elem;
            end = elem;
        }
        size++;
    }
    //O(1 / )
    void addBegin(const T& data) {
        auto elem = new element<T>();
        elem->data = data;
        if (!size) {
            elem->prev = nullptr;
            elem->next = nullptr;
            begin = end = elem;
        }
        else {
            elem->prev = nullptr;
            elem->next = begin;
            begin->prev = elem;
            begin = elem;
        }
        size++;
    }
    //худший - O(n)
    void insert(const T& data, int ind) {
        if (!IsCorrectIndex(ind))
            return;

        if (ind == size) {//O(1 * t)
            addEnd(data);
            return;
        }
        else if (ind == 0) {//O(1 * t)
            addBegin(data);
            return;
        }
        else { //O(n)
            auto elem = new element<T>();
            elem->data = data;
            element<T>* elemPrev = Move(ind - 1);
            element<T>* elemNext = Move(ind);
            elem->prev = elemPrev;
            elem->next = elemNext;
            elemPrev->next = elem;
            elemNext->prev = elem;
            size++;
        }
    }
    //O(i)
    T& getElement(int ind) {
        element<T>* elem = begin;
        for (int i = 0; i < ind; ++i) {//O(n)
            elem = elem->next;
        }
        return elem->data;
    }
    //O(n^2)
    void print(const std::string& message) {
        std::cout << message;
        for (int i = 0; i < size; ++i) {// O(n)
            std::cout << getElement(i) << " ";
        }
    }

    void print() { //O(n)
        for (int i = 0; i < size; ++i) {
            std::cout << getElement(i) << " ";
        }
    }

    int count() const {
        return size;
    }
};

class table {
private:
    list<list<char>>** base;
    size_t _size;
    size_t _capacity;
    // O(l) - l - длина строки
    size_t hash(const std::string& str) {
        size_t ind = 0;
        for (const auto& ch : str) {
            ind += ch;
        }
        ind %= 32;
        return ind;
    }
    class iterator {
    private:
        list<list<char>>** ptr;
    public:
        iterator(list<list<char>>** ptr) : ptr(ptr) {}
        iterator& operator++() {
            ptr++;
            return *this;
        }
        iterator& operator--() {
            ptr--;
            return *this;
        }
        bool operator==(const iterator& other) {
            return ptr == other.ptr;
        }
        bool operator!=(const iterator& other) {
            return ptr != other.ptr;
        }
        list<list<char>>& operator*() {
            return **ptr;
        }
        list<list<char>>* get() {
            return *ptr;
        }
    };
public:
    table() {
        base = new list<list<char>>*[32] { nullptr };
        _capacity = 0;
        _size = 0;
    }
    //O(l) - l - длина строки
    void insert(const std::string& str) {
        size_t ind = hash(str);
        if (!base[ind]) {
            base[ind] = new list<list<char>>();
        }
        list<char> lst;
        if (ind & 1) {
            for (const auto& ch : str) {//O(n)
                lst.addEnd(ch * 2);
            }
        }
        else {
            for (auto it = str.rbegin(); it != str.rend(); ++it) {//O(n)
                lst.addEnd(*it);
            }
        }
        base[ind]->addEnd(*(new list<char>(lst)));
    }
    iterator begin() { //O(1)
        return { base };
    }

    iterator end() {  //O(1)
        return { base + 32 };
    }
};

int main() {
    std::string str;
    std::cin >> str;
    table t;
    t.insert(str);
    //O(n * m) - n - количество элементов таблицы, m - количество 
    for (auto it = t.begin(); it != t.end(); ++it) {
        if (it.get()) {
            for (int i = 0; i < it.get()->count() && i < (*it).getElement(i).count(); ++i) {
                (*it).getElement(i).print();
                std::cout << "\n";
            }
        }
    }
}
