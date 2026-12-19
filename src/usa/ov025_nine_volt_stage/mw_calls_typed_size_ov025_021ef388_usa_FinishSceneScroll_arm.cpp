/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_IsSessionIntroDone ov025_021ef388_usa_FinishSceneScroll
#define gScreens target_020c94f4
#define CopyTilemapRectangle target_0200906c
#define StartInterpolationReversed target_0200c558
#define PlaySoundEffect target_02005ba4
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
/* NAMES END */

typedef unsigned char u8;
extern "C" {
int StartInterpolationReversed(int, int, int, int, int);
void PlaySoundEffect(u8 *, int);
struct Display {
  u8 pad[0xbc];
  int primary;
  u8 pad2[0x124];
  int secondary;
};
extern Display gScreens;
extern u8 gMainBg1[], gSubBg1[];
void CopyTilemapRectangle(u8 *, int, int, int, int, u8 *, int, int);
}
extern "C" int NineVoltStage_IsSessionIntroDone(u8 *scene, int time) {
  int frame = time >> 12;
  if (frame >= 151 && frame <= 240) {
    (*(int *)(scene + 0x44fdc)) =
        StartInterpolationReversed(frame, 151, 240, 0, 384 << 12);
    if (!scene[0x44ff8]) {
      PlaySoundEffect(scene + 0x44ff0, 0x118);
      scene[0x44ff8] = 1;
    }
  }
  if (((*(int *)(scene + 0x44fdc)) >> 12) > 256) {
    gScreens.primary = ((*(int *)(scene + 0x44fdc)) >> 12) - 256;
    gScreens.secondary = ((*(int *)(scene + 0x44fdc)) >> 12) - 256;
    CopyTilemapRectangle(gMainBg1, 0, 0, 48, 24, scene + 0x42380, 32, 0);
    CopyTilemapRectangle(gSubBg1, 0, 0, 48, 24, scene + 0x423e4, 32, 0);
  } else {
    gScreens.primary = ((*(int *)(scene + 0x44fdc)) >> 12);
    gScreens.secondary = ((*(int *)(scene + 0x44fdc)) >> 12);
  }
  *(short *)(scene + 0x438f0) = 128 - ((*(int *)(scene + 0x44fdc)) >> 12);
  *(short *)(scene + 0x43d40) = 512 - ((*(int *)(scene + 0x44fdc)) >> 12);
  for (int i = 0; i < 3; i++)
    *(short *)(scene + 0x43eb0 + i * 0x170) =
        142 + 8 * i - ((*(int *)(scene + 0x44fdc)) >> 12);
  return frame >= 240;
}
