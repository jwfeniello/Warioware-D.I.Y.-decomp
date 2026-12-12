/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define VectorPushBack main_0200d4f0_usa_VectorPushBack
#define MemClear target_020b68d0
#define CopyWidgetVectorEntry target_0200d6f4
#define GetKeyframeVectorCapacity target_0200db7c
#define Printf target_020aaedc
#define AbortProgram target_020a78d0
#define SwapWords_02001c0c target_02001c0c
#define Alloc target_02002840
#define InitVectorNode_0200dc38 target_0200dc38
/* NAMES END */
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
void MemClear(void *tag, int n);
void CopyWidgetVectorEntry(Elem *dst, const Elem *src);
u32 GetKeyframeVectorCapacity(Vec *vec, u32 extra);
void Printf(const char *msg);
void AbortProgram(void);
Elem *Alloc(u32 size);
void SwapWords_02001c0c(void *a, void *b);
void InitVectorNode_0200dc38(void *buffer);
extern char target_020c04f0[];
extern char target_020c04d4[];
}

extern "C" void VectorPushBack(Vec *vec, const Elem *value)
{
    Frame f;
    Elem *dst;
    Elem *p;
    u32 newCap;
    Elem *src;
    Elem *begin;
    Elem *tmp;

    MemClear(&f.tag[0], 1);
    if (vec->size < vec->cap) {
        vec->size++;
        CopyWidgetVectorEntry(vec->data + (vec->size - 1), value);
        return;
    }
    MemClear(&f.tag[1], 1);
    MemClear(&f.tag[6], 1);
    GetKeyframeVectorCapacity(vec, 1);
    f.buf = 0;
    f.count = 0;
    f.cap = 0;
    f.capRef = &vec->cap;
    f.pos = 0;
    newCap = GetKeyframeVectorCapacity(vec, vec->size + 1 - vec->cap);
    MemClear(&f.tag[2], 1);
    if (newCap > 0x15555555) {
        Printf(target_020c04f0);
        AbortProgram();
    }
    p = Alloc(newCap * sizeof(Elem));
    if (p == 0) {
        Printf(target_020c04d4);
        AbortProgram();
    }
    f.buf = p;
    f.cap = newCap;
    f.pos = vec->size;
    MemClear(&f.tag[3], 1);
    CopyWidgetVectorEntry(f.buf + f.pos + f.count, value);
    f.count++;
    begin = vec->data;
    src = begin + vec->size;
    MemClear(&f.tag[4], 1);
    dst = f.buf + f.pos;
    while (src > begin) {
        src--;
        dst--;
        if (dst != 0)
            *dst = *src;
        f.pos--;
        f.count++;
    }
    MemClear(&f.tag[5], 1);
    vec->size = 0;
    SwapWords_02001c0c(&vec->cap, &f.cap);
    tmp = vec->data;
    vec->data = f.buf;
    f.buf = tmp;
    SwapWords_02001c0c(&vec->size, &f.count);
    InitVectorNode_0200dc38(&f.buf);
}
