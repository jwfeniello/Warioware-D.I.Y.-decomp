/* std::string and the exceptions it throws, as the C++ library has them.
 * Shared by the library's functions for basic_string<char>. */
#ifndef WWDIY_MSL_BASIC_STRING_H
#define WWDIY_MSL_BASIC_STRING_H

#include "wwdiy/nitro_libs.h"

extern "C" {
u32 strlen(const char *text);
char *strcpy(char *to, const char *from);
void *OperatorNew(u32 size);
void OperatorDelete_02002878(void *memory);
void *memcpy(void *to, const void *from, u32 size);
void *memmove(void *to, const void *from, u32 size);
}

namespace std {

namespace detail {
template <class T> struct default_delete;
template <class T> struct default_delete<T[]> {}; /* deletes with delete[] */
}

namespace tr1 {
template <class T> class shared_ptr {
    T *pointer;
    void *count;
public:
    template <class U, class D> shared_ptr(U *pointer, D deleter);
    ~shared_ptr();
    T *get() const { return pointer; }
};
}

class exception {
public:
    exception() throw() {}
    virtual ~exception() throw();
    virtual const char *what() const throw();
};

/* The message of an exception; copies of the exception share it. */
class ErrorText {
    tr1::shared_ptr<char> text;
public:
    ErrorText(const char *message)
        : text(new char[strlen(message) + 1], detail::default_delete<char[]>()) {
        strcpy(text.get(), message);
    }
    ~ErrorText();
};

class logic_error : public exception {
    ErrorText text;
public:
    explicit logic_error(const char *message) : text(message) {}
    virtual ~logic_error() throw();
    virtual const char *what() const throw();
};

class length_error : public logic_error {
public:
    explicit length_error(const char *message) : logic_error(message) {}
    virtual ~length_error() throw();
};

class out_of_range : public logic_error {
public:
    explicit out_of_range(const char *message) : logic_error(message) {}
    virtual ~out_of_range() throw();
};

template <class T> inline const T &min(const T &a, const T &b) {
    return b < a ? b : a;
}

struct forward_iterator_tag {};

}

/* basic_string<char> is three words. Up to 10 characters and a 0 are in the
 * object itself, longer texts in their own memory. */
class String {
public:
    struct LongText {
        u32 isLong : 1;
        u32 capacity : 31;         /* with the closing 0 */
        u32 size;
        char *text;
    };
    struct ShortText {
        u8 isLong : 1;
        u8 size : 7;
        char text[11];
    };
    enum { SHORT_CAPACITY = 11, WORDS = 3 };

    union {
        LongText l;
        ShortText s;
        u32 words[WORDS];
    };

    bool IsLong() const { return l.isLong; }
    u32 Size() const { return !IsLong() ? s.size : l.size; }
};

#define STRING_MAX 0x7FFFFFFE
/* Memory comes in steps of 16 bytes. */
#define STRING_STEP(size) (((size) + 0xf) & ~0xfu)

/* The library's member functions. The `0` at the end is its way to leave these
 * templates out for numbers (assign(5, 'x')); nothing reads it. */
extern "C" {
String *StringReplaceRange(String *self, u32 position, u32 count, const char *first, const char *last,
                           std::forward_iterator_tag);
String *Thunk_StringReplaceRange(String *self, u32 position, u32 count, const char *first, const char *last, int = 0);
String *StringReplaceAll(String *self, const char *first, const char *last, int = 0);
String *StringDestruct(String *self);
}

#endif
