/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawSpriteImageOnScreen main_02009fbc_usa_Function
#define FX_SinCosTable_ target_020ba9c0
#define MTX_ScaleApply22 target_0208f680
#define _s32_div_f target_020b3f68
#define NNS_G2dMakeCellToOams target_02089b5c
#define NNS_G2dEntryOamManExOam target_020892c4
#define gOamManagers target_021a0ba8
#define gOamEntryCounts target_021a2708
#define GetSpriteImageCell target_02009ee8
#define NNS_G2dEntryOamManagerAffine target_02088d2c
#define gOamSystem target_021a0b70
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef signed char s8;
typedef int s32;
typedef unsigned int u32;
#pragma inline_max_size(10000)
#pragma always_inline on

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))

extern "C" int GetSpriteImageCell(u8 *);
extern "C" void MTX_ScaleApply22(s32 *, void *, int, int);
extern "C" int _s32_div_f(int, int);
extern "C" int NNS_G2dEntryOamManagerAffine(void *, void *);
extern "C" int NNS_G2dMakeCellToOams(u32 *, int, int, void *, s32 *, int, int);
extern "C" void NNS_G2dEntryOamManExOam(void *, u32 *, int);
extern "C" s16 FX_SinCosTable_[];
extern "C" u8 gOamSystem[];
extern "C" u8 gOamManagers[];
extern "C" s32 gOamEntryCounts[];

/* Adds the image's `attributes` (0x9C: tile, priority, palette) to attribute
 * 2 of an OAM entry, each field on its own. */
inline void adjust1(u8 *self, u32 *e) {
  u32 w = e[1];
  u32 a = U16(self, 0x9c);
  w = (w & ~0x3ffu) | (((a & 0x3ff) + (w & 0x3ff)) & 0x3ff);
  e[1] = w;
  a = U16(self, 0x9c);
  w = (w & ~0xc00u) | (((((a >> 10) & 3) + ((w >> 10) & 3)) & 3) << 10);
  e[1] = w;
  a = U16(self, 0x9c);
  w = (w & ~0xf000u) | (((((a >> 12) & 0xf) + ((w >> 12) & 0xf)) & 0xf) << 12);
  e[1] = w;
}

/* Adds the image's `attributes0` (0x9E: size bits, OBJ mode) to attributes 0
 * and 1 of an OAM entry; returns the new word without storing the mode. */
inline u32 adjust0(u8 *self, u32 *e) {
  u32 w = e[0];
  u32 a = U16(self, 0x9e);
  w = (w & ~0xc0000000u) | (((a & 3) + (w >> 30)) << 30);
  e[0] = w;
  a = U16(self, 0x9e);
  w = (w & ~0xc00u) | (((((a >> 2) & 3) + ((w >> 10) & 3)) & 3) << 10);
  return w;
}

/* Draws a sprite image (SpriteImage) on one engine, `yoff` pixels lower:
 * turns the cell it shows into OAM entries and enters them in the engine's
 * OAM manager (`flags` & 0x10 main, else sub), last entry first, with the
 * image's priority. The animation's own offset, rotation and scale (words
 * at 0x60-0x6C) are added; if they are not neutral, or the image is affine,
 * the entries go through the affine matrix, otherwise each entry's y is
 * worked out here and those off the screen are left out. Hidden images
 * (negative cell or sequence) draw nothing. */
extern "C" void DrawSpriteImageOnScreen(u8 *self, int flags, int yoff) {
  u32 buf[0x100];
  s32 m[4];
  s32 pos[2];
  s32 pos2[2];
  if (I32(self, 0x1c) != 0 && S16(self, 0x78) < 0)
    return;
  if (I32(self, 0x1c) == 0 && S16(self, 0) < 0)
    return;
  int sb = flags & 0x10;
  int o4 = (sb == 0) * 0x1c;
  int o7 = (sb == 0) * 0x30;
  int r5 = GetSpriteImageCell(self);
  int r6 = 0;
  if (I32(self, 0x1c) != 0) {
    pos[0] = I32(self, 4) + (S16(self, 0x68) << 12);
    pos[1] = I32(self, 8) + (S16(self, 0x6a) << 12) + (yoff << 12);
    if (!(U16(self, 0x6c) == 0 && I32(self, 0x60) == 0x1000 && I32(self, 0x64) == 0x1000)) {
      int idx = (U16(self, 0x6c) + U16(self, 0x14)) >> 4;
      m[0] = FX_SinCosTable_[idx * 2 + 1];
      r6 = 1;
      m[1] = FX_SinCosTable_[idx * 2];
      m[2] = -FX_SinCosTable_[idx * 2];
      m[3] = FX_SinCosTable_[idx * 2 + 1];
      MTX_ScaleApply22(m, self + 0x7c, (I32(self, 0x60) * I32(self, 0xc)) / 4096,
                      (I32(self, 0x64) * I32(self, 0x10)) / 4096);
      int a = (I32(self, 0x60) * I32(self, 0xc)) / 4096;
      int b = (I32(self, 0x64) * I32(self, 0x10)) / 4096;
      if (a >= -10 && a <= 10)
        a = 10;
      if (b >= -10 && b <= 10)
        b = 10;
      int ia = _s32_div_f(0x1000000, a);
      int ib = _s32_div_f(0x1000000, b);
      MTX_ScaleApply22(m, self + 0x8c, ia, ib);
    }
  } else {
    pos[0] = I32(self, 4);
    pos[1] = I32(self, 8) + (yoff << 12);
  }
  if ((self[0x17] & 1) || r6 != 0) {
    if (pos[0] <= -0x80000 || pos[0] >= 0x180000)
      return;
    if (pos[1] <= -0x20000 || pos[1] >= 0xe0000)
      return;
    int r = NNS_G2dEntryOamManagerAffine(gOamSystem + o4, self + 0x8c);
    int n = NNS_G2dMakeCellToOams(buf, 0x80, r5, self + 0x7c, pos, r, (self[0x17] >> 1) & 1);
    for (int k = n - 1; k >= 0; k--) {
      u32 *e = buf + k * 2;
      adjust1(self, e);
      e[0] = adjust0(self, e);
      NNS_G2dEntryOamManExOam(gOamManagers + o7, e, self[0x16]);
    }
    gOamEntryCounts[sb == 0] += n;
  } else {
    if (pos[0] <= -0x80000 || pos[0] >= 0x180000)
      return;
    pos2[0] = pos[0];
    pos2[1] = 0;
    int n = NNS_G2dMakeCellToOams(buf, 0x80, r5, 0, pos2, 0, 0);
    for (int k = n - 1; k >= 0; k--) {
      u32 *e = buf + k * 2;
      int yy = (s8)(e[0] & 0xff) + (pos[1] >> 12);
      if (yy <= -0x40 || yy >= 0xc0)
        continue;
      adjust1(self, e);
      u32 w = adjust0(self, e);
      e[0] = (w & ~0x3ffu) | (yy & 0xff);
      NNS_G2dEntryOamManExOam(gOamManagers + o7, e, self[0x16]);
    }
    gOamEntryCounts[sb == 0] += n;
  }
}
