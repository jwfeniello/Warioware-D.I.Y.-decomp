typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef short s16;

struct Pair { u32 a, b; };

extern "C" {
extern s32 *target_021cb850;
extern s32 *target_021a2ba4;
extern Pair target_020bfc00;
s32 target_02031200(s32 *a, s32 *b, s32 c);
s32 target_02031458(s32 *a, s32 *b, s32 c);
void target_02011960(void *p, int a, int b);
void target_0200ea20(void *p, int on);
void target_0200aa2c(void *p, s16 v);
void target_0200ef44(void *p, int a, int b);
void target_0200f084(void *p, int a, int b, int c, int d);
void target_0200e360(void *p);
void target_0200ee5c(void *p, int a, Pair v);
}

#define FLD(p, off, T) (*(T *)((u8 *)(p) + (off)))

extern "C" void ov017_021ff0c4_usa_UpdateCounterDisplay(u8 *self, int a1, int a2, int a3, int a4)
{
    s32 n, cnt, v;

    n = target_02031200(target_021cb850, target_021a2ba4, FLD(self, 0xfbd0, s32));
    cnt = target_02031458(target_021cb850, target_021a2ba4, FLD(self, 0xfbd0, s32));
    target_02011960(self + 0xa358, 0, (cnt >= 1 && a4 == 0) ? cnt - 1 : 4);
    if (n == 0) n = FLD(self, 0xfbcc, s32);
    if (a4 != 0) n = FLD(self, 0xfbcc, s32) * cnt;
    target_0200ea20(self + 0xa358, n != 0);
    target_0200ea20(self + 0xa4c8, n != 0);
    target_0200ea20(self + 0xa638, n != 0);
    target_0200ea20(self + 0xa7a8, n != 0);
    if (n != 0) {
        v = (cnt == 1 && a4 == 0) ? 0 : 0xb;
        FLD(self, 0xa500, u16) = v;
        FLD(self, 0xa670, u16) = v;
        FLD(self, 0xa7e0, u16) = v;
        target_0200aa2c(self + 0xa590, (s16)(n % 10 + 0xa9));
        target_0200aa2c(self + 0xa700, (s16)(n / 10 % 10 + 0xa9));
        target_0200aa2c(self + 0xa870, (s16)(n / 100 % 10 + 0xa9));
        target_0200ea20(self + 0xa4c8, 1);
        target_0200ea20(self + 0xa638, n >= 10);
        target_0200ea20(self + 0xa7a8, n >= 100);
    }
    if (a2 != 0) {
        target_0200ef44(self + 0xa280, 0, a1);
        target_0200f084(self + 0xa280, 0x48, a1, 8, 4);
        target_0200e360(self + 0xa280);
    }
    target_0200ee5c(self + 0xa280, a3, target_020bfc00);
}
