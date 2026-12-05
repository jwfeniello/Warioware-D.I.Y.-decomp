typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
void target_01ff8398(u8 *bg, int v);
void target_01ff842c(u8 *bg, int a, int b, int c, int d, int e);
void target_01ff89bc(u8 *bg, int x, int y, int v);
int target_01ff8a38(u8 *bg, int x, int y);
int target_0202ccb8(u8 *img, int x, int y, int d);

extern int target_021a2c94;
extern u32 target_021a2bb4;
extern s16 target_021a2b78;
}

#define FLIP (self[0x1ddfc] != 0)
#define CELLS (self + 0x1de54)

#define LOOP_A(Y, X, SX, SY)                                                   \
    for (Y = 0; Y < 16; Y++) {                                                \
        for (X = 0; X < 16; X++) {                                            \
            int v = target_0202ccb8(img + 4, (SX), (SY), 2);                  \
            CELLS[y * 16 + x] = v;                                            \
            target_01ff89bc(self + 0x2574, x + 8, y + 8, v);                  \
        }                                                                     \
    }

#define LOOP_B(Y, X, SX, SY)                                                   \
    for (Y = 0; Y < 16; Y++) {                                                \
        for (X = 0; X < 16; X++) {                                            \
            int v = target_01ff8a38(self + 0x2524, (SX) + row * 16,           \
                                    (SY) + (int)idx * 16) & 0xff;             \
            CELLS[y * 16 + x] = v;                                            \
            target_01ff89bc(self + 0x2574, x + 8, y + 8, v);                  \
        }                                                                     \
    }

extern "C" void ov017_021efc38_usa_Function(u8 *self, s32 arg)
{
    int x, y;
    int k;
    u32 idx;
    s32 half;

    *(u16 *)(self + 0x1de50) = 0x10;
    *(u16 *)(self + 0x1de52) = 0x10;
    *(u8 **)(self + 0x1de4c) = self + 0x1de54;
    target_01ff8398(self + 0x2574, 0);
    target_01ff842c(self + 0x2574, 6, 6, 0x14, 0x14, 1);

    k = (target_021a2c94 == 2 || target_021a2c94 == 5) ? 1 : 2;
    half = *(s32 *)(self + 0x2534);
    idx = target_021a2bb4;
    if (idx >= ((u32)half >> 1) - k) {
        int kk = (target_021a2c94 == 2 || target_021a2c94 == 5) ? 1 : 2;
        int r = target_021a2b78 + (int)(idx - (half / 2 - kk)) * 14;
        u8 *img = *(u8 **)(self + 0x251c) + r * 128;
        switch (*(s32 *)(self + 0x1de00)) {
        case 0:
            LOOP_A(y, x, FLIP ? 15 - x : x, y);
            break;
        case 1:
            LOOP_A(y, x, FLIP ? 15 - y : y, 15 - x);
            break;
        case 2:
            LOOP_A(y, x, FLIP ? x : 15 - x, 15 - y);
            break;
        case 3:
            LOOP_A(y, x, FLIP ? y : 15 - y, x);
            break;
        }
    } else {
        int row = target_021a2b78;
        switch (*(s32 *)(self + 0x1de00)) {
        case 0:
            LOOP_B(y, x, FLIP ? 15 - x : x, y);
            break;
        case 1:
            LOOP_B(y, x, FLIP ? 15 - y : y, 15 - x);
            break;
        case 2:
            LOOP_B(y, x, FLIP ? x : 15 - x, 15 - y);
            break;
        case 3:
            LOOP_B(y, x, FLIP ? y : 15 - y, x);
            break;
        }
    }
    self[0x1ddec] = 1;
    *(s32 *)(self + 0x1ddf0) = arg;
}
