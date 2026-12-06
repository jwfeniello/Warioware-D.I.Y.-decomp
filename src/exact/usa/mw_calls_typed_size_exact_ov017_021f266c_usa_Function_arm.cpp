typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

typedef int (*DecodeFn)(u8 **p);

extern "C" {
u8 *target_0200c3cc(void *msg, int id);
void target_01ff82f0(u8 *bg, int a, int b);
void target_01ff8398(u8 *bg, int v);
void target_01ff89bc(u8 *bg, int x, int y, int v);
void target_01ff87cc(u8 *bg, int a, int b);
void target_0200ea20(u8 *btn, int enable);
int target_0200aa84(u8 *p);
int target_0208a018(u8 *font, int code);
s8 *target_0208a060(u8 *font, int glyph);
u8 *target_021f1290(u8 *font, int glyph);

extern u8 target_021a2760[];
}

#define FONT font
#define DECODE(pp) ((*(DecodeFn *)(FONT + 4))(pp))
#define INFO (*(u8 **)(*(u8 **)FONT + 8))
struct Bg { u8 b[0x28]; };
#define BG (((Bg *)(self + 0x2894))[k].b)

extern "C" void ov017_021f266c_usa_Function(u8 *self)
{
    u8 *font; u8 *p;
    int j, k, i, dx, dy;

    p = target_0200c3cc(target_021a2760, *(s16 *)(self + 0x51fa) + 0xe001d);
    font = self + 0x250c;
    for (j = 0; j < *(s32 *)(self + 0x1de28); j++) {
        for (k = 0; k < 11; k++)
            DECODE(&p);
        p++;
    }
    dx = (16 - INFO[0]) / 2;
    dy = 16 - INFO[1];
    for (k = 0; k < 11; k++) {
        int x0;
        u8 *btn;
        int g;
        u8 *bits;
        target_01ff82f0(self + 0x2894 + k * 0x28, 2, 2);
        while (*p == 0xa)
            p++;
        if ((p[0] == 0xe3 && p[1] == 0x80 && p[2] == 0x80) || p[0] == 0x20) {
            target_0200ea20(self + 0x7ce4 + k * 0x174, 0);
            target_0208a018(FONT, DECODE(&p));
            continue;
        }
        btn = self + 0x7ce4 + k * 0x174;
        target_0200ea20(btn, 1);
        g = target_0208a018(FONT, DECODE(&p));
        bits = target_021f1290(FONT, g);
        if (g == 0xffff || bits == 0) {
            target_0200ea20(btn, 0);
            continue;
        }
        {
            int gw = target_0208a060(FONT, g)[2];
            int ox = target_0208a060(FONT, g)[0] + (16 - gw) / 2;
            int y, bit;
            target_01ff8398(BG, 0);
            x0 = ox + dx;
            
            for (y = 0, bit = 0; y < INFO[1]; y++) {
                for (j = 0; j < INFO[0]; j++) {
                    if ((u8)(*bits << bit) & 0x80)
                        target_01ff89bc(BG, j + x0, dy + y, 1);
                    if (bit == 7) {
                        bit = 0;
                        bits++;
                    } else {
                        bit++;
                    }
                }
            }
            target_01ff87cc(self + 0x2894 + k * 0x28, 0x38, target_0200aa84(btn + 0xc8) << 7);
        }
    }
}
