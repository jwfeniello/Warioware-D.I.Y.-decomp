typedef unsigned char u8;
typedef unsigned int u32;

typedef int (*CheckFunc)(u8 *self);
typedef int (*UpdateFunc)(u8 *self, int a, int b);

struct Iter {
    u32 w[2];
};

struct Frame {
    Iter end2;   // 0x00
    Iter tmp2;   // 0x08
    u32 cbFunc;  // 0x10
    u32 cbAdj;   // 0x14
    u32 last;    // 0x18
    u32 first;   // 0x1c
    Iter end1;   // 0x20
    Iter tmp1;   // 0x28
    Iter it2;    // 0x30
    Iter it1;    // 0x38
};

extern "C" {
int target_0200df5c(u8 *obj, int a, int b);
void target_0200ffb8(Iter *out, void *list);
void target_02010028(Iter *out, void *list);
int target_0200ffa0(Iter *a, Iter *b);
u8 **target_0200fff4(Iter *it);
void target_02010008(Iter *out, Iter *it, int unused);
void target_0200ffe0(u32 *out, void *list);
void target_0201034c(u32 first, u32 last, void *compare);
int target_02010044(void *a, void *b);
}

#define B(p, off) (*(u8 *)((p) + (off)))
#define W(p, off) (*(u32 *)((p) + (off)))
#define BIT(p, off, n) ((B(p, off) >> (n)) & 1)
#define VCALL_CHECK(p) ((*(CheckFunc *)(*(u8 **)(p) + 0x2c))(p))
#define VCALL_UPDATE(p, a, b) ((*(UpdateFunc *)(*(u8 **)(p) + 0x14))((p), (a), (b)))
#define CUR(it) (*target_0200fff4(it))

extern "C" int main_0201005c_usa_UpdateChildren(u8 *obj, int changed, int redraw)
{
    Frame f;
    u8 *list = obj + 0xc8;
    int flag;
    int extra;
    u8 *child;

    if (BIT(obj, 0x20, 5) == 0)
        return changed;
    changed = (changed | target_0200df5c(obj, changed, redraw)) != 0;
    flag = 0;
    if (VCALL_CHECK(obj) != 0 && BIT(obj, 0x20, 7) == 0 && W(obj, 0x6c) != 0 && BIT(obj, 0x20, 6) == 0)
        flag = 1;
    redraw = (redraw | flag) != 0;

    target_0200ffb8(&f.it1, list);
    for (;;) {
        target_02010028(&f.end1, list);
        if (target_0200ffa0(&f.it1, &f.end1) == 0)
            break;
        child = CUR(&f.it1);
        B(child, 0x21) |= 4;
        target_02010008(&f.tmp1, &f.it1, 0);
    }

    if (BIT(obj, 0x20, 3) == 0 || BIT(obj, 0x40, 0) == 0)
        return changed;

    if (B(obj, 0xd4) != 0) {
        f.first = W(obj, 0xc8);
        target_0200ffe0(&f.last, list);
        target_0201034c(f.first, f.last, (void *)target_02010044);
    }

    target_0200ffb8(&f.it2, list);
    for (;;) {
        target_02010028(&f.end2, list);
        if (target_0200ffa0(&f.it2, &f.end2) == 0)
            break;
        if (BIT(obj, 0x20, 7) || BIT(obj, 0x40, 1))
            break;
        if (BIT(CUR(&f.it2), 0x20, 3) && BIT(CUR(&f.it2), 0x40, 0)) {
            int show;
            extra = BIT(CUR(&f.it2), 0x21, 0);
            child = CUR(&f.it2);
            changed = (changed | (VCALL_UPDATE(child, changed, redraw) | extra)) != 0;
            extra = 0;
            show = 0;
            child = CUR(&f.it2);
            if (VCALL_CHECK(child) != 0 && BIT(CUR(&f.it2), 0x20, 7) == 0)
                show = 1;
            if (show) {
                child = CUR(&f.it2);
                f.cbFunc = W(child, 0x6c);
                f.cbAdj = W(child, 0x70);
                show = 0;
                if (f.cbFunc != 0 && BIT(obj, 0x20, 6) == 0)
                    show = 1;
                if (show)
                    extra = 1;
            }
            redraw = (redraw | extra) != 0;
        }
        target_02010008(&f.tmp2, &f.it2, 0);
    }
    return changed;
}
