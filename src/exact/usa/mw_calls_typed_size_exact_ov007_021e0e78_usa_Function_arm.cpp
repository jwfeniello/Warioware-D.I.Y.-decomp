/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleRecordLabelTouch ov007_021e0e78_usa_Function
#define GetTouchPosition target_020059b4
#define PlaySoundEffect target_02005ba4
#define GetSpriteTileNumber target_0200aa84
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define SetRect_0203734c target_0203734c
#define DrawOrientedText target_020175e4
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define H(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define UH(p, o) (*(u16 *)((u8 *)(p) + (o)))

extern "C" {
u16 *GetTouchPosition(u8 *);
void PlaySoundEffect(u8 *, s32);
s32 GetSpriteTileNumber(u8 *);
void NNS_G2dCharCanvasInitForOBJ1D(u8 *, u32, s32, s32, s32);
void SetRect_0203734c(u8 *, u8 *, u8 *, s32, s32);
void DrawOrientedText(u8 *, s32, s32, s32, s32, u8 *);
void SetControlVisibility(u8 *, s32);
extern u8 target_020c97d8[];
extern u8 target_021a0a38[];
extern u8 target_021e5260[];
extern u8 target_021e5f02[];
extern u8 target_021e5f04[];
}

struct P2 { s32 v[2]; };
struct Pair { s32 a, b; };
struct S {
    u8 pad0[0x51fc];
    u8 ent[4];  // 0x51fc
    u8 pad5200[0x3de0];
    s16 h8fe0;  // 0x8fe0
    s16 h8fe2;  // 0x8fe2
    u8 pad8fe4[0xb0];
    u8 o9094[4];  // 0x9094
    u8 pad9098[0x98];
    u16 h9130;  // 0x9130
    u8 pad9132[0x1e];
    s16 h9150;  // 0x9150
    s16 h9152;  // 0x9152
    u8 pad9154[0x16e];
    s16 h92c2;  // 0x92c2
    u8 pad92c4[0x608c];
    u8 of350[4];  // 0xf350
    u8 padf354[0x88];
    u8 af3dc[4];  // 0xf3dc
    u8 padf3e0[0x1fa8];
    Pair pairs[180];  // 0x11388
    u8 pad11928[0x4];
    s32 w1192c;  // 0x1192c
    s32 w11930;  // 0x11930
    u8 pad11934[0xc];
    s32 w11940;  // 0x11940
    u8 pad11944[0x18];
    s32 w1195c;  // 0x1195c
    s32 w11960;  // 0x11960
    u8 pad11964[0x2d4];
    s32 w11c38;  // 0x11c38
    u8 b11c3c;  // 0x11c3c
    u8 pad11c3d[0x317];
    s32 w11f54;  // 0x11f54
    s32 w11f58;  // 0x11f58
    u8 pad11f5c[0x10];
    s32 w11f6c;  // 0x11f6c
    s32 w11f70;  // 0x11f70
    u8 pad11f74[0x70c8];
    s32 w1903c;  // 0x1903c
    s32 w19040;  // 0x19040
    s32 w19044;  // 0x19044
    u8 b19048;  // 0x19048
    u8 pad19049[0x7];
    u8 b19050;  // 0x19050
};
struct Wd {
    u8 pad0[0x16];
    s16 h16;  // 0x16
    u8 pad18[0x44];
    P2 p5c;  // 0x5c
    u8 pad64[0x10];
    P2 p74;  // 0x74
    u8 pad7c[0x40];
    u8 bbc;  // 0xbc
};
struct ObjA;
struct VT { void (*f0)(ObjA *); void (*f1)(ObjA *, s32); };
struct ObjA { u8 d[0x14]; VT *vt; };
typedef void (*VFunc)(u8 *, s32);

extern "C" void HandleRecordLabelTouch(S *s, Wd *w)
{
    u8 objA[24];
    u8 objB[16];
    P2 a2;
    P2 b2;
    if (s->w11930 != s->w1192c || s->w11c38 != 0 || s->b11c3c != 0)
        return;
    s32 x = *GetTouchPosition(target_020c97d8);
    s32 y = GetTouchPosition(target_020c97d8)[1];
    if (x < 8 || x > 0xf0 || y < 0x50 || y > 0xa0)
        return;
    a2.v[0] = W(target_021e5260, 0x100);
    a2.v[1] = W(target_021e5260, 0x104) - 0x70;
    w->p74 = a2;
    b2.v[0] = W(target_021e5260, 0xf8);
    b2.v[1] = W(target_021e5260, 0xfc) - 0x70;
    w->p5c = b2;
    s->b19050 = 1;
    PlaySoundEffect(s->of350, 0x32);
    s->w19044 = s->w1192c;
    s->w1903c = 0;
    s->w19040 = 0;
    s->w19040 = 0;
    s->b19048 = 0;
    s->w11f54 = x;
    s->w11f58 = y;
    s32 idx = s->w11940 + (w->bbc - 0x26);
    s->w11f6c = H(target_021e5f02, (idx + 0x12 - s->w11940) * 0x40);
    s->w11f70 = H(target_021e5f04, (idx + 0x12 - s->w11940) * 0x40);
    s->h8fe0 = (s16)s->w11f6c;
    s->h8fe2 = (s16)s->w11f70;
    s->h9130 = (s->h9130 & ~0xf000) | 0x1000;
    s->h9150 = (s16)s->w11f6c;
    s->h9152 = (s16)s->w11f70;
    s32 a = s->pairs[idx].a;
    s32 b = s->pairs[idx].b;
    s32 v = GetSpriteTileNumber(s->o9094);
    NNS_G2dCharCanvasInitForOBJ1D(objA, v * 0x80 + 0x6400000, 10, 2, 4);
    ((ObjA *)objA)->vt->f1((ObjA *)objA, 0);
    SetRect_0203734c(objB, objA, target_021a0a38, 0, 1);
    DrawOrientedText(objB, 0, 9, 1, 0x20a, s->af3dc + a * 0x32a + b * 0x2d);
    s->h92c2 = w->h16;
    for (s32 i = 0x2b; i < 0x2e; i++)
        SetControlVisibility((u8 *)s + 0x51fc + i * 0x170, 1);
    s->w1195c = idx;
    s->w11960 = -1;
}
