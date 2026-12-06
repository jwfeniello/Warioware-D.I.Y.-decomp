typedef unsigned char u8;
typedef signed short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" {
void target_02008e20(u8 *a, int b);
u8 *target_021e1a48(u8 *a);
void target_01ff82f0(u8 *a, int x, int y);
void target_01ff8398(u8 *a, int b);
int target_02030b08(u32 a, u32 b);
void target_020168f8(u8 *a);
void target_020169b0(u8 *a, int x, int y, int c, int d, int e, int f);
void target_0200910c(u8 *a, int x, int y, int w, int h, u8 *p);
void target_0202ce24(u32 a, u8 *b, s32 c, s32 d, s32 e, int f, int g, int h, int i, int j);
void target_021e16e8(u8 *a, u32 b, u8 *c, int d, int e, int f, int g, int h);

extern u8 target_021a0b20[];
extern u32 target_021cb850;
extern u32 target_020c0b68;
}

#define S16(p, off) (*(s16 *)((p) + (off)))
#define S32(p, off) (*(s32 *)((p) + (off)))

#define FINISH()                                                              \
    target_020168f8(o + 0x12528);                                             \
    target_020169b0(o + 0x12528, ((0x100 - S16(r, 0x10)) / 2) / 8,           \
                    ((0xc0 - S16(r, 0x12)) / 2) / 8, 0, 1, 0, 0)

extern "C" void ov015_021e1088_usa_Function(u8 *o)
{
    u8 *bg = target_021a0b20;
    u8 *r;
    target_02008e20(bg, 0);
    target_02008e20(bg, 0x5080);
    r = target_021e1a48(o);
    target_01ff82f0(o + 0x12500, S16(r, 0x10) / 8, S16(r, 0x12) / 8);
    target_01ff8398(o + 0x12500, 0);
    u32 *gp = &target_021cb850;
    int fail = target_02030b08(*gp, target_020c0b68) == 0;
    if (fail) {
        FINISH();
        return;
    }
    {
        int x = ((0x100 - S16(r, 0x10)) / 2) / 8;
        int y = ((0xc0 - S16(r, 0x12)) / 2) / 8;
        target_0200910c(bg, x - 1, y - 1, S16(r, 0x10) / 8 + 2,
                        S16(r, 0x12) / 8 + 2, o + 0x12598);
    }
    if (S32(r, 0) >= 0)
        target_0202ce24(*gp, o + 0x12500, S32(r, 0), S32(r, 4), S32(r, 8),
                        S16(r, 0xc), S16(r, 0xe), S16(r, 0x10), S16(r, 0x12), 1);
    else
        target_021e16e8(o, *gp, o + 0x12500, S16(r, 0xc), S16(r, 0xe),
                        S16(r, 0x10), S16(r, 0x12), 1);
    FINISH();
}
