typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

struct Pair8 {
    u32 a;
    u32 b;
};

extern "C" {
void target_021e751c(u8 *self);
void target_021e9fe4(u8 *self, int a, int b, Pair8 p);
void target_021ea6d4(u8 *self, u8 *p);
void target_0200ea20(u8 *p, int v);
int target_021e9774(u8 *self, int idx);
void target_02011960(u8 *p, int v, int w);
int target_0202a41c(u8 *save, int a, int idx);
void target_021e9494(u8 *self, int arg);
void target_0200e360(u8 *p);
int target_02034e88(u8 *p);
void *target_0200c3cc(u8 *p, u32 id);
void target_02043ae4(u8 *p, void *r);
int target_0202a48c(u8 *save, int a, int idx);
void target_0200f274(u8 *p, int v);

extern Pair8 target_020bfc00;
extern u8 target_021a2d24[];
extern u8 target_021cc990[];
extern u8 target_021a2760[];
extern u8 target_021ef7c0[];
}

#define SAVE target_021a2d24
#define CFG target_021ef7c0
#define B(off) (*(u8 *)(self + (off)))
#define W(off) (*(s32 *)(self + (off)))
#define TILE(i) (self + 0xb044 + (i) * 0x170)
#define TILEFLAG(i) (self + 0xd5a4 + (i) * 0x170)
#define STATE W(0x2dc4c)

extern "C" void ov002_021e907c_usa_OpenRecordTileMenu(u8 *self, int arg)
{
    int i;
    int any = 0;

    target_021e751c(self);
    target_021e9fe4(self, 1, 7, target_020bfc00);
    target_021ea6d4(self, self + 0x1062c);
    target_0200ea20(self + 0xaf6c, 1);

    for (i = 0; i < 22; i++) {
        u8 v = SAVE[0x2a82 + i];
        int forced;
        B(0x2dc54 + i) = v >= 1;
        forced = v == 2;
        if (forced)
            forced = target_021e9774(self, i) == 0;
        target_02011960(TILE(i), forced ? 1 : v, 0);
        target_0200ea20(TILEFLAG(i), v == 1);
    }

    for (i = 9; i <= 13; i++) {
        u8 *p = self + 0x2dc54 + i;
        int j;
        *p = 0;
        for (j = 0; j < 18; j++) {
            if (target_0202a41c(SAVE, 0, j + (i - 9) * 18) != 0) {
                *p = 1;
                any = 1;
                break;
            }
        }
        target_02011960(TILE(i), *p ? 2 : 1, 0);
        target_0200ea20(TILEFLAG(i), 0);
    }

    for (i = 14; i <= 17; i++) {
        B(0x2dc54 + i) = any;
        target_02011960(TILE(i), any ? 2 : 1, 0);
        target_0200ea20(TILEFLAG(i), 0);
    }

    for (i = 18; i <= 21; i++) {
        if (((B(0xb064 + i * 0x170) >> 3) & 1) == 0)
            target_0200ea20(TILEFLAG(i), 0);
    }

    target_021e9494(self, arg);
    target_0200e360(self + 0xcfe4);
    target_0200e360(self + 0x10c2c);
    target_0200e360(self + 0x10d9c);
    target_0200e360(self + 0x10f0c);

    if (target_02034e88(target_021cc990)) {
        void *r = target_0200c3cc(target_021a2760, 0x50034);
        target_02043ae4(self + 0x23e8, r);
    }

    STATE = 0;
    if (SAVE[0x2a87] == 0) {
        int ok = 1;
        for (i = 0; i < 90; i++) {
            if (target_0202a48c(SAVE, 0, i) == 0 || target_0202a48c(SAVE, 0, i) == 3) {
                ok = 0;
                break;
            }
        }
        if (ok)
            STATE = 5;
    } else if (SAVE[0x2a88] == 0) {
        if (*(u16 *)(SAVE + 0x2ab6) >= *(s32 *)(CFG + 4))
            STATE = 6;
    } else if (((B(0x2dc53) >> 3) & 1) == 0) {
        if (*(u16 *)(SAVE + 0x2abc) >= *(s32 *)(CFG + 0))
            STATE = 0x12;
    }

    if (STATE != 0) {
        target_0200f274(self + 0x38, 0x10);
        W(0xec) = *(s32 *)(CFG + 0xd8);
        W(0xf0) = *(s32 *)(CFG + 0xdc) - 0x70;
        B(0x58) |= 0x80;
    }
}
