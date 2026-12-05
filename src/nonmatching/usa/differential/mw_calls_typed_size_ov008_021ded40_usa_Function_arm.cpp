#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef MemberCallbackRecord CB;

#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))

extern "C" {
extern u8 target_021a5d24[];
extern u8 target_021a2d24[];
extern s32 target_021a2c34;
extern s32 target_021a2bec;
extern u8 target_020ca010[];
extern u8 target_021cad24[];
extern u8 target_021a2760[];
extern u8 target_021a2cd4[];
extern CB target_020bfc00;
s32 target_0202da58(u8 *);
void target_0202be60(u8 *, u8 *, s32, s32, s32);
void target_0200604c(u8 *, s32);
s32 target_02039df4(void);
void target_02005f30(u8 *, s32);
void target_021df038(u8 *);
s32 target_0202a41c(u8 *, s32, s32);
void target_0202a3dc(u8 *, s32, s32, s32);
void target_0202d760(u8 *);
void target_02005ba4(u8 *, s32);
void target_021e3578(u8 *);
void target_021e0e6c(u8 *);
u8 *target_0200c3cc(u8 *, s32);
void target_020388fc(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32);
void target_02038514(u8 *, CB, CB);
void target_0202c25c(u8 *);
}

extern "C" void ov008_021ded40_usa_Function(u8 *s)
{
    s32 i;
    if (target_0202da58(target_021a5d24) == 0) {
        for (i = 0; i < 2; i++)
            target_0202be60(target_021a2d24, s + 0x24c8 + (i << 16), target_021a2c34, 10, i);
    }
    switch (target_021a2c34) {
    case 0:
        target_0200604c(target_020ca010, 0x16);
        if (target_02039df4())
            target_02005f30(target_020ca010, 0x161);
        break;
    case 1:
        target_0200604c(target_020ca010, 0x17);
        if (target_02039df4())
            target_02005f30(target_020ca010, 0x162);
        break;
    case 2:
        target_0200604c(target_020ca010, 0x18);
        if (target_02039df4())
            target_02005f30(target_020ca010, 0x163);
        break;
    }
    target_021df038(s);
    s32 flag = 0;
    if (target_0202da58(target_021a5d24) != 0) {
        switch (W(target_021cad24, 0xb10)) {
        case 0: {
            s32 r = target_0202a41c(target_021a2d24, target_021a2c34, W(target_021a2d24, 0x28b14));
            target_0202a3dc(target_021a2d24, target_021a2c34, target_021a2bec, r);
            break;
        }
        case 1:
            target_0202a3dc(target_021a2d24, target_021a2c34, target_021a2bec,
                            (u16)((W(target_021a2d24, 0x28b14) + 1) | 0xc000));
            break;
        }
        target_021cad24[0xb08] = 1;
        target_0202d760(target_021a5d24);
        for (i = 0; i < 2; i++)
            target_0202be60(target_021a2d24, s + 0x24c8 + (i << 16), target_021a2c34, 10, i);
        target_02005ba4(s + 0x22654, 0x23);
        flag = 1;
    }
    target_021e3578(s);
    target_021e0e6c(s);
    if (flag) {
        u8 *r = target_0200c3cc(target_021a2760, target_021a2c34 + 0x30002);
        target_020388fc(s, s + 0x22618, r, 0x280, 1, 0xb, 0xc, 0x14);
        target_02038514(s, target_020bfc00, target_020bfc00);
        if (target_021cad24[0xb08] != 0)
            target_0202c25c(target_021a2d24);
    }
    target_021a2cd4[0x1c] = 0;
    W(target_021a2cd4, 0x18) = 0;
}
