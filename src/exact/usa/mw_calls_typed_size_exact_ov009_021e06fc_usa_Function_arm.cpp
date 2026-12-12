/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMenuEntrySelection ov009_021e06fc_usa_Function
#define SetControlVisibility target_0200ea20
#define gFont target_021a0a38
#define gMessageBank target_021a2760
#define GetSpriteTileNumber target_0200aa84
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define NNS_G2dTextCanvasInit target_0203734c
#define GetMessageString target_0200c3cc
#define HandleResourceChunk1AAlt target_0200bd84
#define DrawOrientedTaggedText target_0200bf04
#define SetEntryAnimation target_02011960
#define MemClear target_020b68d0
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
#include "src/guided_codegen/usa/prompt_char_canvas.h"

extern "C" {
extern u8 gFont[];
extern u8 gMessageBank[];
int GetSpriteTileNumber(void *);
void NNS_G2dCharCanvasInitForOBJ1D(CharCanvas *, u8 *, int, int, int);
void NNS_G2dTextCanvasInit(TextCanvas *, CharCanvas *, void *, int, int);
s8 *GetMessageString(void *, int);
void HandleResourceChunk1AAlt(void);
void DrawOrientedTaggedText(TextCanvas *, int, int, int, s8 *, void (*)(void), void *);
void SetEntryAnimation(void *, int, int);
void SetControlVisibility(void *, int);
void MemClear(void *, int);
}

struct Obj {
  u8 pad00[0x14];
  s16 x;
  s16 y;
  u8 pad18[0xc8 - 0x18];
  u8 cell[0x170 - 0xc8];
};

struct Self {
  u8 pad0[0xe6e0];
  Obj objs[17];
  u8 pad1[0x10018 - (0xe6e0 + 17 * 0x170)];
  u8 cell[4];
};

struct Metrics {
  s32 v[10];
};

extern "C" void DrawMenuEntrySelection(Self *self, int sel) {
  CharCanvas a;
  TextCanvas b;
  Metrics c;
  CharCanvas d;
  TextCanvas e;
  Metrics f;
  s32 g[4];
  CharCanvas h;
  TextCanvas i;
  Metrics j;
  CharCanvas k;
  TextCanvas l;
  Metrics m;
  int count;
  s8 *str;
  u8 *vramp;
#define vram ((u32)vramp)

  int t0 = GetSpriteTileNumber(self->objs[0].cell);
  vramp = (u8 *)0x6600000;
  NNS_G2dCharCanvasInitForOBJ1D(&a, (u8 *)(vram + t0 * 128), 0x14, 2, 4);
  a.methods->clear(&a, 0);
  NNS_G2dTextCanvasInit(&b, &a, gFont, 0, 1);
  DrawOrientedTaggedText(&b, 0, 4, 1, GetMessageString(gMessageBank, sel + 0x210400),
                  HandleResourceChunk1AAlt, &c);
  self->objs[0].x = ((u32)(0xa0 - c.v[2]) >> 1) + 0x80;

  count = 0;
  for (int n = 0; n < 4; n++) {
    str = GetMessageString(gMessageBank, n + (sel * 4 + 0x210200));
    if (str == 0 || *str == 0)
      break;
    NNS_G2dCharCanvasInitForOBJ1D(&d, (u8 *)(vram + GetSpriteTileNumber((u8 *)&self->objs[n + 9] + 0xc8) * 128), 6, 2, 4);
    d.methods->clear(&d, 0);
    NNS_G2dTextCanvasInit(&e, &d, gFont, 0, 1);
    DrawOrientedTaggedText(&e, 1, 4, 1, str, HandleResourceChunk1AAlt, &f);
    int v = (s16)f.v[1];
    if (v < 0)
      v = 0;
    if (v >= 0x14)
      v = 0x13;
    SetEntryAnimation(&self->objs[n + 5], 0, v);
    count++;
  }

  for (int n = 0; n < 4; n++) {
    if (n < count) {
      SetControlVisibility(&self->objs[n + 1], 1);
      SetControlVisibility(&self->objs[n + 9], 1);
      SetControlVisibility(&self->objs[n + 5], 1);
      SetControlVisibility(&self->objs[n + 13], 1);
    } else {
      SetControlVisibility(&self->objs[n + 1], 0);
      SetControlVisibility(&self->objs[n + 9], 0);
      SetControlVisibility(&self->objs[n + 5], 0);
      SetControlVisibility(&self->objs[n + 13], 0);
    }
  }

  MemClear(g, 0x10);
  for (int n = 0; n < count; n++) {
    str = GetMessageString(gMessageBank, n + (sel * 4 + 0x210000));
    if (str == 0 || *str == 0)
      continue;
    NNS_G2dCharCanvasInitForOBJ1D(&h, (u8 *)(vram + GetSpriteTileNumber(self->cell) * 128), 0x18, 0x10, 4);
    NNS_G2dTextCanvasInit(&i, &h, gFont, 0, 1);
    DrawOrientedTaggedText(&i, 5, 3, 1, str, HandleResourceChunk1AAlt, &j);
    g[n] = j.v[1];
  }

  int y = 2;
  NNS_G2dCharCanvasInitForOBJ1D(&k, (u8 *)(vram + GetSpriteTileNumber(self->cell) * 128), 0x18, 0x10, 4);
  k.methods->clear(&k, 0);
  NNS_G2dTextCanvasInit(&l, &k, gFont, 0, 0);
  for (int n = 0; n < count; n++) {
    str = GetMessageString(gMessageBank, n + (sel * 4 + 0x210000));
    if (g[n] < 2)
      y += 6;
    DrawOrientedTaggedText(&l, 5, y, 1, str, HandleResourceChunk1AAlt, &m);
    y = (g[n] - 1) * 0xb + y + 0x14;
    if (g[n] < 2)
      y += 5;
  }

  int yy = 0x48;
  for (int n = 0; n < count; n++) {
    self->objs[n + 13].y = yy;
    self->objs[n + 1].y = yy - 2;
    self->objs[n + 5].y = yy;
    self->objs[n + 9].y = yy - 3;
    if (g[n] < 2) {
      SetEntryAnimation(&self->objs[n + 13], 0, 0);
      yy += 0x1f;
    } else {
      SetEntryAnimation(&self->objs[n + 13], 0, g[n] - 2);
      yy += (g[n] - 2) * 0xb + 0x1f;
    }
  }
}