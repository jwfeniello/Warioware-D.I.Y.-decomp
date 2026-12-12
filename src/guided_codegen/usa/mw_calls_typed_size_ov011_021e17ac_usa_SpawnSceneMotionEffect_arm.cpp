/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SpawnSceneMotionEffect ov011_021e17ac_usa_SpawnSceneMotionEffect
#define PlaySoundEffect target_02005ba4
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define SndPlayerSetTrackPan target_0208c3d0
#define SetSpritePosition_021e0318 target_021e0318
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
    SetSpriteAnimationIndex(u8 *, int), target_021e17ac(u8 *, short, short, int);
int RandomRangeInclusive_01ff80b4(u8 *, int, int);
}
struct Sprite {
  u8 head[200];
  u8 animation[168];
};
struct Pool {
  u8 before[0x4334];
  Sprite items[48];
};
struct Events {
  u8 prefix[0x14b94];
  Event entries[6];
};

extern "C" {
void PlaySoundEffect(u8 *, int), SndPlayerSetTrackPan(u8 *, int, int);
}

extern "C" void SpawnSceneMotionEffect(u8 *s, short x,
                                                          short y,
                                                          int special) {
  u8 *p = s + 0x4334 + *(int *)(s + 0x14b90) * 368;
  *(short *)(p + 20) = x;
  *(short *)(p + 22) = y;
  SetControlVisibility(s + 0x4334 + *(int *)(s + 0x14b90) * 368, 1);
  SetSpriteAnimationIndex(((Sprite *)(s + 0x4334))[*(int *)(s + 0x14b90)].animation,
                  37);
  if (++*(int *)(s + 0x14b90) >= 48)
    *(int *)(s + 0x14b90) = 0;
  if (s[0x150bd])
    PlaySoundEffect(s + 0x150c0, 323);
  else if (special)
    PlaySoundEffect(s + 0x150c0, 320);
  else
    PlaySoundEffect(s + 0x150c0, 318);
  int pan = x - 128;
  if (pan < -128)
    pan = -128;
  if (pan > 127)
    pan = 127;
  SndPlayerSetTrackPan(s + 0x150c0, 65535, pan);
}
