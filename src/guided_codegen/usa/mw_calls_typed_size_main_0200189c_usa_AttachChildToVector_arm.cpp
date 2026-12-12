/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AttachChildToVector_0200189c main_0200189c_usa_AttachChildToVector
#define MemClear target_020b68d0
#define GetPointerVectorCapacity target_02001d1c
#define SwapWords_02001c0c target_02001c0c
#define AllocPointerArrayOrPanic target_02001e74
#define InitVectorNode_02001e58 target_02001e58
#define SwapWords_02001c20 target_02001c20
#define Printf target_020aaedc
#define AbortProgram target_020a78d0
#define DestructAndReturnSelf_020a8cb0 target_020a8cb0
#define MemCopyBytes target_020a8c44
/* NAMES END */
typedef unsigned U;
struct Tree;
struct Child {
  virtual void f0();
  virtual void f1();
  virtual void attached();
  Tree *gap;
  Tree *parent;
};
struct Vec {
  Child **data;
  U size, cap;
};
struct Tree {
  char gap[4];
  Vec children;
};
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
void InitVectorNode_02001e58(Temp *), SwapWords_02001c0c(U *, U *),
    SwapWords_02001c20(Child ***, Child ***), Printf(char *),
    AbortProgram(), DestructAndReturnSelf_020a8cb0(void *, int, U),
    MemCopyBytes(void *, void *, U);
extern char target_020bfd68[];
}

extern "C" Child *
AttachChildToVector_0200189c(Tree *tree, Child *volatile child, ...) {
  char tag[7];
  Temp tmp;
  Vec &v = tree->children;
  MemClear(&tag[0], 1);
  if (v.size < v.cap) {
    ++v.size;
    v.data[v.size - 1] = child;
  } else {
    MemClear(&tag[1], 1);
    MemClear(&tag[6], 1);
    GetPointerVectorCapacity(&v, 1);
    tmp.data = 0;
    tmp.size = 0;
    tmp.cap = 0;
    tmp.allocator = &v.cap;
    tmp.start = 0;
    U cap = GetPointerVectorCapacity(&v, v.size + 1 - v.cap);
    MemClear(&tag[2], 1);
    if (cap > 0x3fffffff) {
      Printf(target_020bfd68);
      AbortProgram();
    }
    tmp.data = AllocPointerArrayOrPanic(tmp.allocator, cap, 0);
    tmp.cap = cap;
    tmp.start = v.size;
    MemClear(&tag[3], 1);
    (tmp.data + tmp.start)[tmp.size] = child;
    ++tmp.size;
    Child **begin = v.data;
    Child **end = begin + v.size;
    MemClear(&tag[4], 1);
    int count = ((char *)end - (char *)begin) / 4;
    tmp.start -= count;
    MemCopyBytes(tmp.data + tmp.start, begin, count * 4);
    DestructAndReturnSelf_020a8cb0(begin, 0, count * 4);
    tmp.size += count;
    MemClear(&tag[5], 1);
    v.size = 0;
    SwapWords_02001c0c(&v.cap, &tmp.cap);
    SwapWords_02001c20(&v.data, &tmp.data);
    SwapWords_02001c0c(&v.size, &tmp.size);
    InitVectorNode_02001e58(&tmp);
  }
  Child *finalChild = child;
  finalChild->parent = tree;
  finalChild->attached();
  return child;
}
