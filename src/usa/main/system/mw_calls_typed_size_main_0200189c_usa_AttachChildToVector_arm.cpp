/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AttachChildToVector_0200189c main_0200189c_usa_AttachChildToVector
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
#define gVectorLengthErrorText target_020bfd68
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned U;
struct Tree;
/* An object that can be attached to a tree's child list. */
struct Child {
  virtual void f0();
  virtual void f1();
  virtual void attached();         /* slot 2: called once it is in the list */
  Tree *gap;
  Tree *parent;                    /* 0x08 */
};
struct Vec {                       /* PointerVector (wwdiy/system.h) of Child */
  Child **data;
  U size, cap;
};
struct Tree {
  char gap[4];
  Vec children;                    /* 0x04 */
};
/* The new storage while the vector grows (MSL's __split_buffer): the
 * allocation, the used count, its capacity, the allocator and the index
 * where the used part starts. */
struct Temp {
  Child **data;
  U size, cap;
  U *allocator;
  U start;
};
extern "C" {
void MemClear(char *, int);
U GetPointerVectorCapacity(Vec *, U);
Child **AllocPointerArrayOrPanic(U *, U, int);
void InitVectorNode_02001e58(Temp *), SwapVectorSizes(U *, U *),
    SwapVectorData(Child ***, Child ***), Printf(char *),
    AbortProgram(), DestructAndReturnSelf_020a8cb0(void *, int, U),
    MemCopyBytes(void *, void *, U);
extern char gVectorLengthErrorText[];     /* the vector length error message */
}

/* Appends `child` to the tree's child list (std::vector push_back: when
 * the list is full, new storage of the size GetPointerVectorCapacity picks
 * is allocated, the new element and then the old ones are placed in it,
 * and the storages are swapped), sets the child's parent and calls its
 * slot 2. Returns the child.
 * The one-byte MemClear calls on `tag` are left by inlined library helper
 * objects and are kept as the retail code has them. */
extern "C" Child *
AttachChildToVector_0200189c(Tree *tree, Child *volatile child, ...) {
  char tag[7];
  Temp grown;
  Vec &v = tree->children;
  MemClear(&tag[0], 1);
  if (v.size < v.cap) {
    ++v.size;
    v.data[v.size - 1] = child;
  } else {
    MemClear(&tag[1], 1);
    MemClear(&tag[6], 1);
    GetPointerVectorCapacity(&v, 1);
    grown.data = 0;
    grown.size = 0;
    grown.cap = 0;
    grown.allocator = &v.cap;
    grown.start = 0;
    U cap = GetPointerVectorCapacity(&v, v.size + 1 - v.cap);
    MemClear(&tag[2], 1);
    if (cap > POINTER_VECTOR_MAX) {
      Printf(gVectorLengthErrorText);
      AbortProgram();
    }
    grown.data = AllocPointerArrayOrPanic(grown.allocator, cap, 0);
    grown.cap = cap;
    grown.start = v.size;
    MemClear(&tag[3], 1);
    (grown.data + grown.start)[grown.size] = child;
    ++grown.size;
    Child **begin = v.data;
    Child **end = begin + v.size;
    MemClear(&tag[4], 1);
    int count = ((char *)end - (char *)begin) / 4;
    grown.start -= count;
    MemCopyBytes(grown.data + grown.start, begin, count * 4);
    DestructAndReturnSelf_020a8cb0(begin, 0, count * 4);
    grown.size += count;
    MemClear(&tag[5], 1);
    v.size = 0;
    SwapVectorSizes(&v.cap, &grown.cap);
    SwapVectorData(&v.data, &grown.data);
    SwapVectorSizes(&v.size, &grown.size);
    InitVectorNode_02001e58(&grown);
  }
  Child *added = child;
  added->parent = tree;
  added->attached();
  return child;
}
