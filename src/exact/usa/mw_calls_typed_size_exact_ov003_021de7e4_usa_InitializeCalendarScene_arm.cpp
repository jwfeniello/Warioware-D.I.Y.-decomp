typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
void target_021def6c(u8 *self);
void target_02035678(u8 *self);
void target_0200c2e0(u8 *p, int v);
void target_02003b50(u8 *p);
void target_02003e9c(u8 *p);
void target_0200136c(u8 *p);
int target_02007eb0(int v);
void target_02007a58(u8 *p, u8 *q, int v);
void target_020088e0(int a, u8 *p, int b, int c);
void target_0200aff0(int a, u8 *p, int b, int c);
void target_02009b20(u8 *p);
void target_02009b8c(u8 *p);
void target_02009380(u8 *p, u8 *q, int a, int b);
void target_02008e20(u8 *p, int v);
void target_0200274c(void *p);
void *target_0200b288(u8 *p, u8 *q, int v);
void *target_0200b360(u8 *p, u8 *q, int v);
void target_020114b0(u8 *a, u8 *b, u8 *c, int n, u8 *owner, u32 x, u32 y, int z);
void target_02039948(u8 *p);
void target_0200ea20(u8 *p, int v);
void target_02010eb0(u8 *a, u8 *b);
void target_02045e50(u8 *p);
void target_02012198(u8 *p, int a, int b, int c, int d);
void target_02043688(u8 *p);
void target_02043aa0(u8 *p, int v);
void target_02011960(u8 *p, int a, int b);
void target_021defdc(u8 *self);
void target_021df3c0(u8 *self);
void target_0202c25c(u8 *save);
int target_0202d3c4(void);
void target_0200131c(int day, u32 *year, u32 *month, u32 *mday, u32 *wday);
void target_0200aa2c(u8 *p, s16 v);
void target_0200604c(u8 *p, int v);
void target_02005f30(u8 *p, int v);

extern u8 target_021a2d24[];
extern u8 target_021a2760[];
extern u8 target_020c94f4[];
extern u8 target_021dffe8[];
extern u8 target_021a0a6c[];
extern u8 target_021dfff4[];
extern u8 target_021e0004[];
extern u8 target_021e0010[];
extern u8 target_021e0020[];
extern u8 target_021e0030[];
extern u8 target_021a0ad0[];
extern u8 target_021e0040[];
extern u8 target_021e0050[];
extern u8 target_021a0b20[];
extern u8 target_021e0068[];
extern u8 target_021a0b48[];
extern u8 target_021e007c[];
extern u8 target_021e0088[];
extern u8 target_021dfda8[];
extern u8 target_021df570[];
extern const u32 target_020bfc00[];
extern s32 target_021a2cbc;
extern u8 target_021dfdaa[];
extern u8 target_021dfdac[];
extern u8 target_021a4d24[];
extern u32 target_021a5850;
struct Sys { u8 pad[0xb08]; u8 dirty; }; extern Sys target_021cad24;
extern u8 target_020ca010[];
}

#define SAVE target_021a2d24
#define B(off) (*(u8 *)(self + (off)))
#define H(off) (*(s16 *)(self + (off)))
#define W(off) (*(u32 *)(self + (off)))

struct OwnerPad { u8 pad[0x38]; };
struct OwnerBase { u8 x; };
struct OwnerSelf : OwnerPad, OwnerBase {};
#define OWNER ((u8 *)static_cast<OwnerBase *>((OwnerSelf *)self))
#define LOAD_ANIM(id, data) target_02007a58(target_021a0a6c + target_02007eb0(id) * 12, data, 0)
#define DIGIT(off, v) target_0200aa2c(self + (off), (s16)((v) + 0x38))
#define MODE B(0x4c64)
#define SEL target_021a2cbc

