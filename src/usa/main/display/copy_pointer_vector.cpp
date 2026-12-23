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

#pragma always_inline on
static inline int CountPointers(int bytes) { return bytes / (int)sizeof(DisplayObject *); }
/* Reads a value through a reference, as the vector's iterators did: the
 * retail code works out the number of pointers anew for each use. */
template <class T> static inline T Read(const T &value) { return value; }

/* The copy constructor of a container's child vector (std::vector of
 * pointers): builds `copy` with room for exactly the children of `other`.
 * DeleteAllMessageChildren uses it to give a vector's storage back. */
extern "C" DisplayChildVector *CopyPointerVector(DisplayChildVector *copy, const DisplayChildVector *other) {
    VectorAllocator copyAllocator, storageAllocator;
    DisplayObject **last;
    copy->data = 0;
    copy->size = 0;
    copy->capacity = 0;
    DisplayObject **first = other->data;
    last = first + other->size;
    if (CountPointers((char *)last - (char *)first) != 0) {
        AllocPointerVectorStorage(copy, CountPointers((char *)last - (char *)first), *MemClear(&storageAllocator, 1));
        MemClear(&copyAllocator, 1);
        memmove(copy->data + copy->size, first,
                CountPointers((char *)last - Read((char *)first)) * sizeof(DisplayObject *));
        copy->size += CountPointers(Read((char *)last - (char *)first));
    }
    return copy;
}
