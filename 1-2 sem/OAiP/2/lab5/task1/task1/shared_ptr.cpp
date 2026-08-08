#include <iostream>
template<typename T>
class shared_ptr
{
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
            *count++;
        }
    }
    shared_ptr(shared_ptr&& other)
    {
        ptr = other.ptr;
        count = other.count;
        other.ptr = nullptr;
        other.count = nullptr;
    }
    ~shared_ptr()
    {
        if(*count > 0)
        {
            *count--;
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
    T& operator*()
    {
        return *ptr;
    }
    T* operator->()
    {
        return ptr;
    }
    bool operator==( shared_ptr other)
    {
        return other.ptr == this->ptr;
    }
    bool operator!=(const shared_ptr& other)
    {
        return other.ptr != this->ptr;
    }
    shared_ptr& operator=(const shared_ptr& other)
    {
        ptr = other.ptr;
        count = other.count;
        if(other.ptr != nullptr)
        {
            *count++;
        }
        return *this;
    }
    void _clean()
    {
            if (count == nullptr) {
                return;
            }
            if (--(*count) == 0) {
                delete ptr;
                delete count;
            }
        }
    shared_ptr& operator=(shared_ptr&& other)
    {
        //~shared_ptr();
        ptr = other.ptr;
        count = other.count;
        other.ptr = nullptr;
        other.count = nullptr;
        return *this;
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
    shared_ptr<T> make_shared(Args&&...args)
    {
        auto ptrtmp = new T(std::forward<Args>(args)...);
        return shared_ptr<T>(ptrtmp);
    }
};





