extern "C" void ov003_021de7e4_usa_InitializeCalendarScene(u8 *self)
{
    int i;
    u32 year, month, mday, wday;

    MODE = 1;
    if (SAVE[0x6b6] == 0 && SAVE[0x6b7] == 0 && SAVE[0x6b8] == 0)
        MODE = 0;

    target_021def6c(self);
    target_02035678(self);
    target_0200c2e0(target_021a2760, 0x22);
    target_02003b50(target_020c94f4);
    *(u32 *)(target_020c94f4 + 0x10) = 0x11;
    *(u32 *)(target_020c94f4 + 0x138) = 0x15;
    *(u32 *)(target_020c94f4 + 0x170) = 3;
    *(u32 *)(target_020c94f4 + 0x18c) = 2;
    *(u32 *)(target_020c94f4 + 0x194) = 0;
    target_02003e9c(target_020c94f4);
    target_0200136c(target_021dffe8);

    LOAD_ANIM(0x14, target_021dfff4);
    LOAD_ANIM(0x24, target_021dfff4);
    LOAD_ANIM(0x18, target_021e0004);
    LOAD_ANIM(0x28, target_021e0004);
    target_020088e0(0x14, target_021e0010, 0, 1);
    target_020088e0(0x24, target_021e0020, 0, 1);
    target_0200aff0(0x10, target_021e0030, 0, 1);
    target_0200aff0(0x20, target_021e0030, 0, 1);

    target_02009b20(target_021a0ad0);
    target_02009b8c(target_021a0ad0);
    if (MODE)
        target_02009380(target_021a0ad0, target_021e0040, 0, 0);
    else
        target_02009380(target_021a0ad0, target_021e0050, 0, 0);
    target_02009380(target_021a0b20, target_021e0068, 0, 0);
    target_02008e20(target_021a0b48, 0);
    target_021a0ad0[0x10] = 1;
    target_021a0ad0[0x60] = 1;
    target_021a0ad0[0x88] = 1;

    if (W(0x24c8)) {
        target_0200274c((void *)W(0x24c8));
        W(0x24c8) = 0;
    }
    if (W(0x24cc)) {
        target_0200274c((void *)W(0x24cc));
        W(0x24cc) = 0;
    }
    W(0x24c8) = (u32)target_0200b288(self + 0x24d0, target_021e007c, 0);
    W(0x24cc) = (u32)target_0200b360(self + 0x24d4, target_021e0088, 0);

    target_020114b0(self + 0x24d8, self + 0x25b0, target_021dfda8, 9, OWNER, W(0x24d0), W(0x24d4), 0);
    target_020114b0(self + 0x32a0, self + 0x3378, target_021df570, 0xe, OWNER, W(0x24d0), W(0x24d4), 0);

    W(0x32f8) = (u32)OWNER;
    target_02039948(self + 0x34e8);
    target_0200ea20(self + 0x3658, 0);
    target_02010eb0(self + 0x38, self + 0x24d8);
    target_02010eb0(self + 0x38, self + 0x32a0);
    target_02045e50(self + 0x4874);
    W(0x48cc) = (u32)OWNER;
    target_02010eb0(self + 0x38, self + 0x4874);
    W(0x47f0) = (u32)OWNER;
    B(0x47b9) = (B(0x47b9) & ~1) | 1;
    target_02010eb0(self + 0x38, self + 0x4798);
    target_02012198(self + 0x4798, 1, 0x10, 1, 1);

    W(0x484c) = target_020bfc00[0];
    W(0x4850) = target_020bfc00[1];
    if (MODE == 0)
        B(0x24b5) = 1;
    target_02043688(self + 0x23e8);
    target_02043aa0(self + 0x23e8, 0x18);

    if (MODE == 0) {
        target_0200ea20(self + 0x34e8, 0);
        target_0200ea20(self + 0x3378, 0);
        target_0200ea20(self + 0x25b0, 0);
        target_0200ea20(self + 0x2a00, 0);
        if (SEL == 0)
            SEL = 1;
    }

    H(0x2e64) = *(s16 *)(target_021dfdaa + SEL * 64);
    H(0x2e66) = *(s16 *)(target_021dfdac + SEL * 64);
    target_02011960(self + 0x2e50, SEL, 0);
    for (i = 0; i < 3; i++) {
        if (i == SEL)
            target_02011960(self + 0x25b0 + (i + 3) * 0x170, 0, 1);
        else
            target_02011960(self + 0x25b0 + (i + 3) * 0x170, 0, 0);
    }

    if (MODE == 0 && (*(u32 *)(target_021a4d24 + 0xb2c) & 0x40000) == 0) {
        *(u32 *)(target_021a4d24 + 0xb2c) |= 0x40000;
        target_021cad24.dirty = 1;
        target_021defdc(self);
    } else {
        target_021df3c0(self);
    }

    if (target_021cad24.dirty)
        target_0202c25c(SAVE);

    target_0200131c(target_0202d3c4(), &year, &month, &mday, &wday);
    year += 2000;
    DIGIT(0x3b70, year / 1000);
    DIGIT(0x3ce0, year % 1000 / 100);
    DIGIT(0x3e50, year % 100 / 10);
    DIGIT(0x3fc0, year % 10);
    if (month < 10)
        target_0200ea20(self + 0x4068, 0);
    DIGIT(0x42a0, month % 10);
    if (mday < 10)
        target_0200ea20(self + 0x4348, 0);
    DIGIT(0x4410, mday / 10);
    DIGIT(0x4580, mday % 10);
    target_0200aa2c(self + 0x46f0, (s16)(wday + 0x42));

    target_0200604c(target_020ca010, 0x15);
    target_02005f30(target_020ca010, 0x150);
}
