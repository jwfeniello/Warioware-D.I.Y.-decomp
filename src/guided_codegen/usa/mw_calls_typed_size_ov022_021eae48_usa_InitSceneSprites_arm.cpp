/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSceneSprites ov022_021eae48_usa_InitSceneSprites
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadPaletteFromBuffer target_02007b0c
#define ApplySpriteIfEnabled target_02005b84
#define SetSpriteAnimParams target_020118bc
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define AttachChildToVector_02010eb0 target_02010eb0
#define PlaySoundEffectAlt target_02005bb0
#define IsSceneEnabled target_02039dbc
#define LoadSceneResourceDefault target_02007a58
#define LoadTwoResources target_0200136c
#define LoadSceneTileResources_021ebe70 target_021ebe70
/* NAMES END */
struct Sprite {
  unsigned char data[0x170];
};
typedef unsigned char u8;
struct Resource {
  int data[3];
};
extern "C" {
extern Resource target_021a0a6c[];
extern u8 target_021edac8[], target_021eda88[], target_021ed7f0[],
    target_021ed8d4[];
int IsSceneEnabled(u8 *), GetSpriteShapeSizeIndex(int);
void LoadSceneResourceDefault(Resource *, u8 *, int),
    LoadPaletteFromBuffer(Resource *, u8 *, int), LoadTwoResources(u8 *),
    LoadSceneTileResources_021ebe70(u8 *), ApplySpriteIfEnabled(u8 *, int),
    SetSpriteAnimParams(u8 *, int, int, int), SetSpriteAnimationIndex(u8 *, int),
    SetControlVisibility(u8 *, int), AttachChildToVector_02010eb0(u8 *, u8 *),
    PlaySoundEffectAlt(u8 *, int);
}
extern "C" void InitSceneSprites(u8 *state) {
  LoadPaletteFromBuffer(&target_021a0a6c[GetSpriteShapeSizeIndex(20)], target_021ed7f0, 0);
  LoadPaletteFromBuffer(&target_021a0a6c[GetSpriteShapeSizeIndex(36)], target_021ed7f0, 0);
  LoadPaletteFromBuffer(&target_021a0a6c[GetSpriteShapeSizeIndex(24)], target_021ed8d4, 0);
  LoadPaletteFromBuffer(&target_021a0a6c[GetSpriteShapeSizeIndex(40)], target_021ed8d4, 0);
  for (int i = 0; i < 4; i++) {
    SetSpriteAnimParams(((u8 *)&((Sprite *)(state + 0x43184))[i]),
                    *(int *)(state + 0x42304), *(int *)(state + 0x42308), 0);
    *(short *)(((u8 *)&((Sprite *)state)[i]) + 0x432f0) = 40;
    SetSpriteAnimationIndex(((u8 *)&((Sprite *)(state + 0x43184))[i]) + 0xc8, 0);
    SetControlVisibility(((u8 *)&((Sprite *)(state + 0x43184))[i]), 0);
  }
  for (int i = 0; i < 4; i++)
    AttachChildToVector_02010eb0(state + 0x262c, state + 0x43184 + i * 0x170);
  PlaySoundEffectAlt(state + 0x411c8, 16);
  ApplySpriteIfEnabled(state + 0x411c8, 0x180);
}
