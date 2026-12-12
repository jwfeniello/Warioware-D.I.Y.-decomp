/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetMessageString target_0200c3cc
#define DrawCommandDescription target_021f4abc
#define SetControlVisibility target_0200ea20
#define CopyClampedBufferRange target_01ff8488
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define InitTextStringBuffer target_0200c034
#define FreeTextStringBuffer target_0200c05c
#define DrawTextDefaultFont target_0208b098
#define SetRect_0203734c target_0203734c
#define CountActiveRuleEntries_0202dde8 target_0202dde8
#define CountActiveRuleEntries target_0202de40
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

#define S32(b, o) (*(s32 *)((u8 *)(b) + (o)))
#define CUR (S32(self, 0x2b860))
#define LIST (self + 0x2578)
#define PAGE(entry) ((u8 *)target_021cb850 + 0xbb89 + S32(self, 0x2b768) * 0x2d0 + (entry) * 0x78)
#define ROW(n, v) CopyClampedBufferRange(LIST, (n) * 0x380, S32(self, 0x2504), (v), 0x380)

extern "C" {
extern u8 *target_021cb850;
extern u8 target_021a0a50[];
extern u8 target_021a2760[];
void SetControlVisibility(void *p, s32 v);
s32 target_021f3fd4(void *self, s32 mode, void *item, void *r3, void *a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9);
s32 DrawCommandDescription(void *self, s32 mode, void *item, s32 page, void *a4, void *a5, s32 a6, s32 a7, s32 a8, s32 a9);
void InitCanvasSurface(void *list, s32 a, s32 b);
void FillBufferRange(void *list, s32 a);
void InitTextStringBuffer(void *p);
void FreeTextStringBuffer(void *p);
void DrawTextDefaultFont(void *out, s32 a, s32 b, s32 c, s32 d);
void SetRect_0203734c(void *out, void *in, void *c, s32 d, s32 e);
void CopyClampedBufferRange(void *list, s32 a, s32 b, s32 c, s32 d);
s32 CountActiveRuleEntries_0202dde8(void *p);
s32 CountActiveRuleEntries(void *p);
s32 GetMessageString(void *t, s32 id);

void ov019_021f2d64_usa_Function(u8 *self)
{
    u8 buf5c[0x4c];
    u8 buf44[0x18];
    u8 buf34[0x10];
    s32 i, j, total;

    S32(self, 0x2b858) = 0;
    S32(self, 0x2b85c) = 0;
    S32(self, 0x2b860) = 0;
    S32(self, 0x2b864) = 0xb;
    S32(self, 0x2b868) = 0x15;
    SetControlVisibility(self + 0x118c8, 0);
    SetControlVisibility(self + 0x11b10, 0);

    total = 4;
    for (i = 0; i < 6; i++) {
        u8 *page = PAGE(i);
        for (j = 0; j < 6; j++)
            total += target_021f3fd4(self, 0, page + j * 8, 0, 0, 0, 0, 0, 0, 0);
        for (j = 0; j < 6; j++)
            total += DrawCommandDescription(self, 0, page + 0x30 + j * 0xc, i, 0, 0, 0, 0, 0, 0);
        total += 4;
    }
    {
        s32 lim = S32(self, 0x2b864) + S32(self, 0x2b868);
        if (total < lim)
            total = lim;
    }
    InitCanvasSurface(LIST, 0x1c, total);
    FillBufferRange(LIST, 0);
    InitTextStringBuffer(buf5c);
    DrawTextDefaultFont(buf44, S32(self, 0x257c), 0x1c, total, 4);
    SetRect_0203734c(buf34, buf44, target_021a0a50, 0, 6);
    {
        s32 n = CUR;
        CUR = n + 1;
        ROW(n, 0);
    }

    for (i = 0; i < 6; i++) {
        u8 *page = PAGE(i);
        s32 count = CountActiveRuleEntries_0202dde8(page);
        s32 a, b, k;
        CountActiveRuleEntries(page);
        a = 0;
        for (j = 0; j < 6; j++)
            a += target_021f3fd4(self, 0, page + j * 8, 0, 0, 0, 0, 0, 0, 0);
        b = 0;
        for (j = 0; j < 6; j++)
            b += DrawCommandDescription(self, 0, page + 0x30 + j * 0xc, i, 0, 0, 0, 0, 0, 0);
        k = i * 3;
        b = a + b;
        ROW(CUR, (k + 1) << 10);
        ROW(CUR + 1, (k + 2) << 10);
        ROW(CUR + 2, ((i + 1) * 3) << 10);
        ROW(CUR + 3 + b, 0xb000);
        if (b == 0) {
            CUR += 4;
            continue;
        }
        for (j = 0; j < b; j++)
            ROW(CUR + 3 + j, 0xa000);
        if (a != 0)
            ROW(CUR + 2 + a, 0xac00);
        CUR += 2;
        for (j = 0; j < 6; j++) {
            s32 pos = (CUR << 3) + 5;
            s32 s0 = GetMessageString(target_021a2760, 0x140150);
            s32 s1 = GetMessageString(target_021a2760, 0x140150);
            if (j == count - 1) {
                s0 = GetMessageString(target_021a2760, 0x1401a3);
                s1 = GetMessageString(target_021a2760, 0x1401a4);
            }
            CUR += target_021f3fd4(self, 1, page + j * 8, buf34, LIST, 8, pos, 0, s0, s1);
        }
        {
            s32 xo = a ? 0xc : 8;
            for (j = 0; j < 6; j++) {
                s32 pos = xo + (CUR << 3);
                s32 s1 = GetMessageString(target_021a2760, 0x1400f3);
                CUR += DrawCommandDescription(self, 1, page + 0x30 + j * 0xc, i, buf34, LIST, 8, pos, 0, s1);
            }
        }
        CUR += 2;
    }
    while (CUR < S32(self, 0x2b864) + S32(self, 0x2b868) - 1) {
        ROW(CUR, 0);
        CUR += 1;
    }
    {
        s32 n = CUR;
        CUR = n + 1;
        ROW(n, 0);
    }
    FreeTextStringBuffer(buf5c);
}
}
