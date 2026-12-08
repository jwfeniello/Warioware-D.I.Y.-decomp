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

struct Entry {
    u8 pad[0x38];
    s16 a, b;
    u8 rest[0xd8 - 0x3c];
};

#define SND(v) target_02005ba4(self + 0x2b64, (v))

extern "C" int ov017_021ede5c_usa_Function(u8 *self, u8 *p)
{
    void **gp = (void **)&target_021cb850;
    s32 v = *(s32 *)(p + 0xc);
    int n = v >> 12;
    int base = target_0203135c(*gp);
    int total = target_0203127c(*gp, target_021a2bcc);
    int cnt;


    if (total >= n && (n & 1))
        SND(0x27);
    u8 *w = target_021a0ae4;
    if (n > total)
        n = total;
    target_02008fe0(w, 3, 5, self + 0x2b50);
    target_02037ad4(w, 9, 7, base + n, 3, 0xf);
    target_02037970(w, 0x11, 7, total - n, 3, 0xf);
    target_02037970(w, 0x19, 7, base + total, 3, 0xf);
    if (*(s32 *)(p + 0xc) >= ((total + 0x1e) << 12)) {
        SND(0xa9);
        cnt = target_02031458(*gp, target_021a2bcc, target_021a2c8c);
        if (self[0x1cda8] == 0 && target_021a2c88 != cnt - 1) {
            Entry *e = (Entry *)(self + 0xeff8);
            for (int i = target_021a2c88; i < cnt - 1;) {

                int k = i + 1;
                e[i].a = e[k].a;
                e[i].b = e[k].b;
                i = k;
            }
        }
        u8 *a = self + 0x1ce40;
        for (int i = target_021a2c88; i < cnt - 1; i++) {

            int k = i + 1;
            u8 *next = a + (k << 8);
            u8 *cur = a + (i << 8);
            int j;
            for (j = 0; j < 2; j++)
                target_02012c1c(cur + (j << 7), next + (j << 7));
            target_02012c1c(self + 0x1d440 + (i << 7), cur + (*(s32 *)(self + 0x1dd40) << 7));
            target_020168f8(self + 0x1ce04 + i * 12);
            target_02012c1c(self + 0x1d6c0 + (i << 7), self + 0x1d6c0 + (k << 7));
        }
        target_02030404(*gp, target_021a2bcc, target_021a2c8c, target_021a2c88);
        if (target_021a2c88 == cnt - 1)
            target_021a2c88 = target_021a2c88 - 1;
        if (target_02031458(*gp, target_021a2bcc, target_021a2c8c) == 1) {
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
    return 0;
}
