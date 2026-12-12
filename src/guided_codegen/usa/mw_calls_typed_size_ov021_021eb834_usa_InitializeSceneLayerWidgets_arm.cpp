/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeSceneLayerWidgets ov021_021eb834_usa_InitializeSceneLayerWidgets
#define GetSpriteShapeSizeIndex target_02007eb0
#define SetSpriteAnimParams target_020118bc
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadPaletteFromBuffer target_02007b0c
#define LoadSceneResourceDefault target_02007a58
#define LoadTwoResources target_0200136c
#define PlaySoundEffectAlt target_02005bb0
#define ApplySpriteIfEnabled target_02005b84
#define AttachChildToVector_02010eb0 target_02010eb0
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern u8 target_021ee15c[], target_021a0a6c[], target_021eee54[],
    target_021ee248[];
int GetSpriteShapeSizeIndex(int);
void LoadTwoResources(void *), PlaySoundEffectAlt(void *, int),
    ApplySpriteIfEnabled(void *, int), SetSpriteAnimParams(void *, int, int, int),
    SetSpriteAnimationIndex(void *, int), AttachChildToVector_02010eb0(void *, void *),
    LoadPaletteFromBuffer(void *, void *, int), LoadSceneResourceDefault(void *, void *, int);
}

extern "C" void InitializeSceneLayerWidgets(u8 *scene) {
  int i;

  LoadTwoResources(target_021ee15c);
  PlaySoundEffectAlt(scene + 0x411c8, 16);
  ApplySpriteIfEnabled((scene + 0x411C8), 0x1BD);
  SetSpriteAnimParams(scene + 0x44C88, (*(int *)(scene + 0x42304)),
                  (*(int *)(scene + 0x42308)), 0);
  (*(short *)(scene + 0x44DF4)) = 0x18;
  SetSpriteAnimationIndex(scene + 0x44D50, 8);
  (*(short *)(scene + 0x44C9C)) = 0x80;
  (*(short *)(scene + 0x44C9E)) = 0xD9;
  (*(u16 *)(scene + 0x44DEC)) =
      (u16)(((*(u16 *)(scene + 0x44DEC)) & ~0xC00) | 0x400);
  SetSpriteAnimParams(scene + 0x44DF8, (*(int *)(scene + 0x42314)),
                  (*(int *)(scene + 0x42318)), 0);
  (*(short *)(scene + 0x44F64)) = 0x28;
  SetSpriteAnimationIndex(scene + 0x44EC0, 0x10);
  (*(short *)(scene + 0x44E0C)) = 0x80;
  (*(short *)(scene + 0x44E0E)) = 0x55;
  i = 0;
  do {
    AttachChildToVector_02010eb0(scene + 0x262c, scene + 0x44c88 + i * 368);
    i += 1;
  } while (i < 2);
  (*(int *)(scene + 0x461A4)) = 4;
  (*(int *)(scene + 0x461A8)) = 0;
  LoadPaletteFromBuffer((void *)((0xC * GetSpriteShapeSizeIndex(0x18)) + target_021a0a6c),
                  target_021eee54, 0);
  LoadPaletteFromBuffer((void *)((0xC * GetSpriteShapeSizeIndex(0x28)) + target_021a0a6c),
                  target_021eee54, 0);
  LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x14)) + target_021a0a6c,
                  target_021ee248, 0);
  LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x24)) + target_021a0a6c,
                  target_021ee248, 0);
}
