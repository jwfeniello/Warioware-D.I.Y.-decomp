/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StringReserve main_020b18dc_usa_StringReserve
#define str_basic_string_reserve_length_error target_020c864c
#define gLogicErrorVtable target_020c8640
#define gLengthErrorVtable target_020c862c
#define str_std_exception_std_logic_error_std_length_error target_020c8670
#define DestructLengthError target_020b1f08
#define strlen target_020ab40c
#define OperatorNewArray target_0200285c
#define ConstructSharedCharArray target_020b1764
#define strcpy target_020ab428
#define ThrowException target_020b67e8
#define OperatorNew target_02002840
#define memmove target_020a8c64
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern "C" {
extern char str_basic_string_reserve_length_error[];
extern u8 gLogicErrorVtable[];
extern u8 gLengthErrorVtable[];
extern u8 str_std_exception_std_logic_error_std_length_error[]; /* its name for throw */
void DestructLengthError(void);
u32 strlen(const char *text);
void *OperatorNewArray(u32 size);
void ConstructSharedCharArray(void *shared, void *array, u32 deleter);
void strcpy(char *destination, const char *source);
void ThrowException(void *type, void *object, void *destructor);
void *OperatorNew(u32 size);
void memmove(void *destination, const void *source, u32 size);
void OperatorDelete_02002878(void *memory);
}

/* std::length_error */
struct LengthError {
    void *vtable;
    char *text[2];                 /* a shared_ptr<char> */
};

/* basic_string<char> is three words. A long string: capacity << 1 | 1, size,
 * address of the text. A short one: size << 1 in the first byte, then up to 10
 * characters and a 0. */
#define SHORT_CAPACITY 11
#define STRING_MAX 0x7FFFFFFE
#define IS_LONG 1

/* basic_string<char>::reserve: makes room for `capacity` characters, or less
 * room than there was, but never less than the text needs. */
extern "C" void StringReserve(u32 *self, u32 capacity) {
    if (capacity > STRING_MAX) {
        LengthError error;
        error.vtable = gLogicErrorVtable;
        u32 length = strlen(str_basic_string_reserve_length_error);
        void *text = OperatorNewArray(length + 1);
        ConstructSharedCharArray(error.text, text, 0);
        strcpy(error.text[0], str_basic_string_reserve_length_error);
        error.vtable = gLengthErrorVtable;
        ThrowException(str_std_exception_std_logic_error_std_length_error, &error, (void *)DestructLengthError);
    }
    int isLong = (self[0] & IS_LONG) != 0;
    u32 size, oldCapacity;
    if (isLong) {
        oldCapacity = self[0] >> 1;
        size = self[1];
    } else {
        oldCapacity = SHORT_CAPACITY;
        size = (*(u8 *)self) >> 1;
    }
    if (capacity < size)
        capacity = size;
    if (capacity + 1 <= SHORT_CAPACITY)
        capacity = SHORT_CAPACITY;
    else
        capacity = (capacity + 0x10) & ~0xfu;
    if (capacity == oldCapacity)
        return;
    char *text;
    char *oldText;
    int becomesLong;
    if (capacity == SHORT_CAPACITY) {
        text = (char *)self + 1;
        oldText = (char *)self[2];
        becomesLong = 0;
    } else {
        text = (char *)OperatorNew(capacity);
        oldText = isLong ? (char *)self[2] : (char *)self + 1;
        becomesLong = 1;
    }
    memmove(text, oldText, size);
    text[size] = 0;
    if (isLong)
        OperatorDelete_02002878(oldText);
    self[0] = (self[0] & ~1u) | (becomesLong & 1);
    if (!becomesLong) {
        u8 *sizeByte = (u8 *)self;
        *sizeByte = (*sizeByte & 1) | (u8)((size & 0x7f) << 1);
    } else {
        self[1] = size;
        self[2] = (u32)text;
        self[0] = (self[0] & 1) | (capacity << 1);
    }
}
