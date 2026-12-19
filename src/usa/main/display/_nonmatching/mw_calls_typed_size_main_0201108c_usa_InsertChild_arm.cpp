/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InsertChild main_0201108c_usa_InsertChild
#define MemClear target_020b68d0
#define MemMove target_020a8c64
#define GetPointerVectorCapacity target_02001d1c
#define IteratorAdd target_02010c90
#define AllocPointerVectorStorage target_02001e14
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

struct PtrVec { u8 **data; u32 size; u32 cap; };
struct Alloc { u8 pad; };

extern "C" void IteratorAdd(u8 ***out, u8 ***base, int index);
extern "C" void *MemClear(void *p, u32 n);
extern "C" u32 GetPointerVectorCapacity(PtrVec *v, u32 n);
extern "C" void AllocPointerVectorStorage(PtrVec *v, u32 cap, Alloc a);
extern "C" void MemMove(void *dst, const void *src, u32 n);
extern "C" void OperatorDelete_02002878(void *p);

/* Frame mirrors retail: allocator temporaries, then iterator words. */
struct Frame {
    Alloc a0, a2, a3, a1;
    u8 **pos;
    u8 **base;
    u8 **it;
};

/* Puts a child into a container at place `index` (an inlined
 * std::vector::insert, which grows the vector when it is full) and makes the
 * container its parent. Returns the child. */
extern "C" u8 *InsertChild(u8 *self, u8 *item, int index) {
    PtrVec *v = (PtrVec *)(self + 0xc8);
    Frame f;
    f.base = v->data;
    IteratorAdd(&f.it, &f.base, index);
    f.pos = f.it;
    MemClear(&f.a0, 1);
    u8 **pos = f.pos;
    if (v->size < v->cap) {
        u8 **end = v->data + v->size;
        u8 **src = &item;
        if (!(pos > src) && src < end)
            src++;
        int n = end - pos;
        v->size++;
        MemMove(end + 1 - n, pos, n * 4);
        *pos = *src;
    } else {
        MemClear(&f.a1, 1);
        GetPointerVectorCapacity(v, 1);
        u8 **old = v->data;
        int idx = pos - old;
        u32 cap = GetPointerVectorCapacity(v, 1);
        Alloc *ap = (Alloc *)MemClear(&f.a2, 1);
        AllocPointerVectorStorage(v, cap, *ap);
        v->data[idx] = item;
        if (old != 0) {
            u8 **nd = v->data;
            MemMove(nd, old, idx * 4);
            MemMove(nd + idx + 1, old + idx, (old + v->size - (old + idx)) * 4);
            OperatorDelete_02002878(old);
        }
        v->size++;
    }
    *(u8 **)(item + 8) = self;
    return item;
}
