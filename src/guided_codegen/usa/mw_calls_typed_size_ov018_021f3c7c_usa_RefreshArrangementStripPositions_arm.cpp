/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshArrangementStripPositions ov018_021f3c7c_usa_RefreshArrangementStripPositions
#define SetControlVisibility target_0200ea20
#define IsArrangementModeAtMost2 target_021f79a0
#define GetArrangementBarX target_021f44b0
#define IsArrangementMode5 target_021f7928
#define SetArrangementStripSpritePosition target_021f4464
#define SetSpriteAnimationIndex target_0200aa2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SelectSoundPanelLayout target_021f75bc
#define DrawGlyphToImageBuffer target_02039a64
/* NAMES END */
typedef unsigned char u8;
struct W {
  u8 pre[200], image[168];
};
extern "C" {
extern u8 *target_021a2c1c, target_0220b5dc[], target_0220b5de[];
int IsArrangementMode5(u8 *), IsArrangementModeAtMost2(u8 *);
short GetArrangementBarX(u8 *, int);
void SetControlVisibility(void *, int), SetArrangementStripSpritePosition(u8 *, int, short, short),
    SetSpriteAnimationIndex(void *, short),
    MoveWidgetToAbsolutePositionAlt(void *, short, short, int, int), SelectSoundPanelLayout(u8 *, int);
int DrawGlyphToImageBuffer(u8 *, u8 *, void *, int);
}

extern "C" void RefreshArrangementStripPositions(u8 *s) {
  if (IsArrangementMode5(s)) {
    SetControlVisibility(s + 0xaecc, 0);
    SetControlVisibility(s + 0xa834, 0);
    if (!IsArrangementModeAtMost2(s))
      SetControlVisibility(s + 0x186d4, 0);
  } else {
    SetControlVisibility(s + 0xaecc, 1);
    SetControlVisibility(s + 0xa834, 1);
    if (!IsArrangementModeAtMost2(s))
      SetControlVisibility(s + 0x186d4, 1);
  }
  for (int i = 0; i < target_021a2c1c[6]; ++i) {
    *(short *)(s + i * 368 + 0xe682) = GetArrangementBarX(s, i) - 20;
    short y = GetArrangementBarX(s, i);
    SetArrangementStripSpritePosition(s, i, *(short *)(target_0220b5dc + i * 64 + 0x642), y);
  }
}
