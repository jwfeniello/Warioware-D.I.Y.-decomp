typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
void target_0200136c(void *p);
void target_01ff8364(u8 *bg);
void target_01ff8540(u8 *bg, u32 v, int a, int b);
void target_01ff81c4(void *bg);
void target_01ff81fc(void *bg);
void target_01ff82f0(void *bg, int a, int b);
void target_01ff8488(void *bg, int a, u8 *data, int b, int c);
int target_01ff8a38(void *bg, int x, int y);
void target_01ff89bc(u8 *bg, int x, int y, int v);
void target_01ff87cc(u8 *bg, int a, int b);
void target_0200ea20(u8 *btn, int enable);
int target_0200aa84(u8 *p);

extern int target_021a2c94;
extern u8 target_022052c4[];
extern u8 target_02202c44[];
}

#pragma always_inline on
static inline int IsMode2() { return target_021a2c94 == 2 || target_021a2c94 == 5; }
#define MODE2 IsMode2()
#define SEL (*(s16 *)(self + 0x49ce))
#define ROW (*(s32 *)(self + 0x1de10))

#define BODY(GETV)                                                            \
    for (i = 0; i < 11; i++) {                                                \
        u8 *bg = self + 0x2894 + i * 0x28;                                    \
                                                                               \
                                                                              \
        target_01ff82f0(bg, 2, 2);                                            \
        for (y = 0; y < 16; y++) {                                            \
            for (x = 0; x < 16; x++) {                                        \
                int v = GETV;                                                 \
                if (v == 0)                                                   \
                    v = 0xe;                                                  \
                target_01ff89bc(bg, x, y, v);                                 \
            }                                                                 \
        }                                                                     \
        btn = self + 0x7ce4 + i * 0x174;                                      \
        target_0200ea20(btn, 1);                                              \
        target_01ff87cc(bg, 0x38, target_0200aa84(btn + 0xc8) << 7);          \
    }

struct Bit { u8 b : 1; };
#define SETBIT(off, v) ((Bit *)(self + off))->b = (v)

extern "C" void ov017_021f2358_usa_Function(u8 *self)
{
    int x, y, i;
    u8 *btn;

    target_0200136c(target_022052c4);
    target_01ff8364(self + 0x254c);
    {
        int sel = SEL;
        target_01ff8540(self + 0x254c, ((u32 (*)[5])target_02202c44)[MODE2][sel], 0, 0);
    }
    if (SEL == 4 - (MODE2 ? 0 : 1)) {
        s32 loc[10];
        target_01ff81c4(loc);
        target_01ff82f0(loc, 8, 0xb0);
        target_01ff8488(loc, 0, *(u8 **)(self + 0x2520) + 4, 0, 0xb000);
        BODY(target_01ff8a38(loc, x << 2, ((ROW * 11 + i) << 6) + (y << 2)));
        target_01ff81fc(loc);
    } else {
        int x, y, i; u8 *btn;
        BODY(target_01ff8a38(self + 0x254c, x + (i << 4), y + (ROW << 4)));
    }
    SETBIT(0xaaa4, *(u32 *)(self + 0x255c) >= 4);
    SETBIT(0xac14, *(u32 *)(self + 0x255c) >= 4);
    if (MODE2)
        target_0200ea20(self + 0x8428, SEL != 3);
}
