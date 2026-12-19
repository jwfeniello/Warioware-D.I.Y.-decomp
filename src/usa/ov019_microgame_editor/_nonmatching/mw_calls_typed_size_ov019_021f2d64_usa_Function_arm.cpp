/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawObjectRulesText ov019_021f2d64_usa_Function
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define DrawConditionDescription target_021f3fd4
#define DrawActionDescription target_021f4abc
#define SetControlVisibility target_0200ea20
#define gSaveWriteRecord target_021cb850
#define CopyClampedBufferRange target_01ff8488
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define InitTextStringBuffer target_0200c034
#define FreeTextStringBuffer target_0200c05c
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define NNS_G2dTextCanvasInit target_0203734c
#define CountRuleConditions target_0202dde8
#define CountRuleActions target_0202de40
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

#define S32(b, o) (*(s32 *)((u8 *)(b) + (o)))
#define CUR (S32(self, 0x2b860))
#define LIST (self + 0x2578)
#define PAGE(entry) ((u8 *)gSaveWriteRecord + 0xbb89 + S32(self, 0x2b768) * 0x2d0 + (entry) * 0x78)
#define ROW(n, v) CopyClampedBufferRange(LIST, (n) * 0x380, S32(self, 0x2504), (v), 0x380)

extern "C" {
extern u8 *gSaveWriteRecord;
extern u8 target_021a0a50[];
extern u8 gMessageBank[];
void SetControlVisibility(void *p, s32 v);
s32 DrawConditionDescription(void *self, s32 mode, void *item, void *r3, void *a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9);
s32 DrawActionDescription(void *self, s32 mode, void *item, s32 page, void *a4, void *a5, s32 a6, s32 a7, s32 a8, s32 a9);
void InitCanvasSurface(void *list, s32 a, s32 b);
void FillCanvas(void *list, s32 a);
void InitTextStringBuffer(void *p);
void FreeTextStringBuffer(void *p);
void NNS_G2dCharCanvasInitForBG(void *out, s32 a, s32 b, s32 c, s32 d);
void NNS_G2dTextCanvasInit(void *out, void *in, void *c, s32 d, s32 e);
void CopyClampedBufferRange(void *list, s32 a, s32 b, s32 c, s32 d);
s32 CountRuleConditions(void *p);
s32 CountRuleActions(void *p);
s32 GetMessageString(void *t, s32 id);

/* Draws the object view's rule list: all six rules of the object (Start and
 * AI 1-5), each with its icon and its conditions and actions as sentences,
 * into a canvas as high as the text. The panel scrolls over it. */
void DrawObjectRulesText(u8 *self)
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
            total += DrawConditionDescription(self, 0, page + j * 8, 0, 0, 0, 0, 0, 0, 0);
        for (j = 0; j < 6; j++)
            total += DrawActionDescription(self, 0, page + 0x30 + j * 0xc, i, 0, 0, 0, 0, 0, 0);
        total += 4;
    }
    {
        s32 lim = S32(self, 0x2b864) + S32(self, 0x2b868);
        if (total < lim)
            total = lim;
    }
    InitCanvasSurface(LIST, 0x1c, total);
    FillCanvas(LIST, 0);
    InitTextStringBuffer(buf5c);
    NNS_G2dCharCanvasInitForBG(buf44, S32(self, 0x257c), 0x1c, total, 4);
    NNS_G2dTextCanvasInit(buf34, buf44, target_021a0a50, 0, 6);
    {
        s32 n = CUR;
        CUR = n + 1;
        ROW(n, 0);
    }

    for (i = 0; i < 6; i++) {
        u8 *page = PAGE(i);
        s32 count = CountRuleConditions(page);
        s32 a, b, k;
        CountRuleActions(page);
        a = 0;
        for (j = 0; j < 6; j++)
            a += DrawConditionDescription(self, 0, page + j * 8, 0, 0, 0, 0, 0, 0, 0);
        b = 0;
        for (j = 0; j < 6; j++)
            b += DrawActionDescription(self, 0, page + 0x30 + j * 0xc, i, 0, 0, 0, 0, 0, 0);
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
            s32 s0 = GetMessageString(gMessageBank, 0x140150);
            s32 s1 = GetMessageString(gMessageBank, 0x140150);
            if (j == count - 1) {
                s0 = GetMessageString(gMessageBank, 0x1401a3);
                s1 = GetMessageString(gMessageBank, 0x1401a4);
            }
            CUR += DrawConditionDescription(self, 1, page + j * 8, buf34, LIST, 8, pos, 0, s0, s1);
        }
        {
            s32 xo = a ? 0xc : 8;
            for (j = 0; j < 6; j++) {
                s32 pos = xo + (CUR << 3);
                s32 s1 = GetMessageString(gMessageBank, 0x1400f3);
                CUR += DrawActionDescription(self, 1, page + 0x30 + j * 0xc, i, buf34, LIST, 8, pos, 0, s1);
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
