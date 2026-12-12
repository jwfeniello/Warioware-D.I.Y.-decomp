/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollIntroScreenLayers ov000_021e1408_usa_ScrollIntroScreenLayers
#define CopyTilemapRectangle target_0200906c
#define FillTilemapRange target_02008e20
#define BuildTextGlyphs target_020123a0
#define SetControlVisibility target_0200ea20
#define GetMessageString target_0200c3cc
#define UpdateAnimationTimer target_0200d814
#define SetSpritePosition_021e0834 target_021e0834
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_021a2760[];
void BuildTextGlyphs(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                     u8 *, int, int, int),
    SetControlVisibility(u8 *, int);
u8 *GetMessageString(u8 *, int);
}
struct Layout {
  short id, x, y, unused, frame;
  u8 pad[54];
};
struct ObjAttr {
  unsigned short low : 10, priority : 2, high : 4;
};
extern "C" {
extern const Layout target_021e2110[];
extern u8 target_021a0ad0[], target_021a0ae4[];
extern int target_020c94f4[];
void CopyTilemapRectangle(u8 *, int, int, int, int, u8 *, int, int),
    UpdateAnimationTimer(u8 *), SetSpritePosition_021e0834(u8 *, short, short),
    SetSpriteAnimationIndex(u8 *, int);
}
extern "C" void FillTilemapRange(u8 *, int);
extern "C" u8 target_021a0b34[];

extern "C" void ScrollIntroScreenLayers(u8 *s) {
  int x = ((*(int *)(s + 0x9814) - *(int *)(s + 0x981c)) >> 12) + 256;
  if (x > 256)
    x = 256;
  int y = *(int *)(s + 0x9818) >> 12;
  int off = (-y) % 8 + 8;
  target_020c94f4[48] = off;
  int rows = y / 8;
  target_020c94f4[122] = off;
  target_020c94f4[47] = -x;
  target_020c94f4[121] = -x;
  u8 *bank = target_021a0ad0;
  FillTilemapRange(target_021a0b34, 0);
  FillTilemapRange(target_021a0ae4, 0);
  int start = 24 - rows;
  int n = 38 - start;
  if (n >= 24)
    n = 24;
  if (rows >= 0) {
    CopyTilemapRectangle(bank + 100, 0, rows, 32, 26 - rows, s + 0x2948, 0, 0);
    CopyTilemapRectangle(bank + 20, 0, 0, 32, n, s + 0x2948, 0, start);
  } else {
    CopyTilemapRectangle(bank + 100, 0, 0, 32, 26, s + 0x2948, 0, -rows);
    CopyTilemapRectangle(bank + 20, 0, 0, 32, n, s + 0x2948, 0, start);
  }
  *(short *)(s + 0x50c4) = x + 104;
  *(short *)(s + 0x50c6) = y - 99;
  *(short *)(s + 0x5234) = x + 104;
  *(short *)(s + 0x5236) = y + 93;
}
