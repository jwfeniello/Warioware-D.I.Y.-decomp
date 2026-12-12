/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSceneActorsAndBackgrounds ov026_021ebcac_usa_ShowSceneActorsAndBackgrounds
#define SetControlVisibility target_0200ea20
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
#define SetSpriteAnimationIndex target_0200aa2c
#define AlignStageScoreDigits target_021eb9d0
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_020c94f4[], target_021a0af8[], target_021a0b48[];
extern void *target_021ed2e0[], *target_021ed2c8[];
extern const short target_021ec928[];
void SetControlVisibility(void *, int), SetSpriteAnimationIndex(void *, int),
    AlignStageScoreDigits(void *), LoadSceneBackgroundCharData(int, void *, int, int),
    LoadTileResourceAt(void *, int, void *);
}
struct Position {
  short x, y;
};
static inline void setPosition(Position *p, short x, short y) {
  p->x = x;
  p->y = y;
}

extern "C" void ShowSceneActorsAndBackgrounds(u8 *scene) {
  int offset;
  int i;

  (*(int *)(target_020c94f4 + 0x194)) = 1;
  SetControlVisibility(scene + 0x42FF4, 1);
  i = 0;
  do {
    offset = i * 0x170;
    SetControlVisibility(scene + 0x43444 + offset, 1);
    SetControlVisibility(scene + 0x43724 + offset, 1);
    i += 1;
  } while (i < 2);
  SetControlVisibility(scene + 0x43164, 1);
  if ((*(int *)(scene + 0x43E58)) != -1) {
    SetControlVisibility(scene + 0x43B74, 1);
  }
  if ((*(u8 *)(scene + 0x43E65)) != 0) {
    SetControlVisibility(scene + 0x425E4, 1);
    SetControlVisibility(scene + 0x42754, 0);
    SetControlVisibility(scene + 0x428C4, 0);
    short y = (short)target_021ec928[(*(int *)(scene + 0x43E54))];
    *(short *)(scene + 0x425f8) = 128;
    *(short *)(scene + 0x425fa) = y;
    SetSpriteAnimationIndex(scene + 0x426AC, 0x1E);
  } else {
    AlignStageScoreDigits(scene);
  }
  LoadSceneBackgroundCharData(0x16, target_021ed2e0[(*(int *)(scene + 0x43E54))], 0, 1);
  LoadTileResourceAt(target_021a0af8, 0, scene + 0x4258C);
  LoadSceneBackgroundCharData(0x26, target_021ed2c8[(*(int *)(scene + 0x43E54))], 0, 1);
  LoadTileResourceAt(target_021a0b48, 0, scene + 0x425A0);
}
