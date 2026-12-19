/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_UpdateScoreScreen ov025_021ee8ec_usa_UpdateSceneScroll
#define gScreens target_020c94f4
#define CopyTilemapRectangle target_0200906c
#define LinearInterpolate target_0200c4b8
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
/* NAMES END */
typedef unsigned char u8;
extern "C" {
int LinearInterpolate(int, int, int, int, int);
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
extern "C" void NineVoltStage_UpdateScoreScreen(u8 *scene, int time) {
  int frame = time >> 12;
  if (!scene[0x44fe2]) {
    if (frame >= 61 && frame <= 240)
      (*(int *)(scene + 0x44fdc)) =
          LinearInterpolate(frame, 61, 240, 0, 384 << 12);
    else if (frame < 60)
      (*(int *)(scene + 0x44fdc)) = 0;
    if ((*(int *)(scene + 0x44fdc)) >= (384 << 12)) {
      (*(int *)(scene + 0x44fdc)) = 384 << 12;
      scene[0x44fe2] = 1;
    }
  }
  if (((*(int *)(scene + 0x44fdc)) >> 12) > 256) {
    gScreens.primary = ((*(int *)(scene + 0x44fdc)) >> 12) - 256;
    gScreens.secondary = ((*(int *)(scene + 0x44fdc)) >> 12) - 256;
    CopyTilemapRectangle(gMainBg1, 0, 0, 48, 24, scene + 0x42894, 32, 0);
    CopyTilemapRectangle(gSubBg1, 0, 0, 48, 24, scene + 0x428a8, 32, 0);
  } else {
    gScreens.primary = ((*(int *)(scene + 0x44fdc)) >> 12);
    gScreens.secondary = ((*(int *)(scene + 0x44fdc)) >> 12);
  }
  *(short *)(scene + 0x43050) = 124 - ((*(int *)(scene + 0x44fdc)) >> 12);
  int x = 128 - ((*(int *)(scene + 0x44fdc)) >> 12);
  for (int i = 0; i < 3; i++) {
    u8 *sprite = scene + i * 0x170;
    *(short *)(sprite + 0x42920) = x - 16 + i * 16;
    *(short *)(sprite + 0x42922) = 99;
  }
  for (int i = 0; i < 3; i++)
    *(short *)(scene + 0x43eb0 + i * 0x170) =
        512 + (14 + i * 8) - ((*(int *)(scene + 0x44fdc)) >> 12);
}
