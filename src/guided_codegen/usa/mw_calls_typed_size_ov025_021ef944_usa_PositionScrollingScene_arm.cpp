/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionScrollingScene ov025_021ef944_usa_PositionScrollingScene
#define CopyTilemapRectangle target_0200906c
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define SetScrollingSceneSpriteAnimation target_021ef538
/* NAMES END */
typedef unsigned char u8;
extern "C" {
struct Display {
  u8 pad[0xbc];
  int primary;
  u8 pad2[0x124];
  int secondary;
};
void SetSpriteAnimationIndex(u8 *, int), SetControlVisibility(u8 *, int),
    SetScrollingSceneSpriteAnimation(u8 *, int);
extern Display target_020c94f4;
extern u8 target_021a0ae4[], target_021a0b34[];
void CopyTilemapRectangle(u8 *, int, int, int, int, u8 *, int, int);
}
extern "C" void PositionScrollingScene(u8 *scene,
                                                          int offset) {
  int x, scroll, digits, start, i;
  scroll = offset >> 12;
  if (scroll > 256) {
    target_020c94f4.primary = scroll - 256;
    target_020c94f4.secondary = scroll - 256;
    if (scene[0x44fe1]) {
      CopyTilemapRectangle(target_021a0ae4, 0, 0, 48, 24, scene + 0x427f4, 32, 0);
      CopyTilemapRectangle(target_021a0b34, 0, 0, 48, 24, scene + 0x42808, 32, 0);
    } else {
      CopyTilemapRectangle(target_021a0ae4, 0, 0, 48, 24, scene + 0x427a4, 32, 0);
      CopyTilemapRectangle(target_021a0b34, 0, 0, 48, 24, scene + 0x427b8, 32, 0);
    }
  } else {
    target_020c94f4.primary = scroll;
    target_020c94f4.secondary = scroll;
    if (scene[0x44fe1]) {
      CopyTilemapRectangle(target_021a0ae4, 0, 0, 64, 24, scene + 0x427f4, 0, 0);
      CopyTilemapRectangle(target_021a0b34, 0, 0, 64, 24, scene + 0x42808, 0, 0);
    } else {
      CopyTilemapRectangle(target_021a0ae4, 0, 0, 64, 24, scene + 0x427a4, 0, 0);
      CopyTilemapRectangle(target_021a0b34, 0, 0, 64, 24, scene + 0x427b8, 0, 0);
    }
  }
  x = 124 - scroll;
  if (x < -32 || scene[0x44fe1]) {
    x += 384;
    SetSpriteAnimationIndex(scene + 0x43104, 13);
    if (scene[0x44fe1] || scene[0x44fed])
      SetControlVisibility(scene + 0x4303c, 1);
  }
  *(short *)(scene + 0x43050) = x;
  start = 128 - scroll;
  digits = start;
  if (digits < -32 || scene[0x44fe1]) {
    digits += 384;
    int score = *(int *)(scene + 0x411f8);
    if (score > 999)
      score = 999;
    SetScrollingSceneSpriteAnimation(scene, score);
    if (scene[0x44fe1])
      for (i = 0; i < 3; i++)
        SetControlVisibility(scene + 0x4290c + i * 0x170, 1);
  }
  *(short *)(scene + 0x43d40) = start;
  *(short *)(scene + 0x43d42) = 99;
  for (i = 0; i < 3; i++) {
    u8 *sprite = scene + i * 0x170;
    *(short *)(sprite + 0x42920) = digits - 16 + i * 16;
    *(short *)(sprite + 0x42922) = 99;
  }
}
