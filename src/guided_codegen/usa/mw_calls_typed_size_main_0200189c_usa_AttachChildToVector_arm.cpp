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
void target_020b68d0(char *, int);
U target_02001d1c(Vec *, U);
Child **target_02001e74(U *, U, int);
void target_02001e58(Temp *), target_02001c0c(U *, U *),
    target_02001c20(Child ***, Child ***), target_020aaedc(char *),
    target_020a78d0(), target_020a8cb0(void *, int, U),
    target_020a8c44(void *, void *, U);
extern char target_020bfd68[];
}

extern "C" Child *
main_0200189c_usa_AttachChildToVector(Tree *tree, Child *volatile child, ...) {
  char tag[7];
  Temp tmp;
  Vec &v = tree->children;
  target_020b68d0(&tag[0], 1);
  if (v.size < v.cap) {
    ++v.size;
    v.data[v.size - 1] = child;
  } else {
    target_020b68d0(&tag[1], 1);
    target_020b68d0(&tag[6], 1);
    target_02001d1c(&v, 1);
    tmp.data = 0;
    tmp.size = 0;
    tmp.cap = 0;
    tmp.allocator = &v.cap;
    tmp.start = 0;
    U cap = target_02001d1c(&v, v.size + 1 - v.cap);
    target_020b68d0(&tag[2], 1);
    if (cap > 0x3fffffff) {
      target_020aaedc(target_020bfd68);
      target_020a78d0();
    }
    tmp.data = target_02001e74(tmp.allocator, cap, 0);
    tmp.cap = cap;
    tmp.start = v.size;
    target_020b68d0(&tag[3], 1);
    (tmp.data + tmp.start)[tmp.size] = child;
    ++tmp.size;
    Child **begin = v.data;
    Child **end = begin + v.size;
    target_020b68d0(&tag[4], 1);
    int count = ((char *)end - (char *)begin) / 4;
    tmp.start -= count;
    target_020a8c44(tmp.data + tmp.start, begin, count * 4);
    target_020a8cb0(begin, 0, count * 4);
    tmp.size += count;
    target_020b68d0(&tag[5], 1);
    v.size = 0;
    target_02001c0c(&v.cap, &tmp.cap);
    target_02001c20(&v.data, &tmp.data);
    target_02001c0c(&v.size, &tmp.size);
    target_02001e58(&tmp);
  }
  Child *finalChild = child;
  finalChild->parent = tree;
  finalChild->attached();
  return child;
}
