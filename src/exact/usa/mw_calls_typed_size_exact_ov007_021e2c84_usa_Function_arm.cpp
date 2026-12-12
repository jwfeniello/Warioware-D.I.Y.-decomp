/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshVisibleRecordRows ov007_021e2c84_usa_Function
#define StartInterpolationReversed target_0200c558
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define AssignVisibleRecordRows target_021e3360
#define DrawRecordListRow target_021e3cb0
#define _s32_div_f target_020b3f68
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned char u8;
typedef short s16;
typedef int s32;

struct W {
  u8 pad[0x12];
  s16 y;
  u8 pad2[0x170 - 0x14];
};

struct Self {
  u8 pad0[0x5200];
  W w[61];
  u8 pad1[0x1192c - 0xa9b0];
  s32 x92c;
  s32 x930;
  s32 x934;
  s32 x938;
  s32 x93c;
  s32 x940;
  s32 x944[6];
  s32 x95c;
  s32 x960;
  s32 x964;
  s32 x968[180];
  s32 xc38;
  s32 xc3c;
  s32 xc40;
  s32 xc44[209];
  s32 xf88[9];
  s32 xfac;
  u8 xfb0[5];
  u8 xfb5;
};

extern "C" int StartInterpolationReversed(int, int, int, int, int);
extern "C" void AssignVisibleRecordRows(Self *);
extern "C" void MoveWidgetToAbsolutePositionAlt(void *, int, int, int, int);
extern "C" void DrawRecordListRow(Self *, int);
extern "C" int _s32_div_f(int, int);
extern "C" u8 gScreens[];
extern "C" u8 target_021e5f00[];
extern "C" u8 target_021e6000[];
extern "C" u8 target_021e6300[];
extern "C" u8 target_021e6500[];
extern "C" u8 target_021e6600[];

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))

extern "C" void RefreshVisibleRecordRows(Self *self) {
  if (self->x93c != 0) {
    self->x93c--;
    self->x92c = StartInterpolationReversed(8 - self->x93c, 0, 8, self->x934, self->x930);
  }
  I32(gScreens, 0xd0) = self->x92c % 32 - 0x52;
  int scroll = self->x92c;
  int q = scroll / 16;
  int m = scroll % 16;
  if (self->x940 != q)
    AssignVisibleRecordRows(self);
  self->w[36].y = (self->xc44[self->xc40] - q) * 16 + 0x5a - m;
  if (self->x93c != 0)
    MoveWidgetToAbsolutePositionAlt((u8 *)self + 0x872c, 0x7c,
                    (s16)((self->xc44[self->xc40] - q) * 16 + 0x5a - m), 0, 4);
  else
    MoveWidgetToAbsolutePositionAlt((u8 *)self + 0x872c, 0x7c,
                    (s16)((self->xc44[self->xc40] - q) * 16 + 0x5a - m), 8, 4);

  int idx;
  int b0 = S16(target_021e5f00, 4);
  int b1 = S16(target_021e6000, 0x84);
  int b2 = S16(target_021e6000, 0xc4);
  int b3 = S16(target_021e6300, 0x84);
  int b4 = S16(target_021e6500, 4);
  int b5 = S16(target_021e6600, 0x84);
  for (int i = 0; i < 6; i++) {
    idx = self->x944[i];
    if (self->xfb5 == 0)
      DrawRecordListRow(self, i);
    int r = StartInterpolationReversed(8 - self->xc38, 0, 8, self->x968[idx] << 12, 0);
    int off = (r >> 12) - m;
    int d = (self->x944[i] - q) * 16;
    self->w[i].y = off + (b0 + d);
    self->w[6 + i * 2].y = off + (b1 + d);
    self->w[7 + i * 2].y = off + (b2 + d);
    self->w[18 + i].y = off + (b3 + d);
    self->w[24 + i].y = off + (b4 + d);
    self->w[30 + i].y = off + (b5 + d);
  }
  if (self->x964 == 0) {
    for (int j = 0; j < 9; j++)
      self->w[50 + j].y = self->xf88[j];
    self->w[59].y = self->w[50].y - 2;
    self->w[60].y = self->w[58].y + 2;
    int r = _s32_div_f(self->x92c << 12, self->x938);
    s16 t = (s16)((r * self->xfac) / 4096);
    for (int j = 0; j < 9; j++)
      self->w[50 + j].y += t;
    self->w[59].y += t;
    self->w[60].y += t;
  }
}