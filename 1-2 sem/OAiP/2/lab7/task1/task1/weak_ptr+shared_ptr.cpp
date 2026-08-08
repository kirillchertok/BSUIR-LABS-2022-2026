#include <iostream>
template<typename T>
class shared_ptr
{
    template<typename U>
    friend class weak_ptr;
private:
    T* ptr;
    size_t* count;
public:
    shared_ptr()
    {
        ptr = nullptr;
        count = nullptr;
    }
    shared_ptr(const shared_ptr& other)
    {
        ptr = other.ptr;
        count = other.count;
        if(other.ptr != nullptr)
        {
            (*count)++;
        }
    }
    shared_ptr(shared_ptr&& other)
    {
        ptr = other.ptr;
        count = other.count;
        other.ptr = nullptr;
        other.count = nullptr;
    }
    shared_ptr(T* ptr , size_t* count)
    {
        this->ptr = ptr;
        this->count = count;
    }
    ~shared_ptr()
    {
        if(*count > 0)
        {
            (*count)--;
            return;
        }
        delete ptr;
        delete count;
    }
    shared_ptr(T* otherptr)
    {
        ptr = otherptr;
        count = new size_t(1);
    }
    shared_ptr(std::nullptr_t other)
    {
        ptr = other;
        count = nullptr;
    }
    bool operator==(const shared_ptr& other)
    {
        return ptr == other.ptr;
    }
    bool operator!=(const shared_ptr& other)
    {
        return ptr != other.ptr;
    }
    bool operator!()
    {
        return !ptr;
    }
    void clean()
    {
        if(!count || !ptr)
        {
            return;
        }
        if(--(*count) == 0)
        {
            delete ptr;
            ptr = nullptr;
            delete count;
            count = nullptr;
        }
    }
    T& operator*()
    {
        return *ptr;
    }
    T* operator->()
    {
        return ptr;
    }
    shared_ptr& operator=(const shared_ptr& other)
    {
        if(this != other)
        {
            ptr = other.ptr;
            count = other.count;
            if(other.ptr != nullptr)
            {
                *count++;
            }
        }
    }
    shared_ptr& operator=(shared_ptr&& other)
    {
        this->clean();
        ptr = other.ptr;
        count = other.count;
        other.ptr = nullptr;
        other.count = nullptr;
    }
    explicit operator bool() const noexcept
    {
        if(ptr == nullptr)
        {
            return false;
        }
        else
        {
            return true;
        }
    }
    T* get()
    {
        return ptr;
    }
    size_t use_count()
    {
        return *count;
    }
    bool owner_before(const shared_ptr& other)
    {
        if(ptr < other.ptr)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    void resert(const shared_ptr& other)
    {
        if(this != other)
        {
            ptr = other.ptr;
            count = other.count;
            if(other.ptr != nullptr)
            {
                *count++;
            }
        }
    }
    void resert(shared_ptr&& other)
    {
        ptr = other.ptr;
        count = other.count;
        other.ptr = nullptr;
        other.count = nullptr;
    }
    void swap(shared_ptr& other)
    {
        auto ptrtmp = other.ptr;
        auto counttmp = other.count;
        other.ptr = ptr;
        other.count = count;
        ptr = ptrtmp;
        count  = counttmp;
        ptrtmp = nullptr;
        counttmp = nullptr;
    }
    bool unique()
    {
        if(*count == 1 /* \\ *count == 0 ?*/)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    template <typename... Args>
    shared_ptr<T>& make_shared(Args&&...args)
    {
        return shared_ptr<T>(new T(std::forward<Args>(args)...));
    }
};

template<typename T>
class weak_ptr
{
    template <typename U>
    friend class shared_ptr;
private:
    T* ptr;
    size_t* count;
public:
    weak_ptr()
    {
        ptr = nullptr;
        count = nullptr;
    }
    weak_ptr(const weak_ptr& other)
    {
        ptr = other.ptr;
        count = other.count;
    }
    weak_ptr(const shared_ptr<T>& other)
    {
        ptr = other.ptr;
        count = other.count;
    }
    weak_ptr& operator=(const weak_ptr& other)
    {
        if(this != &other)
        {
            ptr = other.ptr;
            count = other.count;
        }
    }
    weak_ptr& operator=(const shared_ptr<T>& other)
    {
        if((*count))
        {
            (*count)--;
        }
        else
        {
            delete ptr;
            ptr = nullptr;
            delete count;
            count = nullptr;
        }
        ptr = other.ptr;
        count = other.count;
    }
    bool expired()
    {
        return (*count) > 0;
    }
    shared_ptr<T> lock()
    {
        if(ptr && count && (*count) > 0)
        {
            ++(*count);
            return shared_ptr<T>(ptr,count);
        }
        else
        {
            return shared_ptr<T>(nullptr,nullptr);
        }
    }
};

template <typename T,typename... Args>
shared_ptr<T>& make_shared(Args&&...args)
{
    return shared_ptr<T>(new T(std::forward<Args>(args)...));
}








































