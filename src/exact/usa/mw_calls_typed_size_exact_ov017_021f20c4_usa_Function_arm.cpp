typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
void target_01ff82f0(u8 *bg, int a, int b);
int target_01ff8a38(u8 *bg, int x, int y);
void target_01ff89bc(u8 *bg, int x, int y, int v);
void target_01ff87cc(u8 *bg, int a, int b);
int target_0200aa84(u8 *p);
int target_0202ccb8(u8 *img, int x, int y, int d);

extern int target_021a2c94;
}

struct Obj { u8 pad[0xc8]; u8 f[0xac]; };

#define K ((target_021a2c94 == 2 || target_021a2c94 == 5) ? 1 : 2)
#define ROW (*(u32 *)(self + 0x1ddf4))
#define HALF (*(u32 *)(self + 0x2534))

#define BODY(GETA)                                                            \
    do {                                                \
        u8 *bg = self + 0x2664 + i * 0x28;                                    \
        int x, y;                                                             \
        target_01ff82f0(bg, 2, 2);                                            \
        for (y = 0; y < 16; y++) {                                            \
            for (x = 0; x < 16; x++) {                                        \
                int a = GETA;                                                 \
                int c = target_01ff8a38(self + 0x2524, x + 0xf0,              \
                                        y + (int)(ROW << 4));                 \
                if (c == 0xe) {                                               \
                    if (a == 0)                                               \
                        a = 0xe;                                              \
                    target_01ff89bc(bg, x, y, a);                             \
                } else {                                                      \
                    target_01ff89bc(bg, x, y, c);                             \
                }                                                             \
            }                                                                 \
        }                                                                     \
        target_01ff87cc(bg, 0x38,                                             \
                        target_0200aa84(&((Obj *)(self + 0x6634) + i)->f[0]) << 7); \
    } while (++i < 14);

extern "C" void ov017_021f20c4_usa_Function(u8 *self)
{
    int i;
    int k = K;

    i = 0;
    if (ROW < (HALF >> 1) - k) {
        BODY(target_01ff8a38(self + 0x2524, x + (i << 4), y + (int)(ROW << 4)));
    } else {
        BODY(target_0202ccb8(*(u8 **)(self + 0x251c) +
                                 ((ROW - ((HALF >> 1) - K)) * 14 + i) * 128 + 4,
                             x, y, 2));
    }
}
