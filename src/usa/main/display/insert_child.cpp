#include "wwdiy/display.h"

/* The empty allocator object of the vector class: one byte, cleared with
 * MemClear before each use. */
struct VectorAllocator {
    char empty;
};

extern "C" {
void IteratorAdd(DisplayIterator *result, const DisplayIterator *from, int count);
VectorAllocator *MemClear(VectorAllocator *, unsigned size);
unsigned GetPointerVectorCapacity(DisplayChildVector *, unsigned extra);
void AllocPointerVectorStorage(DisplayChildVector *, unsigned capacity, VectorAllocator);
void memmove(void *to, const void *from, unsigned bytes);
void OperatorDelete_02002878(void *);
}

#pragma always_inline on

/* ---- The library's helpers, inlined into InsertChild ----------------------
 * Their empty objects only leave a MemClear call each. */
static inline void ConstructEmpty() {
    VectorAllocator empty;
    MemClear(&empty, 1);
}

static inline void ConstructGuard() { ConstructEmpty(); }

static inline DisplayObject **PositionOf(const DisplayIterator &iterator) { return iterator.position; }

/* Asks for room in place; this allocator never has any. */
static inline bool ExtendInPlace(DisplayChildVector *vector, unsigned count) {
    VectorAllocator allocator;
    MemClear(&allocator, 1);
    GetPointerVectorCapacity(vector, count);
    return false;
}

static inline void Allocate(DisplayChildVector *vector, unsigned capacity) {
    VectorAllocator allocator;
    VectorAllocator copy = *MemClear(&allocator, 1);
    AllocPointerVectorStorage(vector, capacity, copy);
}

/* std::copy of pointers; returns the end of the copy. */
static inline DisplayObject **Copy(DisplayObject **first, DisplayObject **last, DisplayObject **to) {
    memmove(to, first, (last - first) * (int)sizeof(*first));
    return to + (last - first);
}

/* std::copy_backward of pointers: the copy ends at `end`. */
static inline DisplayObject **CopyBackward(DisplayObject **first, DisplayObject **last, DisplayObject **end) {
    int count = last - first;
    end -= count;
    memmove(end, first, count * (int)sizeof(*first));
    return end;
}

/* std::vector::insert of one element. */
static inline void Insert(DisplayChildVector *vector, DisplayIterator position, DisplayObject *const &child) {
    ConstructGuard();
    DisplayObject **at = PositionOf(position);
    if (vector->size < vector->capacity || ExtendInPlace(vector, 1)) {
        /* Move the later children up by one. If `child` lies among them it
         * moves too. */
        DisplayObject *const *from = &child;
        DisplayObject **end = vector->data + vector->size;
        if (at <= from && from < end)
            ++from;
        ++vector->size;
        CopyBackward(at, end, end + 1);
        *at = *from;
    } else {
        /* Copy everything to a bigger block, leaving a gap for `child`. */
        int index = at - vector->data;
        DisplayObject **old = vector->data;
        unsigned capacity = GetPointerVectorCapacity(vector, 1);
        Allocate(vector, capacity);
        vector->data[index] = child;
        if (old != 0) {
            DisplayObject **gap = Copy(old, old + index, vector->data);
            Copy(old + index, old + vector->size, gap + 1);
            OperatorDelete_02002878(old);
        }
        ++vector->size;
    }
}

/* Puts a child into a container at place `index` and makes the container its
 * parent. Returns the child. */
extern "C" DisplayObject *InsertChild(DisplayContainer *container, DisplayObject *child, int index) {
    DisplayIterator position;
    DisplayIterator begin;
    begin.position = container->children.data;
    IteratorAdd(&position, &begin, index);
    Insert(&container->children, position, child);
    child->parent = container;
    return child;
}
