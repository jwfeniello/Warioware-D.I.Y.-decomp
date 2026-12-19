/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StringReplaceRange main_020b1ab8_usa_StringReplaceRange
#define memmove target_020a8c64
#define gStringTerminators target_020c85ac
#define memcpy target_020a8c44
#define str_basic_string_out_of_range target_020c86a8
#define str_basic_string_length_error target_020c86fc
#define gLogicErrorVtable target_020c8640
#define gOutOfRangeVtable target_020c8618
#define gLengthErrorVtable target_020c862c
#define str_std_exception_std_logic_error_std_out_of_range target_020c86c4
#define str_std_exception_std_logic_error_std_length_error target_020c8670
#define DestructOutOfRange target_020b1f40
#define DestructLengthError target_020b1f08
#define strlen target_020ab40c
#define OperatorNewArray target_0200285c
#define ConstructSharedCharArray target_020b1764
#define strcpy target_020ab428
#define ThrowException target_020b67e8
#define OperatorNew target_02002840
#define OperatorDelete_02002878 target_02002878
#define StringReplaceAll target_020b1e64
#define StringDestruct target_020b18b4
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern "C" {
extern char str_basic_string_out_of_range[];
extern char str_basic_string_length_error[];
extern u8 gLogicErrorVtable[];
extern u8 gOutOfRangeVtable[];
extern u8 gLengthErrorVtable[];
extern u8 str_std_exception_std_logic_error_std_out_of_range[]; /* names for throw */
extern u8 str_std_exception_std_logic_error_std_length_error[];
extern u8 gStringTerminators[];    /* zeros */
void DestructOutOfRange(void);
void DestructLengthError(void);
u32 strlen(const char *text);
void *OperatorNewArray(u32 size);
void ConstructSharedCharArray(void *shared, void *array, u32 deleter);
void strcpy(char *destination, const char *source);
void ThrowException(void *type, void *object, void *destructor);
void *OperatorNew(u32 size);
void memcpy(void *destination, const void *source, u32 size);
void memmove(void *destination, const void *source, u32 size);
void OperatorDelete_02002878(void *memory);
void StringReplaceAll(void *string, const char *first, const char *last);
void StringDestruct(void *string);
}

/* std::logic_error and the classes made from it */
struct LogicError {
    void *vtable;
    char *text[2];                 /* a shared_ptr<char> */
};

#define THROW_ERROR(message, errorVtable, type, destructor) \
    do { \
        LogicError error; \
        error.vtable = gLogicErrorVtable; \
        u32 length = strlen(message); \
        void *text = OperatorNewArray(length + 1); \
        ConstructSharedCharArray(error.text, text, 0); \
        strcpy(error.text[0], message); \
        error.vtable = errorVtable; \
        ThrowException(type, &error, (void *)destructor); \
    } while (0)

/* basic_string<char> is three words. A long string: capacity << 1 | 1, size,
 * address of the text. A short one: size << 1 in the first byte, then up to 10
 * characters and a 0. */
#define SHORT_CAPACITY 11
#define STRING_MAX 0x7FFFFFFE
#define IS_LONG 1

/* basic_string<char>::replace: puts [first, last) in the place of `count`
 * characters at `position`. assign, append, insert and erase all end here. */
extern "C" u32 *StringReplaceRange(u32 *self, u32 position, u32 count, const char *first, const char *last) {
    int isLong = (self[0] & IS_LONG) != 0;
    u32 capacity, size;
    char *data;
    if (!isLong) {
        capacity = SHORT_CAPACITY;
        data = (char *)self + 1;
        size = (*(u8 *)self) >> 1;
    } else {
        capacity = self[0] >> 1;
        size = self[1];
        data = (char *)self[2];
    }
    if (position > size)
        THROW_ERROR(str_basic_string_out_of_range, gOutOfRangeVtable,
                    str_std_exception_std_logic_error_std_out_of_range, DestructOutOfRange);
    u32 removed = size - position;
    if (!(removed < count))
        removed = count;
    u32 added = last - first;
    if (added > STRING_MAX || size - removed > STRING_MAX - added)
        THROW_ERROR(str_basic_string_length_error, gLengthErrorVtable,
                    str_std_exception_std_logic_error_std_length_error, DestructLengthError);
    u32 newSize = added + (size - removed);
    u32 tail = size - (position + removed);
    if (newSize >= capacity) {
        /* a new, larger text */
        u32 newCapacity = (capacity + 0xf) & ~0xfu;
        u32 needed = newSize + 1;
        while (newCapacity < needed)
            newCapacity = (newCapacity * 2 + 0xf) & ~0xfu;
        char *newData = (char *)OperatorNew(newCapacity);
        if (position != 0)
            memcpy(newData, data, position);
        memmove(newData + position, first, last - first);
        if (tail != 0)
            memcpy(newData + position + added, data + position + removed, tail);
        newData[newSize] = gStringTerminators[1];
        if (isLong)
            OperatorDelete_02002878(data);
        else
            self[0] = (self[0] & ~1u) | IS_LONG;
        self[2] = (u32)newData;
        self[1] = newSize;
        self[0] = (self[0] & 1) | (newCapacity << 1);
    } else {
        /* In place. New characters that come from this string's own tail are
         * copied to another string before the tail moves. */
        u32 copy[3];
        for (u32 i = 0; i < 3; i++)
            copy[i] = 0;
        if (tail != 0 && data + position + added < last && last <= data + size) {
            StringReplaceAll(copy, first, last);
            if ((copy[0] & IS_LONG) == 0)
                first = (char *)copy + 1;
            else
                first = (char *)copy[2];
        }
        if (tail != 0)
            memmove(data + position + added, data + position + removed, tail);
        memmove(data + position, first, added);
        data[newSize] = gStringTerminators[0];
        if (isLong) {
            self[1] = newSize;
        } else {
            u8 *sizeByte = (u8 *)self;
            *sizeByte = (*sizeByte & 1) | (u8)((newSize & 0x7f) << 1);
        }
        StringDestruct(copy);
    }
    return self;
}
