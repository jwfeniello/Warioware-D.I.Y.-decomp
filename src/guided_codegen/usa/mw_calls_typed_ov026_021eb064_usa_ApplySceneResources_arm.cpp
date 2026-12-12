/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplySceneResources ov026_021eb064_usa_ApplySceneResources
#define PlaySoundIfEnabled target_02005b84
#define gPalettes target_021a0a6c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneResourceDefault target_02007a58
#define IsSceneEnabled target_02039dbc
#define LoadTwoResources target_0200136c
#define LoadSceneTileResources_021ebe70 target_021ebe70
#define LoadPaletteFromBuffer target_02007b0c
#define SetSpriteAnimParams target_020118bc
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define AttachChildToVector_02010eb0 target_02010eb0
#define PlaySoundEffectAlt target_02005bb0
/* NAMES END */
typedef unsigned char u8;
struct Resource {
  int data[3];
};
extern "C" {
extern Resource gPalettes[];
extern u8 target_021edac8[], target_021eda88[], target_021ed7f0[],
    target_021ed8d4[];
int IsSceneEnabled(u8 *), GetSpriteShapeSizeIndex(int);
void LoadSceneResourceDefault(Resource *, u8 *, int),
    LoadPaletteFromBuffer(Resource *, u8 *, int), LoadTwoResources(u8 *),
    LoadSceneTileResources_021ebe70(u8 *), PlaySoundIfEnabled(u8 *, int),
    SetSpriteAnimParams(u8 *, int, int, int), SetSpriteAnimationIndex(u8 *, int),
    SetControlVisibility(u8 *, int), AttachChildToVector_02010eb0(u8 *, u8 *),
    PlaySoundEffectAlt(u8 *, int);
}
extern "C" void ApplySceneResources(u8 *state) {
  if (IsSceneEnabled(state)) {
    switch (*(int *)(state + 0x43e58)) {
    case 2:
      PlaySoundIfEnabled(state + 0x411c8, 0x1cd);
      break;
    case 0:
      PlaySoundIfEnabled(state + 0x411c8, 0x1d5);
      break;
    case 1:
      PlaySoundIfEnabled(state + 0x411c8, 0x1dd);
      break;
    default:
      PlaySoundIfEnabled(state + 0x411c8, 0x1cd);
      break;
    }
  }
  LoadTwoResources(target_021eda88);
  LoadSceneResourceDefault(&gPalettes[GetSpriteShapeSizeIndex(20)], target_021edac8, 0);
  LoadSceneResourceDefault(&gPalettes[GetSpriteShapeSizeIndex(36)], target_021edac8, 0);
  LoadSceneTileResources_021ebe70(state);
}
