#ifndef STRLIB_H
#define STRLIB_H

#include "strlib_global.h"
#include <iostream>
#include "iterator.cpp"
#include "shared_ptr.cpp"
#include "unique_ptr.cpp"
class STRLIB_EXPORT String : iterator<char> , const_iterator<char> ,reverse_iterator<char>
{
private:
    char* str;
    size_t _size;
    size_t _capacity;
public:
    String()
    {
        str = new char[1];
        _size = 0;
        _capacity = 1;
    }
    String(char* other)
    {
        str = other;
    }
    String(const String& other)
    {
        if(this != &other)
        {
            delete str;
            str = new char[other._capacity];
            for(size_t i = 0 ;i < other._size ; i++)
            {
            new (str + i) char(other.str[i]);
            }
            _size = other._size;
            _capacity = other._capacity;
        }
    }
    String& operator=(const String& other)
    {
        if(this != &other)
        {
            delete str;
            str = new char[other._capacity];
            for(size_t i = 0 ;i < other._size ; i++)
            {
            new (str + i) char(other.str[i]);
            }
            _size = other._size;
            _capacity = other._capacity;
        }
        return *this;
    }
    String(String&& other)
    {
        if(this != &other)
        {
            delete str;
            str = other.str;
            _size = other._size;
            _capacity = other._capacity;
            other._capacity =0;
            other._size = 0;
            other.str = nullptr;
        }
    }
    String& operator=(String&& other)
    {
        if(this != &other)
        {
            delete str;
            str = other.str;
            _size = other._size;
            _capacity = other._capacity;
            other._capacity =0;
            other._size = 0;
            other.str = nullptr;
        }
        return *this;
    }
    ~String()
    {
        delete str;
        _size = 0;
        _capacity = 1;
    }
    String& operator+=(const String& other)
    {
        char* newarr = new char[_size + other._size];
        for(size_t i = 0 ; i < _size ; i++)
        {
            new (newarr + i) char(str[i]);
        }
        for(size_t i = _size ; i < other._size ; i++)
        {
            new (newarr + i) char(other.str[i]);
        }
        str = newarr;
        _size += other._size;
        return *this;
    }
    /*String operator+=(String& other){
            while(_capacity <= _size + other._size){
                reserve(2 * _capacity);
            }
            for(size_t i = _size; i < _size + other._size; ++i){
                new (str + i) char(other[i - _size]);
            }
            return str;
        }*/
    String& operator+(char elem)
    {
        push_back(elem);
        return *this;
    }
    size_t size()
    {
        return _size;
    }
    size_t capacity()
    {
        return _capacity;
    }
    void clear()
    {
        delete str;
        _size = 0;
        _capacity = 1;
    }
    void reserve(size_t n)
    {
        if(n <= _capacity)
        {
            return;
        }
        else
        {
            char * newarr = new char[n];
            for(size_t i = 0 ; i < _size; i++)
            {
                new (newarr + i) char(str[i]);
            }
            //delete str;
            str = newarr;
            _capacity = n;
        }
    }
    void resize(size_t n, const char& value = char())
    {
        if(n > _size)
        {
            reserve(2 * _capacity);
            for(size_t i = _size; i < n ; i++)
            {
                new(str + i) char(value);
            }
            _size = n;
        }
    }
    void push_back(const char& value)
    {
        if(_size >= _capacity)
        {
            reserve(2 * _capacity);
        }
        new(str + _size) char(value);
        _size++;
    }
    void pop_back()
    {
        _size--;
    }
    iterator<char> begin()
    {
        return iterator<char>(str);
    }
    iterator<char> end()
    {
        return iterator<char>(str + _size);
    }
    const_iterator<char> cdegin()
    {
        return const_iterator<char>(str);
    }
    const_iterator<char> cend()
    {
        return const_iterator<char>(str + _size);
    }
    reverse_iterator<char> rdegin()
    {
        return reverse_iterator<char>(str + _size - 1);
    }
    reverse_iterator<char> rend()
    {
        return reverse_iterator<char>(str - 1);
    }
    void erase(iterator<char> it)
    {
        char* newarr = new char[_size - 1];
        size_t index = 0;
        iterator<char> i = begin();
        while(i != it)
        {
            index++;
            ++i;
        }
        for(size_t i = 0; i < index - 1; ++i)
        {
            new (newarr + i) char(str[i]);
        }
        for(size_t i = index; i < _size; ++i)
        {
            new (newarr + i - 1) char(str[i]);
        }
        //delete str;
        str = newarr;
        _size--;
    }
    void erase(iterator<char> start , size_t count)
    {
        for(size_t i = 0 ; i < count ; i++)
        {
            erase(start);
            ++start;
        }
    }
    void insert(iterator<char> ind , const char& value)
    {
        if(_size == _capacity)
        {
            reserve(2 * _capacity);
        }
        size_t index = 0;
        for(iterator<char> i = begin() ; i != ind && index < _size ; ++i)
        {
            index++;
        }
        try {
            char * newarr = new char[_size + 1];
            for(size_t i = 0; i < index; i++)
            {
                new(newarr + i) char(str[i]);
            }
            new(newarr + index) char(value);
            for(size_t i = index + 1 ; i < _size + 1 ; i++)
            {
                new(newarr + i) char(str[i]);
            }
            //delete str;
            str = newarr;
            _size++;
        } catch (...) {
            throw;
        }
    }
    void insert(iterator<char> pos , const String& s)
    {
        for(size_t i = 0 ; i < s._size ; i++)
        {
            insert(pos,s.str[i]);
        }
    }
    /*template <typename... arg>
    void emplace_back(arg &&... args)
    {
        char inf(args...);
        push_back(inf);
    }*/
    char* data()
    {
        return str;
    }
    char& back()
    {
        return str[_size - 1];
    }
    char& front()
    {
        return str[0];
    }
    char operator [](size_t ind)
    {
        return str[ind];
    }
    String substr(iterator<char> start , size_t amount)
    {
        size_t indstart = 0;
        for(iterator<char> i = begin() ; i != start && indstart < _size ; ++i)
        {
            indstart++;
        }
        String newstr;
        for(size_t i = indstart ; i < indstart + amount ; i++)
        {
            newstr.push_back(str[i]);
        }
        return newstr;
    }
    void replace(iterator<char> start , size_t amount , const String& s)
    {
        erase(start,amount);
        insert(start,s);
    }
    void shrink_to_fit()
    {
        char* newarr = new char[_size];
        for(size_t i = 0 ; i < _size ; i++)
        {
            new(newarr + i) char(str[i]);
        }
        delete str;
        str = newarr;
        _capacity = _size;
    }
    size_t lenght()
    {
        return _size;
    }
    void swap(String& other)
    {
        size_t size = _size;
        size_t othersize = other.size();
        //char value = char();
        if(size > othersize)
        {
            other.resize(size);
            othersize = size;
        }
        if(othersize > size)
        {
            resize(othersize);
            size = othersize;
        }
        char inf1;
        char inf2;
        for(size_t i = 0 ; i < size ; i++)
        {
            inf1 = str[i];
            inf2 = other.str[i];
            new(str + i) char(inf2);
            new(other.str + i) char(inf1);
        }
    }
    void* memcpy(void* s1, const void* s2, size_t n)
    {
        char* _s1 = (char*) s1;
        const char* _s2 = (const char*) s2;
        for(size_t i = 0 ; i < n ;i++)
        {
            _s1[i] = _s2[i];
        }
        return _s1;
    }
    void* memmove(void* s1, const void* s2, size_t n)
    {
        char* _s1 = (char*) s1;
        const char* _s2 = (const char*) s2;
        if (_s1 <= _s2 || _s1 >= _s2 + n)
        {
            for(size_t i = 0 ; i < n ;i++)
            {
                _s1[i] = _s2[i];
            }
        }
        else
        {
            _s1 += n - 1;
            _s2 += n - 1;
            while(n--)
            {
                *_s1-- = *_s2--;
            }
        }
        return _s1;
    }
    char* strcpy(char* s1, const char* s2)
    {
        char* str = s1;
        while (*s2 != '\0')
        {
            *s1++ = *s2++;
        }
        return str;
    }
    char* strncpy(char* s1, const char* s2, size_t n)
    {
        char* str = s1;
        for(size_t i = 0 ; i < n ; i++)
        {
            *s1++ = *s2++;
        }
        return str;
    }
    /*char* strcat(const char* s1, const char* s2)
    {
        String* _s2 = (String*) s2;
        String* _s1 = (String*) s1;
        *_s1 += *_s2;
        char* ptr = (char*) _s1;
        return ptr;
    }*/
    char* strcat(char* s1 ,const char* s2)
    {
        char* str = s1;
        while (*s1 != '\0') {
            s1++;
        }
        do{
            *s1++ = *s2++;
        }while((*s1++ = *s2++) != '\0');
        return str;
    }
    char* strncat(char* s1, const char* s2, size_t n)
    {
        char* str = s1;
        while (*s1 != '\0') {
            s1++;
        }
        /*for(size_t i = 0 ; i < n; i++)
        {
            *s1++ = *s2++;
        }*/
        size_t i = 0;
        do{
            *s1++ = *s2++;
            i++;
        }while(i < n);
        return str;
    }
    int memcmp(const void* s1, const void* s2, size_t n)
    {
        if(n != 0)
        {
            int res = 0;
            char* _s1 = (char*) s1;
            char* _s2 = (char*) s2;
            while(n != 0)
            {
                if(*_s1++ != *_s2++)
                {
                    res = *--_s1 - *--_s2;
                    return res;
                }
            }
        }
        return 0;
    }
    int strcmp(const char* s1, const char* s2)
    {
        while(*s1 != '\0')
        {
            if(*s1 != *s2)
            {
                if(*s1 - *s2 > 0)
                {
                    return 1;
                }
                else if(*s2 - *s1 < 0)
                {
                    return -1;
                }
            }
            s1++;
            s2++;
        }
        return 0;
    }
    int strcoll(const char* s1, const char* s2)
    {
        while(*s1 != '\0')
        {
            if(*s1 != *s2)
            {
                if(*s1 - *s2 > 0)
                {
                    return 1;
                }
                else if(*s2 - *s1 < 0)
                {
                    return -1;
                }
            }
            s1++;
            s2++;
        }
        return 0;
    }
    int strncmp(const char* s1, const char* s2, size_t n)
    {
        for(size_t i = 0 ; i < n ; i++)
        {
            if(*s1 != *s2)
            {
                if(*s1 - *s2 > 0)
                {
                    return 1;
                }
                else if(*s2 - *s1 < 0)
                {
                    return -1;
                }
            }
            s1++;
            s2++;
        }
        return 0;
    }
    size_t* strxfrm(char* s1, const char* s2, size_t n)
    {
        char* str = s1;
        for(size_t i = 0 ; i < n ; i++)
        {
            *s1++ = *s2++;
        }
        size_t* ptr = (size_t*) str;
        return ptr;
    }
    char* strtok(char* s1, const char* s2)
    {
        for(size_t i = 0 ; s1[i] != '\0'; i++)
        {
            for(size_t j = 0 ; s2[j] !='\0'; j++)
            {
                if(s1[i] == s2[j])
                {
                    s1[i] = '\0';
                }
            }
        }
        return s1;
    }
    void* memset(void* s, int c, size_t n)
    {
        //int i = 0;
        unsigned char *p = (unsigned char*)s;
        while(n > 0)
        {
            *p = c;
            p++;
            n--;
        }
        return s;
    }
    const char* strerror(int errnum)
    {
        switch (errnum) {
            case 0:
                return "No child processes";
            case 1:
                return "Operation not permitted";
            case 2:
                return "No such file or directory";
            case 3:
                return "No such process";
            case 4:
                return "Interrupted function call";
            case 5:
                return "Input/output error";
            case 6:
                return "No such device or address";
            case 7:
                return "Arg list too long";
            case 8:
                return "Exec format error";
            case 9:
                return "Bad file descriptor";
            case 10:
                return "Resource temporarily";
            case 11:
                return "unavailable";
            case 12:
                return "Not enough space";
            case 13:
                return "Permission denied";
            case 14:
                return "Bad address";
            case 15:
                return "Unknown error";
            case 16:
                return "No error";
            case 17:
                return "File exists";
            case 18:
                return "Improper link";
            case 19:
                return "No such device";
            case 20:
                return "Not a directory";
            case 21:
                return "Is a directory";
            case 22:
                return "File too large";
            case 23:
                return "Too many open files in system";
            case 24:
                return "Too many open files";
            case 25:
                return "Inappropriate I/O control operation";
            case 26:
                return "Unknown error";
            case 27:
                return "File too large";
            case 28:
                return "No space left on device";
            case 29:
                return "Invalid seek";
            case 30:
                return "Read-only file system";
            case 31:
                return "Too many links";
            case 32:
                return "Broken pipe";
            case 33:
                return "Domain error";
            case 34:
                return "Result too large";
            case 35:
                return "Unknown error";
            case 36:
                return "Resource deadlock avoided";
            case 37:
                return "Unknown error";
            case 38:
                return "Filename too long";
            default:
                return strerror(errnum);
            }
    }
    size_t strlen(const char* s)
    {
        size_t count = 0;
        while(*s++ != '\0')
        {
            count++;
        }
        return count;
    }
};

#endif // STRLIB_H
