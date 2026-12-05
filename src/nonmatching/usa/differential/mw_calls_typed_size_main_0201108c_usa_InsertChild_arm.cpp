typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;


struct PtrVec { u8 **data; u32 size; u32 cap; };
struct Alloc { u8 pad; };

extern "C" void target_02010c90(u8 ***out, u8 ***base, int index);
extern "C" void *target_020b68d0(void *p, u32 n);
extern "C" u32 target_02001d1c(PtrVec *v, u32 n);
extern "C" void target_02001e14(PtrVec *v, u32 cap, Alloc a);
extern "C" void target_020a8c64(void *dst, const void *src, u32 n);
extern "C" void target_02002878(void *p);

/* Frame mirrors retail: allocator temporaries, then iterator words. */
struct Frame {
    Alloc a0, a2, a3, a1;
    u8 **pos;
    u8 **base;
    u8 **it;
};

extern "C" u8 *main_0201108c_usa_InsertChild(u8 *self, u8 *item, int index) {
    PtrVec *v = (PtrVec *)(self + 0xc8);
    Frame f;
    f.base = v->data;
    target_02010c90(&f.it, &f.base, index);
    f.pos = f.it;
    target_020b68d0(&f.a0, 1);
    u8 **pos = f.pos;
    if (v->size < v->cap) {
        u8 **end = v->data + v->size;
        u8 **src = &item;
        if (!(pos > src) && src < end)
            src++;
        int n = end - pos;
        v->size++;
        target_020a8c64(end + 1 - n, pos, n * 4);
        *pos = *src;
    } else {
        target_020b68d0(&f.a1, 1);
        target_02001d1c(v, 1);
        u8 **old = v->data;
        int idx = pos - old;
        u32 cap = target_02001d1c(v, 1);
        Alloc *ap = (Alloc *)target_020b68d0(&f.a2, 1);
        target_02001e14(v, cap, *ap);
        v->data[idx] = item;
        if (old != 0) {
            u8 **nd = v->data;
            target_020a8c64(nd, old, idx * 4);
            target_020a8c64(nd + idx + 1, old + idx, (old + v->size - (old + idx)) * 4);
            target_02002878(old);
        }
        v->size++;
    }
    *(u8 **)(item + 8) = self;
    return item;
}
