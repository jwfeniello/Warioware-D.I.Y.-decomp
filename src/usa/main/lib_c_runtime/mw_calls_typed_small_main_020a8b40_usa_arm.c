/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define rewind main_020a8b40_usa_call
#define memset main_020a8cb0_usa_call
#define __FileWrite main_020aae6c_usa_call
#define __StringWrite main_020aae98_usa_call
#define srand main_020ab248_usa
#define wcslen main_020ad12c_usa_body
#define DoNothing_020b1760 main_020b1760_usa_call
#define DeleteSharedCount main_020b17e4_usa_call
#define DestructSharedCount main_020b17f8_usa_call
#define GetSharedCharArrayDeleter main_020b17fc_usa_call
#define DestructOwnedCharArray main_020b1874_usa_call
#define DeleteSharedCharArrayCount main_020b1894_usa_call
#define DestructSharedCharArrayCount main_020b18a8_usa_call
#define GetLogicErrorText main_020b18ac_usa_call
#define DestructLogicError main_020b1ed0_usa_call
#define DeleteLogicError main_020b1ee8_usa_call
#define DestructLengthError main_020b1f08_usa_call
#define DeleteLengthError main_020b1f20_usa_call
#define DestructOutOfRange main_020b1f40_usa_call
#define DeleteOutOfRange main_020b1f58_usa_call
#define DestructSharedCharArray target_020b1834
#define OperatorDelete_02002878 target_02002878
#define OperatorDeleteArray target_02002884
#define fwrite target_020a8200
#define fseek target_020a8a14
#define memcpy target_020a8c44
#define __fill_mem target_020a8d5c
#define IsTypeInfoEqual target_020b6080
#define gRandSeed target_020c8370
#define gTypeInfoDefaultDeleteCharArray target_020c84c0
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern void OperatorDelete_02002878(void *memory);
extern void OperatorDeleteArray(void *memory);
extern u32 fwrite(const void *data, u32 size, u32 count, StdioFile *file);
extern int fseek(StdioFile *file, int offset, int origin);
extern void *memcpy(void *destination, const void *source, u32 size);
extern void __fill_mem(void *destination, int value, u32 size);
extern void DestructSharedCharArray(void *text);
extern BOOL IsTypeInfoEqual(const void *first, const void *second);

/* ---- C runtime ---- */

/* Back to the start of a file, with its error forgotten. */
void rewind(StdioFile *file) {
    file->state.error = FALSE;
    fseek(file, 0, 0);
    file->state.error = FALSE;
}

void *memset(void *destination, int value, u32 size) {
    __fill_mem(destination, value, size);
    return destination;
}

/* Where printf puts its text: a file. Returns NULL when it took less. */
StdioFile *__FileWrite(StdioFile *file, const char *text, u32 length) {
    StdioFile *result = file;

    if (length != fwrite(text, 1, length, file)) {
        return NULL;
    }
    return result;
}

typedef struct StringTarget {
    char *text;                    /* 0x00 */
    u32 size;                      /* 0x04 */
    u32 used;                      /* 0x08 */
} StringTarget;

/* Where sprintf puts its text. What does not fit is left out. */
int __StringWrite(StringTarget *target, const char *text, u32 length) {
    u32 used = target->used;
    u32 size = target->size;
    char *start = target->text;

    if (used + length > size) {
        length = size - used;
    }
    memcpy(start + used, text, length);
    target->used += length;
    return TRUE;
}

extern u32 gRandSeed;

void srand(u32 seed) {
    gRandSeed = seed;
}

int wcslen(const u16 *text) {
    int length = -1;
    int character;

    do {
        character = *text++;
        length++;
    } while (character != 0);
    return length;
}

/* ---- C++ library ----
 * The text of std::logic_error is a reference counted array: a
 * tr1::shared_ptr<char> made from new char[]. The destructors with slot 0 of a
 * vtable return the object, those of slot 1 free it too. */

void DoNothing_020b1760(void) {
}

/* Destructors of the count alone, without the knowledge of what it counts. */

void *DeleteSharedCount(void *count) {
    OperatorDelete_02002878(count);
    return count;
}

void DestructSharedCount(void) {
}

typedef struct SharedCharArrayCount {
    void *vtable;                  /* 0x00 */
    int uses;                      /* 0x04 */
    int weakUses;                  /* 0x08 */
    char *array;                   /* 0x0C, with the empty deleter in its place */
} SharedCharArrayCount;

extern u8 gTypeInfoDefaultDeleteCharArray[];

/* The deleter, if the caller asks for it by the right type. */
void *GetSharedCharArrayDeleter(SharedCharArrayCount *count, const void *type) {
    if (IsTypeInfoEqual(type, gTypeInfoDefaultDeleteCharArray)) {
        return &count->array;
    }
    return NULL;
}

/* Frees an array that nobody took over. */
void *DestructOwnedCharArray(char **array) {
    if (*array != NULL) {
        OperatorDeleteArray(*array);
    }
    return array;
}

void *DeleteSharedCharArrayCount(void *count) {
    OperatorDelete_02002878(count);
    return count;
}

void DestructSharedCharArrayCount(void) {
}

typedef struct LogicError {
    void *vtable;                  /* 0x00 */
    char *text;                    /* 0x04 */
    SharedCharArrayCount *count;   /* 0x08 */
} LogicError;

/* what() */
char *GetLogicErrorText(LogicError *error) {
    return error->text;
}

/* std::logic_error, std::length_error and std::out_of_range. */

LogicError *DestructLogicError(LogicError *error) {
    DestructSharedCharArray(&error->text);
    return error;
}

LogicError *DeleteLogicError(LogicError *error) {
    DestructSharedCharArray(&error->text);
    OperatorDelete_02002878(error);
    return error;
}

LogicError *DestructLengthError(LogicError *error) {
    DestructSharedCharArray(&error->text);
    return error;
}

LogicError *DeleteLengthError(LogicError *error) {
    DestructSharedCharArray(&error->text);
    OperatorDelete_02002878(error);
    return error;
}

LogicError *DestructOutOfRange(LogicError *error) {
    DestructSharedCharArray(&error->text);
    return error;
}

LogicError *DeleteOutOfRange(LogicError *error) {
    DestructSharedCharArray(&error->text);
    OperatorDelete_02002878(error);
    return error;
}
