/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeAffineSceneIntro ov021_021ebbb4_usa_InitializeAffineSceneIntro
#define SetSpriteAnimationIndex target_0200aa2c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneResourceDefault target_02007a58
#define LoadCharacterGraphicsFile target_020088e0
#define SetSceneLayerParams target_02008ddc
#define LoadScreenTilemap target_02009380
#define ApplyCanvasToolStep_PatternLine target_021ee2a4
#define MathOp208f764ThenConvert target_0208f6e8
#define LoadTwoResources target_0200136c
#define LoadSceneCharResource target_0200aff0
#define SetSpriteAnimParams target_020118bc
#define SetControlVisibility target_0200ea20
#define AttachChildToVector_02010eb0 target_02010eb0
#define ApplySpriteIfEnabled target_02005b84
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern u8 target_020c94f4[], target_021a0a6c[], target_021a0ad0[],
    target_021a0af8[], target_021a0b48[], target_021a0b5c[], target_021ee15c[],
    target_021ee248[], target_021ee258[], target_021ee26c[], target_021ee280[],
    target_021ee294[], ApplyCanvasToolStep_PatternLine[], target_021ee2b8[], target_021ee2cc[];
extern short target_020ba9c0[];
int GetSpriteShapeSizeIndex(int), MathOp208f764ThenConvert(int);
void LoadTwoResources(void *), LoadSceneResourceDefault(void *, void *, int),
    LoadCharacterGraphicsFile(int, void *, int, int),
    LoadSceneCharResource(int, void *, int, int), SetSceneLayerParams(void *, int, int),
    LoadScreenTilemap(void *, void *, int, int),
    SetSpriteAnimParams(void *, int, int, int), SetControlVisibility(void *, int),
    SetSpriteAnimationIndex(void *, int), AttachChildToVector_02010eb0(void *, void *),
    ApplySpriteIfEnabled(void *, int), PlaySoundEffect(void *, int);
}

