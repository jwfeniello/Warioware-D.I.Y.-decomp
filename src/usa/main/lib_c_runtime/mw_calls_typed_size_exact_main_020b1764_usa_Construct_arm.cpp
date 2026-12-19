/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructSharedCharArray main_020b1764_usa_Construct
#define gSharedCountVtable target_020c84ec
#define gSharedCharArrayCountVtable target_020c8504
#define OperatorNew target_02002840
#define DestructOwnedCharArray target_020b1874
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern "C" {
extern u8 gSharedCountVtable[];
extern u8 gSharedCharArrayCountVtable[];
void *OperatorNew(u32 size);
void DestructOwnedCharArray(void *owned);
}

/* tr1::shared_ptr<char> for an array, and what it shares. */
struct SharedCharArrayCount {
    u8 *vtable;                    /* 0x00 */
    int uses;                      /* 0x04 */
    int weakUses;                  /* 0x08 */
    char *array;                   /* 0x0C */
};
struct SharedCharArray {
    char *array;                   /* 0x00 */
    SharedCharArrayCount *count;   /* 0x04 */
};

/* Frees the array if the count cannot be made. */
struct OwnedCharArray {
    char *array;
    void *deleter;
};

/* Makes a shared_ptr of an array from new char[]. `deleter` is an empty object
 * whose address is taken; the variable arguments put it on the stack as the
 * original parameter was. */
extern "C" SharedCharArray *ConstructSharedCharArray(SharedCharArray *self, char *array, u32 deleter, ...) {
    self->array = array;
    OwnedCharArray owned;
    owned.array = array;
    owned.deleter = &deleter;
    SharedCharArrayCount *count = (SharedCharArrayCount *)OperatorNew(sizeof(SharedCharArrayCount));
    if (count != 0) {
        count->vtable = gSharedCountVtable; /* the base class first */
        count->uses = 1;
        count->weakUses = 1;
        count->vtable = gSharedCharArrayCountVtable;
        count->array = array;
    }
    self->count = count;
    owned.array = NULL;
    DestructOwnedCharArray(&owned);
    return self;
}
