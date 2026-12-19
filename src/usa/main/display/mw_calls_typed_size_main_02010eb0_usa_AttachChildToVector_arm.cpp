/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AddDisplayChild main_02010eb0_usa_AttachChildToVector
#define MemClear target_020b68d0
#define GetPointerVectorCapacity target_02001d1c
#define SwapVectorSizes target_02001c0c
#define AllocPointerArrayOrPanic target_02001e74
#define InitVectorNode_02001e58 target_02001e58
#define SwapVectorData target_02001c20
#define Printf target_020aaedc
#define AbortProgram target_020a78d0
#define DestructAndReturnSelf_020a8cb0 target_020a8cb0
#define MemCopyBytes target_020a8c44
#define str_vector_length_error_020c08a8 target_020c08a8
/* NAMES END */
#include "wwdiy/display.h"
typedef unsigned U;

/* The growth buffer of the inlined vector reallocation (MSL's
 * __split_buffer): new storage, its used count and capacity, the
 * allocator and the index where the old elements go. */
struct GrowBuffer {
  DisplayObject **data;
  U size, cap;
  U *allocator;
  U start;
};
extern "C" {
void MemClear(char *, int);
U GetPointerVectorCapacity(DisplayChildVector *, U);
DisplayObject **AllocPointerArrayOrPanic(U *, U, int);
void InitVectorNode_02001e58(GrowBuffer *), SwapVectorSizes(U *, U *),
    SwapVectorData(DisplayObject ***, DisplayObject ***), Printf(char *),
    AbortProgram(), DestructAndReturnSelf_020a8cb0(void *, int, U),
    MemCopyBytes(void *, void *, U);
/* "vector length error" */
extern char str_vector_length_error_020c08a8[];
}
#define VECTOR_MAX_POINTERS 0x3fffffff

/* Adds `child` at the end of the container's children and makes the
 * container its parent: an inlined std::vector push_back. When the vector
 * is full it grows by GetPointerVectorCapacity, the old elements are
 * moved to the new storage and the vectors swapped. The MemClear calls on
 * `tag` are the inlined constructions of empty helper objects (allocator
 * copies, guards); the retail code keeps them. `child` is volatile because
 * the retail code reads it back from the stack. */
extern "C" void
AddDisplayChild(DisplayContainer *container, DisplayObject *volatile child, ...) {
  char tag[7];
  GrowBuffer grow;
  DisplayChildVector &v = container->children;
  MemClear(&tag[0], 1);
  if (v.size < v.capacity) {
    ++v.size;
    v.data[v.size - 1] = child;
  } else {
    MemClear(&tag[1], 1);
    MemClear(&tag[6], 1);
    GetPointerVectorCapacity(&v, 1);
    grow.data = 0;
    grow.size = 0;
    grow.cap = 0;
    grow.allocator = &v.capacity;
    grow.start = 0;
    U cap = GetPointerVectorCapacity(&v, v.size + 1 - v.capacity);
    MemClear(&tag[2], 1);
    if (cap > VECTOR_MAX_POINTERS) {
      Printf(str_vector_length_error_020c08a8);
      AbortProgram();
    }
    grow.data = AllocPointerArrayOrPanic(grow.allocator, cap, 0);
    grow.cap = cap;
    grow.start = v.size;
    MemClear(&tag[3], 1);
    (grow.data + grow.start)[grow.size] = child;
    ++grow.size;
    DisplayObject **begin = v.data;
    DisplayObject **end = begin + v.size;
    MemClear(&tag[4], 1);
    int count = ((char *)end - (char *)begin) / 4;
    grow.start -= count;
    MemCopyBytes(grow.data + grow.start, begin, count * 4);
    DestructAndReturnSelf_020a8cb0(begin, 0, count * 4);
    grow.size += count;
    MemClear(&tag[5], 1);
    v.size = 0;
    SwapVectorSizes(&v.capacity, &grow.cap);
    SwapVectorData(&v.data, &grow.data);
    SwapVectorSizes(&v.size, &grow.size);
    InitVectorNode_02001e58(&grow);
  }
  child->parent = container;
}
