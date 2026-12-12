/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawTopFiveRankedMenuEntries ov002_021e78b4_usa_Function
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define GetRankedMenuRecord target_021eb42c
#define IsMenuRecordValid target_021eb548
#define SetAnimationActive target_0200ee2c
#define RefreshMenuEntryTextTables target_021eb9d4
#define SortMenuEntriesByScore target_021eb5e4
#define BuildTopFiveMenuEntries target_021eba74
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define NNS_G2dTextCanvasInit target_0203734c
#define QueueCanvasToVram target_01ff87cc
#define gFont target_021a0a38
/* NAMES END */
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef unsigned int u32;
struct Str { u8 d[0x14]; void **vt; };
struct Res { u8 d[0x10]; };
extern "C" {
void SetControlVisibility(void *, int);
void SetAnimationActive(void *, int);
int RefreshMenuEntryTextTables(void *);
void SortMenuEntriesByScore(void *, int, int);
void BuildTopFiveMenuEntries(void *, int, int);
u8 *GetRankedMenuRecord(void *, int, int, int);
int IsMenuRecordValid(void *, void *);
void SetEntryAnimation(void *, int, int);
void NNS_G2dCharCanvasInitForBG(Str *, u32, int, int, int);
void NNS_G2dTextCanvasInit(Res *, Str *, void *, int, int);
void target_021e8dd8(void *, Res *, void *, int);
void QueueCanvasToVram(void *, int, int);
extern u8 target_021ef7c0[];
extern u8 gFont[];
}
struct V { u32 v[2]; };
struct Cell { u8 d[0x170]; };
struct Rec { s8 a; s8 b; u16 h; u8 pad[0x2c]; };
struct Self {
    u8 pad0[0x2688];
    u8 f2688[4];
    u32 f268c;
    u8 pad1[0x275c - 0x2690];
    u8 f275c[0x5c];
    V f27b8;
    u8 pad2[0x2834 - 0x27c0];
    Cell cells[15];
    u8 pad3[0x2dc84 - 0x3dc4];
    Rec recs[5];
};
#define T(o) (*(u32 *)(target_021ef7c0 + (o)))

extern "C" void DrawTopFiveRankedMenuEntries(Self *self)
{
    SetControlVisibility(self->f275c, 1);
    SetAnimationActive(self->f275c, 1);
    V v;
    v.v[0] = T(0x1b8);
    v.v[1] = T(0x1bc) - 0x70;
    self->f27b8 = v;
    for (;;) {
        if (!RefreshMenuEntryTextTables(self)) break;
        SortMenuEntriesByScore(self, 0, 0);
    }
    BuildTopFiveMenuEntries(self, 0, 0);
    u32 sel = 0;
    u32 prev = 0;
    for (int i = 0; i < 5; i++) {
        u8 *e = GetRankedMenuRecord(self, 0, 0, i);
        int i10 = i + 10;
        int i5 = i + 5;
        if (!IsMenuRecordValid(self, e)) {
            SetControlVisibility(&self->cells[i10], 0);
            SetControlVisibility(&self->cells[i], 0);
            SetControlVisibility(&self->cells[i5], 0);
            continue;
        }
        u16 h = *(u16 *)(e + 2);
        if (h != prev) { prev = h; sel = (u8)i; }
        SetControlVisibility(&self->cells[i10], 1);
        SetEntryAnimation(&self->cells[i10], 0, sel);
        SetControlVisibility(&self->cells[i], 1);
        SetEntryAnimation(&self->cells[i], (s8)e[0], 0);
        u8 sel2 = 0;
        u16 prev2 = 0;
        int mark = sel2;
        for (int j = 0; j < 5; j++) {
            Rec *o = &self->recs[j];
            if (!IsMenuRecordValid(self, o)) continue;
            u16 h2 = o->h;
            if (h2 != prev2) { prev2 = h2; sel2 = j & 0xff; }
            if (o->a == (s8)e[0] && o->b == (s8)e[1]) {
                if (sel > sel2) mark = 2;
                else if (sel == sel2) mark = 1;
                break;
            }
        }
        SetEntryAnimation(&self->cells[i5], 0, mark);
    }
    Str s;
    Res r;
    NNS_G2dCharCanvasInitForBG(&s, self->f268c, 0x17, 0x11, 4);
    NNS_G2dTextCanvasInit(&r, &s, gFont, 0, 0);
    ((void (*)(Str *, int))s.vt[1])(&s, 0);
    for (int k = 0; k < 5; k++) target_021e8dd8(self, &r, GetRankedMenuRecord(self, 0, 0, k), k);
    QueueCanvasToVram(self->f2688, 0x27, 0x20);
}
