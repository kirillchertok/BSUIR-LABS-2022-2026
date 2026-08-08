#ifndef STRLIB_H
#define STRLIB_H
#include "iterator.h"
#include "strlib_global.h"

class STRLIB_EXPORT String : iterator<char> , const_iterator<char> ,reverse_iterator<char>
{
private:
    char* str;
    size_t _size;
    size_t _capacity;
public:
    String();
    ~String();
    String(char* other);
    String(const String& other);
    String& operator=(const String& other);
    String(String&& other);
    String& operator=(String&& other);
    String& operator+=(const String& other);
    String& operator+(char elem);
    char operator[](size_t ind);
    size_t size();
    size_t capacity();
    void clear();
    void reserve(size_t n);
    void resize(size_t n, const char&);
    void push_back(const char& value);
    void pop_back();
    iterator<char> begin();
    iterator<char> end();
    const_iterator<char> cdegin();
    const_iterator<char> cend();
    reverse_iterator<char> rdegin();
    reverse_iterator<char> rend();
    void erase(iterator<char> it);
    void erase(iterator<char> start , size_t count);
    void insert(iterator<char> ind , const char& value);
    void insert(iterator<char> pos , const String& s);
    char* data();
    char& back();
    char& front();
    String substr(iterator<char> start , size_t amount);
    void replace(iterator<char> start , size_t amount , const String& s);
    void shrink_to_fit();
    size_t lenght();
    void swap(String& other);
    // C functions
    void* memcpy(void* s1, const void* s2, size_t n);
    void* memmove(void* s1, const void* s2, size_t n);
    char* strcpy(char* s1, const char* s2);
    char* strncpy(char* s1, const char* s2, size_t n);
    char* strcat(char* s1 ,const char* s2);
    char* strncat(char* s1, const char* s2, size_t n);
    int memcmp(const void* s1, const void* s2, size_t n);
    int strcmp(const char* s1, const char* s2);
    int strcoll(const char* s1, const char* s2);
    int strncmp(const char* s1, const char* s2, size_t n);
    size_t* strxfrm(char* s1, const char* s2, size_t n);
    char* strtok(char* s1, const char* s2);
    //void* memset(void* s, int c, size_t n);
    //char* strerror(int errnum);
    size_t strlen(const char* s);
};

#endif // STRLIB_H
