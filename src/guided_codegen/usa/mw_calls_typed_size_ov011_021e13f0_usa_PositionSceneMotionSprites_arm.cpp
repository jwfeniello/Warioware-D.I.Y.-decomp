/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionSceneMotionSprites ov011_021e13f0_usa_PositionSceneMotionSprites
#define SetSpritePosition_021e0318 target_021e0318
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define SpawnSceneMotionEffect target_021e17ac
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
/* NAMES END */
typedef unsigned char u8;
struct Slot {
  int state, timer;
  u8 data[76];
};
struct Event {
  u8 active, pad[3];
  int x, y, frame;
};
extern "C" {
extern int target_021e34fc[];
extern u8 target_01ffe200[];
void SetSpritePosition_021e0318(u8 *, short, short), SetControlVisibility(u8 *, int),
    SetSpriteAnimationIndex(u8 *, int), SpawnSceneMotionEffect(u8 *, short, short, int);
int RandomRangeInclusive_01ff80b4(u8 *, int, int);
}

extern "C" void PositionSceneMotionSprites(u8 *s, int i,
                                                              int x, int y) {
  u8 *p = s + 0x1496c + i * 84;
  SetSpritePosition_021e0318(s + 0x287c + (i + 6) * 368, x, y);
  SetSpritePosition_021e0318(s + 0x287c + (i + 12) * 368, x, y);
  int type = *(int *)(p + 0x44);
  if (*(int *)(p + 0x50)) {
    *(int *)(p + 0x48) = x;
    *(int *)(p + 0x4c) = y + target_021e34fc[type];
  }
  SetSpritePosition_021e0318(s + 0x287c + i * 368, *(int *)(p + 0x48), *(int *)(p + 0x4c));
}
