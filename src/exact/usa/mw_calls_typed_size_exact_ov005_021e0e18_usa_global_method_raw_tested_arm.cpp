typedef unsigned char u8;
typedef int s32;

struct Slot { u8 pad[0x10]; u8 flag; u8 pad2[3]; };
struct Flags {
    u8 pad[4];
    u8 busy;
    u8 low : 3;
    u8 bad : 1;
    u8 mid : 3;
    u8 good : 1;
};
struct Member {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(int);
};
struct Object_020ca010 {
    void method_0200620c(s32, s32);
};

extern "C" {
void target_02201128(u8 *);
void target_021fb7d8(u8 *);
u8 target_020437b0(u8 *);
void target_02201d80(u8 *);
void target_021ffc6c(u8 *);
void target_02201b84(u8 *);
s32 target_0201dc28(void *);
void *target_020263b8();
u8 target_0202649c(void *);
extern u8 *target_021a2b90;
extern Slot target_021a0ad0[];
extern Flags target_021a2b3c;
extern void *target_021a2b34;
extern u8 target_0219f010[];
extern Object_020ca010 target_020ca010;
}

extern "C" void ov005_021e0e18_usa_global_method_raw(u8 *arg0) {
    target_02201128(arg0);
    if (*(int *)(target_021a2b90 + 0x1da4) > 0)
        *(int *)(target_021a2b90 + 0x1da4) -= 1;
    *(int *)(arg0 + 0x2534) += 1;
    *(int *)(arg0 + 0x28d1c) = 0;
    *(int *)(arg0 + 0x28d20) = 0;
    if (arg0[0x2530] == 0) {
        for (int i = 0; i < 8; i++) {
            if (arg0[i + 0x28d24] == 0)
                target_021a0ad0[i].flag = 0;
        }
    }
    target_021fb7d8(arg0);
    target_020437b0(arg0 + 0x23e8);
    target_02201d80(arg0);
    target_021ffc6c(arg0);
    if (arg0[0x2551] != 0)
        arg0[0x4a24] &= ~0x80;
    arg0[0x254d] = arg0[0x254e] == 0;
    ((Member *)(arg0 + 0x38))->f3(*(int *)(arg0 + (*(int **)arg0)[-3] + 0x1c));
    target_02201b84(arg0);
    if (target_021a2b3c.busy == 0) {
        bool ok = true;
        if (target_0201dc28(target_021a2b34) == 0)
            ok = false;
        if (target_0202649c(target_020263b8()) == 0)
            ok = false;
        target_021a2b3c.bad = !ok;
        target_021a2b3c.good = ok;
        target_020ca010.method_0200620c(*(s32 *)(target_0219f010 + 0xdc), 0);
    } else {
        target_020ca010.method_0200620c(0, 0);
    }
    arg0[0x2530] = 0;
}
