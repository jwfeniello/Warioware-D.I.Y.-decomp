/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpSceneDigits ov025_021ee718_usa_SetUpSceneDigits
#define SetSpriteAnimationIndex target_0200aa2c
#define gPlayHighScores target_021a2c6c
#define CopyTilemapRectangle target_0200906c
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
#define SetSpriteAnimParams target_020118bc
#define SetControlVisibility target_0200ea20
#define AttachChildToVector_02010eb0 target_02010eb0
#define PlaySoundIfEnabled target_02005b84
/* NAMES END */

typedef unsigned char u8;
extern "C" {
extern unsigned short *gPlayHighScores;
extern u8 gMainBg1[], gSubBg1[];
void SetSpriteAnimParams(u8 *, int, int, int), SetControlVisibility(u8 *, int),
    SetSpriteAnimationIndex(u8 *, short), AttachChildToVector_02010eb0(u8 *, u8 *),
    CopyTilemapRectangle(u8 *, int, int, int, int, u8 *, int, int),
    PlaySoundIfEnabled(u8 *, int);
}
extern "C" void SetUpSceneDigits(u8 *scene) {
  unsigned short number = gPlayHighScores ? *gPlayHighScores : 0;
  for (int i = 0; i < 3; i++) {
    SetSpriteAnimParams(scene + 0x43e9c + i * 0x170, *(int *)(scene + 0x422f4),
                    *(int *)(scene + 0x422f8), 0);
    *(short *)(scene + 0x44008 + i * 0x170) = 24;
    *(short *)(scene + 0x43eb0 + i * 0x170) = 512 + (14 + 8 * i);
    *(short *)(scene + 0x43eb2 + i * 0x170) = 92;
    SetControlVisibility(scene + 0x43e9c + i * 0x170, 1);
  }
  SetSpriteAnimationIndex(scene + 0x43f64, (short)(22 + number / 100 % 10));
  SetSpriteAnimationIndex(scene + 0x440d4, (short)(22 + number / 10 % 10));
  SetSpriteAnimationIndex(scene + 0x44244, (short)(22 + number / 1 % 10));
  for (int i = 0; i < 3; i++)
    AttachChildToVector_02010eb0(scene + 0x2704, scene + 0x43e9c + i * 0x170);
  CopyTilemapRectangle(gMainBg1, 0, 0, 64, 24, scene + 0x42894, 0, 0);
  CopyTilemapRectangle(gSubBg1, 0, 0, 64, 24, scene + 0x428a8, 0, 0);
  PlaySoundIfEnabled(scene + 0x411c8, 0x1f3);
}
