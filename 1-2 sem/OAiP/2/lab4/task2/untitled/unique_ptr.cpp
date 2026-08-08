#include <utility>
#include <memory>
template<typename T, typename Deleter = std::default_delete<T>>
class unique_ptr
{
private:
    T* ptr;
public:
    unique_ptr()
    {
        ptr = nullptr;
    }
    unique_ptr(T* other)
    {
        ptr = other;
    }
    ~unique_ptr()
    {
        delete ptr;
    }
    unique_ptr(const unique_ptr& other) = delete;
    unique_ptr& operator=(const unique_ptr& other) = delete;
    unique_ptr(unique_ptr&& other)
    {
        ptr = other.ptr;
        other.ptr = nullptr;
    }
    unique_ptr& operator=(unique_ptr&& other)
    {
        ~unique_ptr();
        ptr = other.ptr;
        other.ptr = nullptr;
    }
    T& operator*()
    {
        return *ptr;
    }
    T* operator->()
    {
        return ptr;
    }
    T* get()
    {
        return ptr;
    }
    template <typename...Args>
    unique_ptr<T>& make_unique(Args&&...args)
    {
        return unique_ptr<T>(new T(std::forward<Args>(args)...));
    }
    T* release()
    {
        auto ptrtmp = ptr;
        ptr = nullptr;
        return ptrtmp;
    }
    Deleter& get_deleter()
    {
        return std::default_delete<T>();
    }
};
