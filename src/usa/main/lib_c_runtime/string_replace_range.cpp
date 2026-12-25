#include "wwdiy/msl/basic_string.h"

/* std::char_traits<char>::assign, for a closing 0. */
static inline void Assign(char &to, const char &from) {
    (u8 &)to = (const u8 &)from;
}

static inline void Terminate(char *text, u32 size) {
    Assign(text[size], char());
}

static inline char *Allocate(u32 size) {
    return (char *)OperatorNew(size);
}

/* std::copy for characters. */
static inline void Copy(const char *first, const char *last, char *to) {
    memmove(to, first, (u32)last - (u32)first);
}

/* A string of this function: empty at first, gone at the end of its block. */
struct Temporary : String {
    Temporary() { Clear(); }
    ~Temporary() { StringDestruct(this); }
    void Clear() {
        u32 *word = words;
        for (u32 i = 0; i < WORDS; ++i)
            word[i] = 0;
    }
};

/* basic_string<char>::replace: puts [first, last) in the place of `count`
 * characters at `position`. assign, append, insert and erase all end here. */
extern "C" String *StringReplaceRange(String *self, u32 position, u32 count, const char *first, const char *last,
                                      std::forward_iterator_tag) {
    bool isLong = self->IsLong();
    u32 capacity;
    char *data;
    u32 size;
    if (!isLong) {
        capacity = String::SHORT_CAPACITY;
        size = self->s.size;
        data = self->s.text;
    } else {
        capacity = self->l.capacity;
        size = self->l.size;
        data = self->l.text;
    }
    if (position > size)
        throw std::out_of_range("basic_string: out_of_range");
    u32 removed = std::min(count, size - position);
    u32 added = last - first;
    if (added > STRING_MAX || size - removed > STRING_MAX - added)
        throw std::length_error("basic_string: length_error");
    u32 newSize = added + (size - removed);
    u32 tail = size - (position + removed);
    if (newSize >= capacity) {
        /* a new, larger text */
        u32 newCapacity = STRING_STEP(capacity);
        while (newCapacity < newSize + 1)
            newCapacity = STRING_STEP(newCapacity * 2);
        char *newData = Allocate(newCapacity);
        if (position != 0)
            memcpy(newData, data, position);
        Copy(first, last, newData + position);
        if (tail != 0)
            memcpy(newData + position + added, data + position + removed, tail);
        Assign(newData[newSize], char());
        if (isLong)
            OperatorDelete_02002878(data);
        else
            self->l.isLong = true;
        self->l.text = newData;
        self->l.size = newSize;
        self->l.capacity = newCapacity;
    } else {
        /* In place. New characters that come from this string's own tail are
         * copied to another string before the tail moves. */
        Temporary copy;
        if (tail != 0 && data + position + added < last && last <= data + size) {
            StringReplaceAll(&copy, first, last);
            String *from = &copy;
            first = !copy.l.isLong ? from->s.text : from->l.text;
        }
        if (tail != 0)
            memmove(data + position + added, data + position + removed, tail);
        memmove(data + position, first, added);
        Terminate(data, newSize);
        if (isLong)
            self->l.size = newSize;
        else
            self->s.size = newSize;
    }
    return self;
}
