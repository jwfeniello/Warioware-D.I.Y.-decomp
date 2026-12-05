typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Elem {
    u16 h[6];
};

struct Vec {
    Elem *data;
    u32 size;
    u32 cap;
};

struct Frame {
    u8 tag[8];
    Elem *buf;
    u32 count;
    u32 cap;
    u32 *capRef;
    u32 pos;
};

extern "C" {
void target_020b68d0(void *tag, int n);
void target_0200d6f4(Elem *dst, const Elem *src);
u32 target_0200db7c(Vec *vec, u32 extra);
void target_020aaedc(const char *msg);
void target_020a78d0(void);
Elem *target_02002840(u32 size);
void target_02001c0c(void *a, void *b);
void target_0200dc38(void *buffer);
extern char target_020c04f0[];
extern char target_020c04d4[];
}

extern "C" void main_0200d4f0_usa_VectorPushBack(Vec *vec, const Elem *value)
{
    Frame f;
    Elem *dst;
    Elem *p;
    u32 newCap;
    Elem *src;
    Elem *begin;
    Elem *tmp;

    target_020b68d0(&f.tag[0], 1);
    if (vec->size < vec->cap) {
        vec->size++;
        target_0200d6f4(vec->data + (vec->size - 1), value);
        return;
    }
    target_020b68d0(&f.tag[1], 1);
    target_020b68d0(&f.tag[6], 1);
    target_0200db7c(vec, 1);
    f.buf = 0;
    f.count = 0;
    f.cap = 0;
    f.capRef = &vec->cap;
    f.pos = 0;
    newCap = target_0200db7c(vec, vec->size + 1 - vec->cap);
    target_020b68d0(&f.tag[2], 1);
    if (newCap > 0x15555555) {
        target_020aaedc(target_020c04f0);
        target_020a78d0();
    }
    p = target_02002840(newCap * sizeof(Elem));
    if (p == 0) {
        target_020aaedc(target_020c04d4);
        target_020a78d0();
    }
    f.buf = p;
    f.cap = newCap;
    f.pos = vec->size;
    target_020b68d0(&f.tag[3], 1);
    target_0200d6f4(f.buf + f.pos + f.count, value);
    f.count++;
    begin = vec->data;
    src = begin + vec->size;
    target_020b68d0(&f.tag[4], 1);
    dst = f.buf + f.pos;
    while (src > begin) {
        src--;
        dst--;
        if (dst != 0)
            *dst = *src;
        f.pos--;
        f.count++;
    }
    target_020b68d0(&f.tag[5], 1);
    vec->size = 0;
    target_02001c0c(&vec->cap, &f.cap);
    tmp = vec->data;
    vec->data = f.buf;
    f.buf = tmp;
    target_02001c0c(&vec->size, &f.count);
    target_0200dc38(&f.buf);
}
