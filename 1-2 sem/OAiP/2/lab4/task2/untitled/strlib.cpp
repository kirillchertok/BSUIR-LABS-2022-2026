#include "strlib.h"

//
//  String::
//

String::String()
{
    str = new char[1];
    _size = 0;
    _capacity = 1;
}

String::~String()
{
    delete str;
    _size = 0;
    _capacity = 1;
}

String::String(const String& other) : iterator<char>(other), const_iterator<char>(other) ,reverse_iterator<char>(other)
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

String& String::operator=(const String& other)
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

String::String(String&& other)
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

String& String::operator=(String&& other)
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

String& String::operator+=(const String& other)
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

String& String::operator+(char elem)
{
    push_back(elem);
    return *this;
}

char String::operator[](size_t ind)
{
    return str[ind];
}

size_t String::size()
{
    return _size;
}

size_t String::capacity()
{
    return _capacity;
}

void String::clear()
{
    delete str;
    _size = 0;
    _capacity = 1;
}

void String::reserve(size_t n)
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

void String::resize(size_t n, const char& value = char())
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
void String::push_back(const char& value)
{
    if(_size >= _capacity)
    {
        reserve(2 * _capacity);
    }
    new(str + _size) char(value);
    _size++;
}
void String::pop_back()
{
    _size--;
}

iterator<char> String::begin()
{
    return iterator<char>(str);
}

iterator<char> String::end()
{
    return iterator<char>(str + _size);
}

const_iterator<char> String::cdegin()
{
    return const_iterator<char>(str);
}

const_iterator<char> String::cend()
{
    return const_iterator<char>(str + _size);
}

reverse_iterator<char> String::rdegin()
{
    return reverse_iterator<char>(str + _size - 1);
}

reverse_iterator<char> String::rend()
{
    return reverse_iterator<char>(str - 1);
}

void String::erase(iterator<char> it)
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

void String::erase(iterator<char> start , size_t count)
{
    for(size_t i = 0 ; i < count ; i++)
    {
        erase(start);
        ++start;
    }
}

void String::insert(iterator<char> ind , const char& value)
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

void String::insert(iterator<char> pos , const String& s)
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

char* String::data()
{
    return str;
}

char& String::back()
{
    return str[_size - 1];
}

char& String::front()
{
    return str[0];
}

String String::substr(iterator<char> start , size_t amount)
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

void String::replace(iterator<char> start , size_t amount , const String& s)
{
    erase(start,amount);
    insert(start,s);
}

void String::shrink_to_fit()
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

size_t String::lenght()
{
    return _size;
}

void String::swap(String& other)
{
    size_t size = _size;
    size_t othersize = other.size();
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

void* String::memcpy(void* s1, const void* s2, size_t n)
{
    char* _s1 = (char*) s1;
    const char* _s2 = (const char*) s2;
    for(size_t i = 0 ; i < n ;i++)
    {
        _s1[i] = _s2[i];
    }
    return _s1;
}

void* String::memmove(void* s1, const void* s2, size_t n)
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

char* String::strcpy(char* s1, const char* s2)
{
    char* str = s1;
    while (*s2 != '\0')
    {
        *s1++ = *s2++;
    }
    return str;
}

char* String::strncpy(char* s1, const char* s2, size_t n)
{
    char* str = s1;
    for(size_t i = 0 ; i < n ; i++)
    {
        *s1++ = *s2++;
    }
    return str;
}

char* String::strcat(char* s1 ,const char* s2)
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

char* String::strncat(char* s1, const char* s2, size_t n)
{
    char* str = s1;
    while (*s1 != '\0') {
        s1++;
    }
    size_t i = 0;
    do{
        *s1++ = *s2++;
        i++;
    }while(i < n);
    return str;
}

int String::memcmp(const void* s1, const void* s2, size_t n)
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

int String::strcmp(const char* s1, const char* s2)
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

int String::strcoll(const char* s1, const char* s2)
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

int String::strncmp(const char* s1, const char* s2, size_t n)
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

size_t* String::strxfrm(char* s1, const char* s2, size_t n)
{
    char* str = s1;
    for(size_t i = 0 ; i < n ; i++)
    {
        *s1++ = *s2++;
    }
    size_t* ptr = (size_t*) str;
    return ptr;
}

char* String::strtok(char* s1, const char* s2)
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

/*void* memset(void* s, int c, size_t n)
{
    return;
}*/

/*char* strerror(int errnum)
{

}*/

size_t String::strlen(const char* s)
{
    size_t count = 0;
    while(*s++ != '\0')
    {
        count++;
    }
    return count;
}
