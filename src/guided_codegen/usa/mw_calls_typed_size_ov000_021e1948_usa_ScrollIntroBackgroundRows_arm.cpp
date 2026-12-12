/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollIntroBackgroundRows ov000_021e1948_usa_ScrollIntroBackgroundRows
#define CopyTilemapRectangle target_0200906c
#define gScreens target_020c94f4
#define gBgLayers target_021a0ad0
#define gMainBg1 target_021a0ae4
#define gMessageBank target_021a2760
#define BuildTextGlyphs target_020123a0
#define SetControlVisibility target_0200ea20
#define GetMessageString target_0200c3cc
#define UpdateAnimationTimer target_0200d814
#define SetSpritePosition_021e0834 target_021e0834
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gMessageBank[];
void BuildTextGlyphs(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                     u8 *, int, int, int),
    SetControlVisibility(u8 *, int);
u8 *GetMessageString(u8 *, int);
}
struct Layout {
  short id, x, y, unused, frame;
  u8 pad[54];
};
extern "C" {
extern const Layout target_021e2110[];
extern u8 gBgLayers[], gMainBg1[];
extern int gScreens[];
void CopyTilemapRectangle(u8 *, int, int, int, int, u8 *, int, int),
    UpdateAnimationTimer(u8 *), SetSpritePosition_021e0834(u8 *, short, short),
    SetSpriteAnimationIndex(u8 *, int);
}

extern "C" void ScrollIntroBackgroundRows(u8 *s) {
  u8 *banks = gBgLayers;
  int scroll = *(int *)(s + 0x9820) >> 12;
  int rows = scroll / 8;
  int pos = (-scroll) % 8 + 8;
  gScreens[46] = pos;
  gScreens[48] = pos;
  CopyTilemapRectangle(gMainBg1, 0, 0, 32, rows + 1, s + 0x2ba0, 0,
                  24 - rows);
  CopyTilemapRectangle(banks, 0, 0, 32, rows + 1, s + 0x2bb4, 0, 24 - rows);
  for (unsigned i = rows + 1; i < 25; ++i) {
    CopyTilemapRectangle(banks + 20, 0, i, 32, 1, s + 0x2ba0, 0, 25);
    CopyTilemapRectangle(banks, 0, i, 32, 1, s + 0x2bb4, 0, 25);
  }
}
