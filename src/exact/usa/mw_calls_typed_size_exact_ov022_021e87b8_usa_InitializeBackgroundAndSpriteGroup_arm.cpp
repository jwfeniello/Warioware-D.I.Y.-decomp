/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeBackgroundAndSpriteGroup ov022_021e87b8_usa_InitializeBackgroundAndSpriteGroup
#define GetSpriteShapeSizeIndex target_02007eb0
#define SetSpriteAnimParams target_020118bc
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define AttachChildToVector_02010eb0 target_02010eb0
#define LoadSceneResourceMemory target_0200b1c0
#define LoadSceneResourceDefault target_02007a58
#define LoadPaletteFromBuffer target_02007b0c
#define CopyTilesWithDefault target_01ff87cc
#define LoadTileResourceAt target_02008fac
#define LoadTwoResources target_0200136c
#define ApplySpriteIfEnabled target_02005b84
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_020c94f4[], target_021a0a6c[], target_021a0af8[],
    target_021a0b48[], target_021a0b70[], target_021ed7d4[], target_021ed7e0[],
    target_021ed8d4[], target_022180ac[], target_0221a974[];
int GetSpriteShapeSizeIndex(int);
int LoadTwoResources(void *), LoadSceneResourceMemory(void *, int, void *, int, int),
    LoadSceneResourceDefault(void *, void *, int), LoadPaletteFromBuffer(void *, void *, int),
    CopyTilesWithDefault(void *, int, int), LoadTileResourceAt(void *, int, void *),
    SetSpriteAnimParams(void *, int, int, int), SetSpriteAnimationIndex(void *, int),
    SetControlVisibility(void *, int), AttachChildToVector_02010eb0(void *, void *),
    ApplySpriteIfEnabled(void *, int);
}

extern "C" void
InitializeBackgroundAndSpriteGroup(u8 *scene) {
  int offset;
  int i;
  int j;
  u8 *actor;

  LoadTwoResources(target_021ed7d4);
  (*(int *)(target_020c94f4 + 0x10)) = 0x15;
  (*(int *)(target_020c94f4 + 0x138)) = 0x15;
  (*(int *)(target_020c94f4 + 0x30)) = 2;
  (*(int *)(target_020c94f4 + 0x158)) = 2;
  (*(int *)(target_020c94f4 + 0x48)) = 4;
  (*(int *)(target_020c94f4 + 0x170)) = 4;
  (*(int *)(target_020c94f4 + 0x64)) = 0;
  (*(int *)(target_020c94f4 + 0x68)) = 1;
  (*(int *)(target_020c94f4 + 0x6C)) = 2;
  (*(int *)(target_020c94f4 + 0x18C)) = 0;
  (*(int *)(target_020c94f4 + 0x190)) = 1;
  (*(int *)(target_020c94f4 + 0x194)) = 2;
  LoadSceneResourceMemory(target_021a0b70, 0x10, target_022180ac, 0, 1U);
  LoadSceneResourceMemory(target_021a0b70, 0x20, target_0221a974, 0, 1U);
  LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x14)) + target_021a0a6c,
                  target_021ed7e0, 0);
  LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x24)) + target_021a0a6c,
                  target_021ed7e0, 0);
  LoadPaletteFromBuffer((void *)((0xC * GetSpriteShapeSizeIndex(0x18)) + target_021a0a6c),
                  target_021ed8d4, 0);
  LoadPaletteFromBuffer((void *)((0xC * GetSpriteShapeSizeIndex(0x28)) + target_021a0a6c),
                  target_021ed8d4, 0);
  CopyTilesWithDefault(scene + 0x4230C, 0x16, 0);
  LoadTileResourceAt(target_021a0af8, 0, scene + 0x424EC);
  CopyTilesWithDefault(scene + 0x423AC, 0x26, 0);
  LoadTileResourceAt(target_021a0b48, 0, scene + 0x4253C);
  SetSpriteAnimParams(scene + 0x43FF0, (*(int *)(scene + 0x42304)),
                  (*(int *)(scene + 0x42308)), 0);
  (*(short *)(scene + 0x4415C)) = 0x28;
  (*(short *)(scene + 0x44004)) = 0x80;
  (*(short *)(scene + 0x44006)) = 0x80;
  SetSpriteAnimationIndex(scene + 0x440B8, 0x10);
  SetControlVisibility(scene + 0x43FF0, 0);
  SetSpriteAnimParams(scene + 0x44160, (*(int *)(scene + 0x422F4)),
                  (*(int *)(scene + 0x422F8)), 0);
  (*(short *)(scene + 0x442CC)) = 0x18;
  (*(short *)(scene + 0x44174)) = 0x46;
  (*(short *)(scene + 0x44176)) = 0x82;
  SetSpriteAnimationIndex(scene + 0x44228, 6);
  SetControlVisibility(scene + 0x44160, 0);
  i = 0;
  do {
    offset = i * 0x170;
    actor = scene + 0x43184 + offset;
    SetSpriteAnimParams(scene + 0x43184 + offset, (*(int *)(scene + 0x42304)),
                    (*(int *)(scene + 0x42308)), 0);
    (*(short *)(scene + offset + 0x432f0)) = 0x28;
    SetSpriteAnimationIndex(actor + 0xC8, 0);
    SetControlVisibility(scene + 0x43184 + offset, 0);
    i += 1;
  } while (i < 4);
  AttachChildToVector_02010eb0(scene + 0x2704, scene + 0x43ff0);
  AttachChildToVector_02010eb0(scene + 0x2704, scene + 0x44160);
  j = 0;
  do {
    AttachChildToVector_02010eb0(scene + 0x2704, scene + 0x43184 + j * 368);
    j += 1;
  } while (j < 4);
  (*(int *)(scene + 0x442D0)) = 0;
  ApplySpriteIfEnabled((scene + 0x411C8), 0x17E);
}