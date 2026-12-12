/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SpawnSceneMotionSprite ov011_021e19d8_usa_SpawnSceneMotionSprite
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define SetSpritePosition_021e0318 target_021e0318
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
struct Sprite {
  u8 head[200];
  u8 animation[168];
};
struct Pool {
  u8 before[0xda64];
  Sprite items[48];
};
struct Events {
  u8 prefix[0x14b94];
  Event entries[6];
};

extern "C" void SpawnSceneMotionSprite(u8 *s, short x,
                                                          short y) {
  u8 *p = s + 0xda64 + *(int *)(s + 0x14bf4) * 368;
  *(short *)(p + 20) = x;
  *(short *)(p + 22) = y;
  SetControlVisibility(s + 0xda64 + *(int *)(s + 0x14bf4) * 368, 1);
  SetSpriteAnimationIndex(((Sprite *)(s + 0xda64))[*(int *)(s + 0x14bf4)].animation,
                  38);
  if (++*(int *)(s + 0x14bf4) >= 48)
    *(int *)(s + 0x14bf4) = 0;
}