extern "C" void InitializeAffineSceneIntro(u8 *scene) {
  int offset;
  int i;
  int j;
  u8 *actors;

  LoadTwoResources(target_021ee15c);
  (*(int *)(target_020c94f4 + 0x130)) = 1;
  (*(int *)(target_020c94f4 + 0x10)) = 0x1D;
  (*(int *)(target_020c94f4 + 0x138)) = 0x1D;
  (*(int *)(target_020c94f4 + 0x48)) = 4;
  (*(int *)(target_020c94f4 + 0x170)) = 4;
  (*(int *)(target_020c94f4 + 0xC)) = 0;
  (*(int *)(target_020c94f4 + 0x134)) = 0;
  (*(int *)(target_020c94f4 + 0x64)) = 0;
  (*(int *)(target_020c94f4 + 0x6C)) = 2;
  (*(int *)(target_020c94f4 + 0x70)) = 3;
  (*(int *)(target_020c94f4 + 0x18C)) = 0;
  (*(int *)(target_020c94f4 + 0x194)) = 2;
  (*(int *)(target_020c94f4 + 0x198)) = 1;
  (*(int *)(target_020c94f4 + 0x34)) = 2;
  (*(int *)(target_020c94f4 + 0x4C)) = 0;
  (*(int *)(target_020c94f4 + 0x15C)) = 2;
  (*(int *)(target_020c94f4 + 0x178)) = 1;
  LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x14)) + target_021a0a6c,
                  target_021ee248, 0);
  LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x24)) + target_021a0a6c,
                  target_021ee248, 0);
  LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x18)) + target_021a0a6c,
                  target_021ee248, 0);
  LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x28)) + target_021a0a6c,
                  target_021ee248, 0);
  LoadCharacterGraphicsFile(0x16, target_021ee258, 0, 0);
  LoadCharacterGraphicsFile(0x26, target_021ee26c, 0, 0);
  LoadCharacterGraphicsFile(0x27, target_021ee280, 0, 0);
  LoadSceneCharResource(0x30, target_021ee294, 0, 0);
  SetSceneLayerParams(target_021a0af8, 2, 0);
  SetSceneLayerParams(target_021a0b48, 2, 0);
  SetSceneLayerParams(target_021a0b5c, 1, 1);
  LoadScreenTilemap(target_021a0af8, ApplyCanvasToolStep_PatternLine, 0, 0);
  LoadScreenTilemap(target_021a0b48, target_021ee2b8, 0, 0);
  LoadScreenTilemap(target_021a0b5c, target_021ee2cc, 0, 0);
  j = 0;
  (*(signed char *)(target_021a0ad0 + 0x38)) = 1;
  (*(signed char *)(target_021a0ad0 + 0x88)) = 1;
  (*(signed char *)(target_021a0ad0 + 0x9C)) = 1;
  actors = scene + 0x42898;
  do {
    offset = j * 0x170;
    SetSpriteAnimParams(actors + offset, (*(int *)(scene + 0x422F4)),
                    (*(int *)(scene + 0x422F8)), 0);
    (*(short *)(scene + offset + 0x42a04)) = 0x18;
    SetControlVisibility(actors + offset, 0);
    j += 1;
  } while (j < 6);
  SetSpriteAnimationIndex(scene + 0x42960, 1);
  (*(short *)(scene + 0x428AC)) = 0x82;
  (*(short *)(scene + 0x428AE)) = 0x87;
  SetSpriteAnimationIndex(scene + 0x42AD0, 3);
  (*(short *)(scene + 0x42A1C)) = 0xB1;
  (*(short *)(scene + 0x42A1E)) = 0x8B;
  (*(short *)(scene + 0x42B74)) = 0x28;
  (*(u16 *)(scene + 0x42B6C)) =
      (u16)(((*(u16 *)(scene + 0x42B6C)) & ~0xC00) | 0x800);
  SetSpriteAnimationIndex(scene + 0x42C40, 4);
  (*(short *)(scene + 0x42B8C)) = 0xB1;
  (*(short *)(scene + 0x42B8E)) = 0x40;
  (*(u16 *)(scene + 0x42CDC)) =
      (u16)(((*(u16 *)(scene + 0x42CDC)) & ~0xC00) | 0xC00);
  SetSpriteAnimationIndex(scene + 0x42DB0, 5);
  (*(short *)(scene + 0x42CFC)) = 0x50;
  (*(short *)(scene + 0x42CFE)) = 0x40;
  (*(u16 *)(scene + 0x42E4C)) =
      (u16)(((*(u16 *)(scene + 0x42E4C)) & ~0xC00) | 0xC00);
  SetSpriteAnimationIndex(scene + 0x42F20, 2);
  (*(short *)(scene + 0x42E6C)) = 0x48;
  (*(short *)(scene + 0x42E6E)) = 0x48;
  (*(short *)(scene + 0x42FC4)) = 0x28;
  SetSpriteAnimationIndex(scene + 0x43090, 8);
  (*(short *)(scene + 0x42FDC)) = 0x80;
  (*(short *)(scene + 0x42FDE)) = 0xD9;
  i = 0;
  (*(u16 *)(scene + 0x4312C)) =
      (u16)(((*(u16 *)(scene + 0x4312C)) & ~0xC00) | 0x800);
  do {
    AttachChildToVector_02010eb0(scene + 0x2704, scene + 0x42898 + i * 368);
    i += 1;
  } while (i < 6);
  int angle = (int)(880.f * (65536.f / 360.f));
  int idx = ((angle % 65536) >> 4) * 2;
  int scale = MathOp208f764ThenConvert(0x2ccc);
  int sine = (target_020ba9c0[idx] * scale) >> 12;
  (*(int *)(target_020c94f4 + 0x1BC)) =
      ((target_020ba9c0[idx + 1] * scale) >> 12);
  (*(int *)(target_020c94f4 + 0x1C0)) = sine;
  (*(int *)(target_020c94f4 + 0x1C4)) = (int)(0 - sine);
  (*(int *)(target_020c94f4 + 0x1C8)) =
      ((target_020ba9c0[idx + 1] * scale) >> 12);
  (*(int *)(scene + 0x461A0)) = 0;
  (*(int *)(scene + 0x461A8)) = 0;
  ApplySpriteIfEnabled((scene + 0x411C8), 0x1BC);
  PlaySoundEffect(scene + 0x42890, 273);
}