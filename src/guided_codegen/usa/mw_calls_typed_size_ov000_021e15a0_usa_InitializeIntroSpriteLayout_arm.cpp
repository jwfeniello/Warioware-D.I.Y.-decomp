/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeIntroSpriteLayout ov000_021e15a0_usa_InitializeIntroSpriteLayout
#define SetControlVisibility target_0200ea20
#define UpdateAnimationTimer target_0200d814
#define SetSpritePosition_021e0834 target_021e0834
#define SetSpriteAnimationIndex target_0200aa2c
#define gMessageBank target_021a2760
#define BuildTextGlyphs target_020123a0
#define GetMessageString target_0200c3cc
#define gBgLayers target_021a0ad0
#define gMainBg1 target_021a0ae4
#define gScreens target_020c94f4
#define CopyTilemapRectangle target_0200906c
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
struct ObjAttr {
  unsigned short low : 10, priority : 2, high : 4;
};
extern "C" {
extern const Layout target_021e2110[];
extern u8 gBgLayers[], gMainBg1[];
extern int gScreens[];
void CopyTilemapRectangle(u8 *, int, int, int, int, u8 *, int, int),
    UpdateAnimationTimer(u8 *), SetSpritePosition_021e0834(u8 *, short, short),
    SetSpriteAnimationIndex(u8 *, int);
}

extern "C" void InitializeIntroSpriteLayout(u8 *s) {
  SetControlVisibility(s + 0x2be8, 1);
  *(short *)(s + 0x2bfc) = 0;
  *(short *)(s + 0x2bfe) = 0;
  for (int i = 0; i < 36; ++i) {
    u8 *w = s + 0x2cc0 + i * 368;
    *(short *)(w + 56) = 0;
    *(short *)(w + 58) = 0;
    UpdateAnimationTimer(w + 36);
    SetSpritePosition_021e0834(w, target_021e2110[i].x, target_021e2110[i].y);
    SetSpriteAnimationIndex(w + 200, target_021e2110[i].frame);
    SetControlVisibility(w, 0);
  }
  ((ObjAttr *)(s + 11812))->priority = 3;
  ((ObjAttr *)(s + 22484))->priority = 2;
  ((ObjAttr *)(s + 21748))->priority = 2;
  ((ObjAttr *)(s + 22852))->priority = 2;
  ((ObjAttr *)(s + 23220))->priority = 2;
  ((ObjAttr *)(s + 23588))->priority = 2;
  SetControlVisibility(s + 0x9644, 0);
  SetControlVisibility(s + 0x9720, 0);
}
