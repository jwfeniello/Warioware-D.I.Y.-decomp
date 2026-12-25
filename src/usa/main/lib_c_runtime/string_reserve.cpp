#include "wwdiy/msl/basic_string.h"

/* basic_string<char>::reserve: makes room for `capacity` characters, or less
 * room than there was, but never less than the text needs. */
extern "C" void StringReserve(String *self, u32 capacity) {
    if (capacity > STRING_MAX)
        throw std::length_error("basic_string::reserve length_error");
    bool isLong = self->IsLong();
    u32 oldCapacity, size;
    if (isLong) {
        oldCapacity = self->l.capacity;
        size = self->l.size;
    } else {
        oldCapacity = String::SHORT_CAPACITY;
        size = self->s.size;
    }
    if (capacity < size)
        capacity = size;
    if (capacity + 1 <= String::SHORT_CAPACITY)
        capacity = String::SHORT_CAPACITY;
    else
        capacity = STRING_STEP(capacity + 1);
    if (capacity == oldCapacity)
        return;
    char *text;
    char *oldText;
    bool becomesLong;
    if (capacity == String::SHORT_CAPACITY) {
        text = self->s.text;
        oldText = self->l.text;
        becomesLong = false;
    } else {
        if (capacity > oldCapacity) {
            text = (char *)OperatorNew(capacity);
        } else {
            /* Less memory is only a wish: without it the text stays. */
            try {
                text = (char *)OperatorNew(capacity);
            } catch (...) {
                return;
            }
        }
        oldText = isLong ? self->l.text : self->s.text;
        becomesLong = true;
    }
    memmove(text, oldText, size);
    text[size] = 0;
    if (isLong)
        OperatorDelete_02002878(oldText);
    self->l.isLong = becomesLong;
    if (!becomesLong) {
        self->s.size = size;
    } else {
        self->l.size = size;
        self->l.text = text;
        self->l.capacity = capacity;
    }
}
