#include "wwdiy/system.h"

/* The empty allocator object of the vector class: one byte, cleared with
 * MemClear before each use. */
struct VectorAllocator {
    char empty;
};

/* A child of the update list. */
struct UpdateChild {
    virtual void destruct();
    virtual void destructAndDelete();
};

struct ChildVector {               /* PointerVector (wwdiy/system.h) of UpdateChild */
    UpdateChild **data;
    unsigned size, capacity;
};

/* An object with an update list (IComposite). */
struct Composite {
    void *vtable;
    ChildVector children;          /* 0x04 */
};

/* The vector's reverse iterator; `deref` is written when it is read. */
struct ReverseIterator {
    UpdateChild **deref;
    UpdateChild **current;
};

extern "C" {
VectorAllocator *MemClear(VectorAllocator *, unsigned size);
void AllocPointerVectorStorage(ChildVector *, unsigned capacity, VectorAllocator);
void memmove(void *to, const void *from, unsigned bytes);
void SwapVectorSizes(unsigned *, unsigned *);
void SwapVectorData(UpdateChild ***, UpdateChild ***);
void GetVectorReverseBegin(ReverseIterator *, ChildVector *);
void MakeReverseIterator(ReverseIterator *, ChildVector *);              /* the reverse end */
int IteratorNotEqual_020017cc(ReverseIterator *, ReverseIterator *);
UpdateChild **DereferenceReverseIterator(ReverseIterator *);
void PostIncrementReverseIterator(ReverseIterator *previous, ReverseIterator *, int);
void DestroyVectorStorage_02001dd4(ChildVector *);
}

#pragma always_inline on

/* ---- The library's helpers, inlined into DeleteAllChildren ----------------
 * Their empty objects only leave a MemClear call each. */
static inline int CountPointers(int bytes) { return bytes / (int)sizeof(UpdateChild *); }
/* Reads a value through a reference, as the vector's iterators did: the
 * retail code works out the number of pointers anew for each use. */
template <class T> static inline T Read(const T &value) { return value; }

static inline void ConstructEmpty() {
    VectorAllocator empty;
    MemClear(&empty, 1);
}

static inline void Allocate(ChildVector *vector, unsigned capacity) {
    VectorAllocator allocator;
    AllocPointerVectorStorage(vector, capacity, *MemClear(&allocator, 1));
}

static inline void Construct(ChildVector *vector) {
    vector->data = 0;
    vector->size = 0;
    vector->capacity = 0;
}

/* The rest of the copy constructor: gives the empty `vector` room for
 * exactly the children of `other` and copies them (the same code as
 * CopyPointerVector). */
static inline void CopyChildren(ChildVector *vector, const ChildVector *other) {
    UpdateChild **first;
    UpdateChild **last;
    ChildVector *copy;
    unsigned count;

    copy = vector;
    first = other->data;
    last = first + other->size;
    count = CountPointers((char *)last - (char *)first);
    if (count != 0) {
        Allocate(copy, count);
        ConstructEmpty();
        memmove(copy->data + copy->size, first,
                CountPointers((char *)last - Read((char *)first)) * sizeof(UpdateChild *));
        copy->size += CountPointers(Read((char *)last - (char *)first));
    }
}

static inline void Clear(ChildVector *vector) {
    unsigned size = vector->size;
    ConstructEmpty();
    vector->size -= size;
}

static inline void Swap(ChildVector *a, ChildVector *b) {
    SwapVectorSizes(&a->capacity, &b->capacity);
    SwapVectorData(&a->data, &b->data);
    SwapVectorSizes(&a->size, &b->size);
}

/* Deletes every child of the update list, the last one first, and empties
 * the list; then swaps the list with a copy of itself, which gives the
 * unused capacity back (the vector(v).swap(v) idiom, as in
 * DeleteAllMessageChildren). */
extern "C" void DeleteAllChildren(Composite *object) {
    ReverseIterator cursor, previous, end;
    for (GetVectorReverseBegin(&cursor, &object->children);
         MakeReverseIterator(&end, &object->children), IteratorNotEqual_020017cc(&cursor, &end);
         PostIncrementReverseIterator(&previous, &cursor, 0)) {
        UpdateChild *child = *DereferenceReverseIterator(&cursor);
        if (child != 0)
            child->destructAndDelete();
    }
    Clear(&object->children);

    ChildVector copy;
    Construct(&copy);
    CopyChildren(&copy, &object->children);
    Swap(&copy, &object->children);
    DestroyVectorStorage_02001dd4(&copy);
}
