typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

struct Iface;
typedef void (*IfaceFn)(Iface *self, u32 arg);
struct Iface {
    IfaceFn *vtbl;
};

extern "C" {
extern u8 target_0219f010[];
extern u8 target_021a2760[];
extern u8 target_021cad24[];
void target_02001c50(u8 *p, u32 v);
void target_01ff8364(u8 *p);
void target_01ffae8c(u8 *p);
void target_0200ea20(u8 *p, int v);
void target_02011994(u8 *p, int a, int b);
int target_01ffd368(u8 *p);
int target_01ffd2b8(u8 *p);
void target_021e40ac(u8 *o, u8 *p);
int target_022063dc(u8 *o);
u32 target_0200c3cc(u8 *p, u32 id);
void target_02039814(u8 *o, u32 v);
void target_021e9c3c(u8 *o);
void target_02039198(u8 *o);
void target_0208c368(u8 *p, s32 v);
int target_0200aa84(u8 *p);
void target_01ff87fc(u8 *p, int a, int b, int c, int d);
int target_02039d1c(u8 *o);
void target_02039d4c(u8 *o, int v);
}

struct VIface {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(u32 arg);
};

/* member of the virtual base: offset from vtable[-3] */
#define VBASE_FIELD(o) (*(u32 *)((o) + (*(s32 **)(o))[-3] + 0x1c))
#define B(off) (*(u8 *)(o + (off)))
#define W(off) (*(s32 *)(o + (off)))

extern "C" void ov019_021e03a4_usa_Function(u8 *o)
{
    target_02001c50(o + 0x2b730, VBASE_FIELD(o));
    target_01ff8364(o + 0x2870);
    target_01ff8364(o + 0x2848);

    if (B(0x2b9c1) == 0) {
        target_01ffae8c(o + 0x2b99c);
        if (B(0x2b765) != 0) {
            if (B(0x2b9dc) != 0 || B(0x2b9dd) != 0) {
                target_0200ea20(o + 0x6d28, 1);
                target_02011994(o + 0x6d28, 0, B(0x2b9dd));
            } else {
                target_0200ea20(o + 0x6d28, 0);
            }
        }
        if (target_01ffd368(o + 0x2b99c) != 0) {
            B(0x2b764) = B(0x2b9dc);
            target_021e40ac(o, o + 0x56c0);
            if (target_022063dc(o) == 0)
                target_02039814(o, target_0200c3cc(target_021a2760, 0x150017));
        }
        target_021e9c3c(o);
    }

    {
        ((VIface *)(o + 0x38))->f3(VBASE_FIELD(o));
    }
    target_02039198(o);

    if (target_0219f010[0xd3] != 0) {
        W(0x2b760) -= 4;
        if (W(0x2b760) < 0)
            W(0x2b760) = 0;
    } else if ((u32)(W(0x2b730) - 0x3c) <= 1) {
        W(0x2b760) -= 4;
        if (W(0x2b760) < 0x3f)
            W(0x2b760) = 0x3f;
    } else if (target_01ffd2b8(o + 0x2b99c) != 0 || B(0x2b9c1) != 0) {
        W(0x2b760) += 4;
        if (W(0x2b760) > 0x7f)
            W(0x2b760) = 0x7f;
    } else {
        W(0x2b760) -= 4;
        if (W(0x2b760) < 0)
            W(0x2b760) = 0;
    }
    target_0208c368(o + 0x29e8, W(0x2b760));

    if (B(0x2b9c1) != 0) {
        int y = target_0200aa84(o + 0x19d70) << 7;
        int x = (int)((u32)((W(0x44) / 4096 / 4) << 28) >> 18);
        target_01ff87fc(o + 0x28c0, 0x18, x, y, 0x400);
        target_01ff87fc(o + 0x28c0, 0x18, x, y + 0x400, 0x400);
        target_01ff87fc(o + 0x28c0, 0x28, x, y, 0x400);
        target_01ff87fc(o + 0x28c0, 0x28, x, y + 0x400, 0x400);
    }

    if (target_02039d1c(o) != 0) {
        u32 *counter = (u32 *)(*(u8 **)(target_021cad24 + 0xb2c) + 0xea6c);
        if (counter[2] < 0x9e340)
            counter[2]++;
    }
    target_02039d4c(o, 0);
}
