/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeStagePlayerMarkers ov026_021ea388_usa_InitializeStagePlayerMarkers
#define SetSpriteAnimationIndex target_0200aa2c
#define gScreens target_020c94f4
#define gPalettes target_021a0a6c
#define LoadSceneResourceDefault target_02007a58
#define SetControlVisibility target_0200ea20
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadTwoResources target_0200136c
#define ShowSceneActorsAndBackgrounds target_021ebcac
#define SetAnimationIfChanged target_0200aa6c
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
#define SetSceneSpriteFromTransferValue target_021ec804
/* NAMES END */

typedef unsigned char u8;
extern "C" {
struct Display {
  u8 pad[16];
  unsigned primary;
  u8 p2[0x54];
  int priority;
  u8 p3[0xcc];
  unsigned secondary;
};
extern Display gScreens;
void LoadSceneBackgroundCharData(int, int, int, int), LoadTileResourceAt(u8 *, int, u8 *);
void SetSceneSpriteFromTransferValue(u8 *);
extern int target_021ed4f4[][7], target_021ed59c[][9];
extern u8 target_021a0af8[], target_021a0b48[];
}
struct Icon {
  u8 data[200], animation[168];
};
extern "C" {
extern const short target_021ec9dc[], target_021ec91c[], target_021ec970[],
    target_021eca0c[];
extern u8 target_021eda88[], target_021eda94[], gPalettes[];
void LoadTwoResources(u8 *), LoadSceneResourceDefault(u8 *, u8 *, int),
    ShowSceneActorsAndBackgrounds(u8 *), SetControlVisibility(void *, int),
    SetSpriteAnimationIndex(void *, short), SetAnimationIfChanged(void *, short);
int GetSpriteShapeSizeIndex(int);
}

extern "C" void InitializeStagePlayerMarkers(u8 *s) {
  gScreens.primary &= ~1;
  gScreens.secondary &= ~1;
  gScreens.primary |= 2;
  LoadTwoResources(target_021eda88);
  LoadSceneResourceDefault(gPalettes + 12 * GetSpriteShapeSizeIndex(20), target_021eda94,
                  0);
  LoadSceneResourceDefault(gPalettes + 12 * GetSpriteShapeSizeIndex(36), target_021eda94,
                  0);
  ShowSceneActorsAndBackgrounds(s);
  for (int i = 0; i < 4; ++i) {
    if (s[0x43e66])
      SetControlVisibility(&((Icon *)(s + 0x42a34))[i], i < *(int *)(s + 0x411f4));
    SetSpriteAnimationIndex(((Icon *)(s + 0x42a34))[i].animation,
                    target_021ec9dc[*(int *)(s + 0x43e54)]);
  }
  SetAnimationIfChanged((((Icon *)(s + 0x42a34)))[*(int *)(s + 0x411f4)].animation,
                  (int)(target_021ec9dc[*(int *)(s + 0x43e54)] + 3));
  if (s[0x43e66])
    SetControlVisibility(&(((Icon *)(s + 0x42a34)))[*(int *)(s + 0x411f4)], 1);
  SetSpriteAnimationIndex(s + 0x4350c, target_021ec91c[*(int *)(s + 0x43e54)]);
  SetSpriteAnimationIndex(s + 0x4367c, target_021ec970[*(int *)(s + 0x43e54)]);
  for (int j = 0; j < 2; ++j)
    SetSpriteAnimationIndex(((Icon *)(s + 0x43724))[j].animation,
                    target_021eca0c[*(int *)(s + 0x43e54)] + 4);
  *(int *)(s + 0x43e60) = 0;
}
