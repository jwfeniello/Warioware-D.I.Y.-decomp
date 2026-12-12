/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SpawnSceneMotionSprite ov011_021e19d8_usa_SpawnSceneMotionSprite
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define gRandom target_01ffe200
#define SetSpritePosition_021e0318 target_021e0318
#define SpawnSceneMotionEffect target_021e17ac
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern int target_021e34fc[];
extern u8 gRandom[];
void SetSpritePosition_021e0318(u8 *, short, short), SetControlVisibility(u8 *, int),
    SetSpriteAnimationIndex(u8 *, int), SpawnSceneMotionEffect(u8 *, short, short, int);
int RandomRangeInclusive_01ff80b4(u8 *, int, int);
}
struct Sprite {
  u8 head[200];
  u8 animation[168];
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
