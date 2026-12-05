typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
int target_0203135c(void *m);
int target_0203127c(void *m, int a);
int target_02031458(void *m, int a, int b);
void target_02030404(void *m, int a, int b, int c);
void target_02005ba4(u8 *p, int v);
void target_02008fe0(void *w, int a, int b, u8 *c);
void target_02037ad4(void *w, int x, int y, int v, int s0, int s1);
void target_02037970(void *w, int x, int y, int v, int s0, int s1);
void target_02012c1c(u8 *dst, u8 *src);
void target_020168f8(u8 *p);
void target_021f2aa4(u8 *self);
void target_021f3720(u8 *self);
void target_021f37f0(u8 *self);
void target_021f388c(u8 *self, int v);
void target_021f3944(u8 *self);
void target_021f39f8(u8 *self);
void target_021f3ae8(u8 *self, int v);
void target_021f34a4(u8 *self);
void target_021f4238(u8 *self);

extern void *target_021cb850;
extern int target_021a2bcc;
extern int target_021a2c8c;
extern int target_021a2c88;
extern u8 target_021a0ae4[];
}

#define SND(v) target_02005ba4(self + 0x2b64, (v))
#define S16AT(i, off) (*(s16 *)(self + 0xeff8 + (i) * 0xd8 + (off)))

extern "C" int ov017_021ede5c_usa_Function(u8 *self, u8 *p)
{
    s32 v = *(s32 *)(p + 0xc);
    int n = v >> 12;
    int base = target_0203135c(target_021cb850);
    int total = target_0203127c(target_021cb850, target_021a2bcc);
    int cnt;
    int i;

    if (total >= (v >> 12) && (n & 1))
        SND(0x27);
    if (n > total)
        n = total;
    target_02008fe0(target_021a0ae4, 3, 5, self + 0x2b50);
    target_02037ad4(target_021a0ae4, 9, 7, base + n, 3, 0xf);
    target_02037970(target_021a0ae4, 0x11, 7, total - n, 3, 0xf);
    target_02037970(target_021a0ae4, 0x19, 7, base + total, 3, 0xf);
    if (*(s32 *)(p + 0xc) < ((total + 0x1e) << 12))
        return 0;

    SND(0xa9);
    cnt = target_02031458(target_021cb850, target_021a2bcc, target_021a2c8c);
    if (self[0x1cda8] == 0 && target_021a2c88 != cnt - 1) {
        for (i = target_021a2c88; i < cnt - 1; i++) {
            S16AT(i, 0x38) = S16AT(i + 1, 0x38);
            S16AT(i, 0x3a) = S16AT(i + 1, 0x3a);
        }
    }
    for (i = target_021a2c88; i < cnt - 1; i++) {
        u8 *a = self + 0x1ce40;
        u8 *cur = a + (i << 8);
        int j;
        for (j = 0; j < 2; j++)
            target_02012c1c(cur + (j << 7), a + ((i + 1) << 8) + (j << 7));
        target_02012c1c(self + 0x1d440 + (i << 7), cur + (*(s32 *)(self + 0x1dd40) << 7));
        target_020168f8(self + 0x1ce04 + i * 12);
        target_02012c1c(self + 0x1d6c0 + (i << 7), self + 0x1d6c0 + ((i + 1) << 7));
    }
    target_02030404(target_021cb850, target_021a2bcc, target_021a2c8c, target_021a2c88);
    if (target_021a2c88 == cnt - 1)
        target_021a2c88 = target_021a2c88 - 1;
    if (target_02031458(target_021cb850, target_021a2bcc, target_021a2c8c) == 1) {
        if (self[0x1cdaa] != 0)
            self[0x1cdaa] = 0;
    }
    target_021f2aa4(self);
    target_021f3720(self);
    target_021f37f0(self);
    target_021f388c(self, 1);
    target_021f3944(self);
    target_021f39f8(self);
    target_021f3ae8(self, 0);
    target_021f34a4(self);
    target_021f4238(self);
    return 1;
}
