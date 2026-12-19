/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyPointerVector main_020113c4_usa_CopyWidgetVector
#define MemClear target_020b68d0
#define AllocPointerVectorStorage target_02001e14
#define memmove target_020a8c64
/* NAMES END */
#include "wwdiy/display.h"

/* The empty allocator object of the MSL vector: one byte, cleared with
 * MemClear before each use. */
struct VectorAllocator {
    char tag;
};

extern "C" {
VectorAllocator *MemClear(VectorAllocator *, unsigned);
void AllocPointerVectorStorage(DisplayChildVector *, unsigned capacity, VectorAllocator);
void *memmove(void *to, const void *from, unsigned bytes);
}

/* The copy constructor of a container's child vector (std::vector of
 * pointers): builds `copy` with room for exactly the children of `other`.
 * DeleteAllMessageChildren uses it to give a vector's storage back.
 * `other` is volatile to make the compiler keep it on the stack, as the
 * retail code does. */
extern "C" DisplayChildVector *CopyPointerVector(DisplayChildVector *copy,
                                                const DisplayChildVector *volatile other) {
    copy->data = 0;
    copy->size = 0;
    copy->capacity = 0;
    DisplayObject **end = other->data + other->size;
    int count = ((char *)end - (char *)other->data) / (int)sizeof(DisplayObject *);
    if (count) {
        VectorAllocator storageAllocator, copyAllocator;
        AllocPointerVectorStorage(copy, count, *MemClear(&storageAllocator, 1));
        MemClear(&copyAllocator, 1);
        memmove(copy->data + copy->size, other->data, count * sizeof(DisplayObject *));
        copy->size += count;
    }
    return copy;
}
