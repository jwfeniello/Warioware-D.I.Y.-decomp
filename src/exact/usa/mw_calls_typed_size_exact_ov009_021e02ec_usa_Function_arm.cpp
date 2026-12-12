/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMenuListScrollAnimation ov009_021e02ec_usa_Function
#define gScreens target_020c94f4
#define DrawTaggedEntryLabel target_021e0dcc
#define SetControlVisibility target_0200ea20
#define DrawMenuEntrySelection target_021e06fc
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define AdvanceSequenceCounter target_02001c50
#define SetWidgetSpritePriority target_0200a90c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define InterpolateQuadratic target_0200c4e8
#define StartInterpolationReversed target_0200c558
/* NAMES END */
typedef unsigned char u8;
typedef short s16;
typedef int s32;

extern "C" {
extern u8 gScreens[];
extern u8 gSaveManager[];
extern u8 target_021a5855[];
extern u8 target_021a58d5[];
struct CAD { u8 pad[0xb08]; u8 f; }; extern CAD gSaveManagerHigh;
void AdvanceSequenceCounter(void *, int);
void DrawTaggedEntryLabel(u8 *, int);
void SetControlVisibility(void *, int);
void SetWidgetSpritePriority(void *);
void MoveWidgetToAbsolutePositionAlt(void *, int, int, int, int);
int InterpolateQuadratic(int, int, int, int, int);
int StartInterpolationReversed(int, int, int, int, int);
void DrawMenuEntrySelection(u8 *, int);
}

#define W(o) (*(s32 *)(self + (o)))
#define H(o) (*(s16 *)(self + (o)))
#define B(o) (*(u8 *)(self + (o)))

extern "C" void UpdateMenuListScrollAnimation(u8 *self) {
  int i;
  int r4;
  int r5;
  int vb = *(s32 *)(*(u8 **)self - 0xc);
  AdvanceSequenceCounter(self + 0x11244, *(s32 *)(self + vb + 0x1c));
  switch (W(0x11244)) {
  case 0:
    for (i = 0; i < 0x80; i++) {
      if (*(self + i + 0x24e8) == 0) {
        DrawTaggedEntryLabel(self, i);
        break;
      }
    }
    if (W(0x11250) > 0x78000)
      W(0x11248) = 1;
    break;
  case 1: {
    for (i = 0; i < 0x80; i++) {
      if (*(self + i + 0x24e8) == 0)
        DrawTaggedEntryLabel(self, i);
    }
    int v = (12 - W(0x11250) / 4096) * 0x155;
    if (v < 1) {
      SetControlVisibility(self + 0x10ff8, 0);
      v = 1;
    }
    W(0x110d0) = v;
    SetWidgetSpritePriority(self + 0x110c0);
    if (W(0x11250) > 0x10000) {
      SetControlVisibility(self + 0x10db0, 0);
      *(s32 *)(gScreens + 0x10) = 0x13;
      W(0x11248) = 2;
      W(0x1125c) = 0;
      for (i = 0; i < 0x80; i++) {
        if (*(self + gSaveManager[0x2b31 + i] + 0x3b68) != 0) {
          W(0x1125c) = i;
          break;
        }
      }
      MoveWidgetToAbsolutePositionAlt(self + 0xcfa0, 0x78, (s16)(W(0x1125c) * 0x13 + 0x18), 0,
                      4);
    }
    break;
  }
  case 2: {
    int lim;
    r4 = W(0x1125c) * 0x13;
    lim = (W(0x11258) - 7) * 0x13;
    if (r4 > lim)
      r4 = lim;
    if (r4 < 0)
      r4 = 0;
    W(0x11264) += 0xc;
    r5 = 0;
    if (W(0x11264) >= r4) {
      W(0x11264) = r4;
      r5 = 1;
    }
    *(s32 *)(gScreens + 0xc0) = W(0x11264) % 0x98;
    H(0x3e46) = (-W(0x11264)) % 0xab;
    H(0xcede) = -W(0x11264);
    if (W(0x11250) > 0x18000 && r5 != 0) {
      W(0x11264) = r4;
      W(0x11268) = r4;
      W(0x112b0) = 8;
      W(0x112ac) = W(0x112a4);
      W(0x112a8) = 0;
      int idx = target_021a5855[W(0x1125c)];
      W(0x11260) = idx;
      if (target_021a58d5[idx] == 1) {
        target_021a58d5[idx] = 2;
        gSaveManagerHigh.f = 1;
      }
      DrawMenuEntrySelection(self, W(0x11260));
      B(0x3c08) &= ~0x80;
      B(0x3e50) &= ~0x80;
      B(0xd410) &= ~0x80;
      W(0x11248) = 3;
    }
    break;
  }
  case 3:
    if (W(0x11258) != 0 && W(0x11250) > 0x2000 && W(0x112b0) != 0) {
      W(0x112b0)--;
      W(0x112a4) =
          InterpolateQuadratic(8 - W(0x112b0), 0, 8, W(0x112ac), W(0x112a8));
    }
    break;
  case 4:
    if (W(0x112b0) != 0) {
      W(0x112b0)--;
      W(0x112a4) =
          StartInterpolationReversed(8 - W(0x112b0), 0, 8, W(0x112ac), W(0x112a8));
      if (W(0x112b0) == 0 && W(0x112a4) != 0) {
        W(0x112b0) = 8;
        W(0x112ac) = W(0x112a4);
        W(0x112a8) = 0;
        DrawMenuEntrySelection(self, W(0x11260));
        W(0x11248) = 3;
      }
    }
    break;
  }
}
