/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneMotionEvents ov011_021e18fc_usa_UpdateSceneMotionEvents
#define gRandom target_01ffe200
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define SpawnSceneMotionEffect target_021e17ac
#define SetSpritePosition_021e0318 target_021e0318
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef unsigned char u8;
struct Event {
  u8 active, pad[3];
  int x, y, frame;
};
extern "C" {
extern int target_021e34fc[];
extern u8 gRandom[];
void SetSpritePosition_021e0318(u8 *, short, short), SetControlVisibility(u8 *, int),
    SetSpriteAnimationIndex(u8 *, int), SpawnSceneMotionEffect(u8 *, short, short, int);
int RandomRangeInclusive_01ff80b4(u8 *, int, int);
}
struct Events {
  u8 prefix[0x14b94];
  Event entries[6];
};

extern "C" void UpdateSceneMotionEvents(u8 *s) {
  short x;
  for (int i = 0; i < 6; i++) {
    Event *e;
    e = (Event *)(s + i * 16 + 0x14b94);
    if (!(((Events *)s)->entries[i].active))
      continue;
    if ((((Events *)s)->entries[i].frame) % 8 == 0) {
      x = (((Events *)s)->entries[i].x) +
          RandomRangeInclusive_01ff80b4(gRandom, -24, 24);
      short y = (((Events *)s)->entries[i].y) +
                RandomRangeInclusive_01ff80b4(gRandom, -16, 16);
      SpawnSceneMotionEffect(s, x, y, 1);
    }
    if (++(((Events *)s)->entries[i].frame) > 64)
      e->active = 0;
  }
}
