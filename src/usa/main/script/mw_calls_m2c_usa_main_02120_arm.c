/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ArrayFree main_0204f7b8_usa_m2c
#define ArrayNth main_0204f808_usa_m2c
#define ArrayReplaceAt main_0204f99c_usa_m2c
#define RecordErrorCode main_0204ffe8_usa_m2c
#define ArrayFreeElement target_0204f6e8
#define gsifree target_0205122c
#define ArraySetElement target_0204f73c
#define gLastSocketError target_021cca7c
/* NAMES END */
/* GameSpy's dynamic array (darray), which the network libraries use; the
 * member names are descriptive, not the library's. */
typedef struct DynamicArray {
    int count;                     /* 0x00 elements in use */
    int capacity;                  /* 0x04 */
    int elementSize;               /* 0x08 */
    int growBy;                    /* 0x0C */
    void (*freeElement)(void *);   /* 0x10 called by ArrayFreeElement */
    unsigned char *elements;       /* 0x14 */
} DynamicArray;

void ArrayFreeElement();     /* frees element i */
void ArraySetElement();              /* copies a value to element i */
void gsifree();
/* The last library error: [1] the code RecordErrorCode keeps. */
extern int gLastSocketError[];

/* Frees every element, the storage and the array. */
void ArrayFree(DynamicArray *array) {
    int i;

    i = 0;
    if (array->count > 0) {
        do {
            ArrayFreeElement(array, i);
            i += 1;
        } while (i < array->count);
    }
    gsifree(array->elements);
    gsifree(array);
}

/* The address of element `index`, 0 when there is none. */
int ArrayNth(DynamicArray *array, int index) {
    if ((index < 0) || (index >= array->count)) {
        return 0;
    }
    return (array->elementSize * index) + (int)array->elements;
}

/* Replaces element `index` with a copy of `value`. */
void ArrayReplaceAt(DynamicArray *array, int value, int index) {
    ArrayFreeElement(array, index);
    ArraySetElement(array, value, index);
}

/* Passes a socket library result on; a negative one is kept as the last
 * error and replaced by `failure`. */
int RecordErrorCode(int result, int failure) {
    int value;

    value = result;
    if (value < 0) {
        gLastSocketError[1] = value;
        value = failure;
    }
    return value;
}
