/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SpawnTargetBurstParticles ov011_021e20c4_usa_SpawnTargetBurstParticles
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define SetSpriteAnimationIndex target_0200aa2c
#define SetSpritePosition_021e0318 target_021e0318
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_01ffe200[];
extern const short target_020ba9c0[];
int RandomRangeInclusive_01ff80b4(u8 *, int, int);
}
struct Widget {
  u8 bytes[368];
};
extern "C" {
extern const int target_021e34e0[];
void SetSpriteAnimationIndex(u8 *, short), SetSpritePosition_021e0318(u8 *, short, short),
    SetControlVisibility(u8 *, int);
}
struct Particle {
  u8 active;
  u8 pad[3];
  int frame, x, y, dx, dy;
};

extern "C" void SpawnTargetBurstParticles(u8 *s, short x,
                                                             short y,
                                                             int kind) {
  int count = target_021e34e0[kind];
  int made = 0;
  for (int i = 0; i < 32; ++i) {
    u8 *p = s + i * 24;
    Particle *slot = (Particle *)(p + 0x14c00);
    if (p[0x14c00])
      continue;
    slot->active = 1;
    *(int *)(p + 0x14c04) = 0;
    *(int *)(p + 0x14c08) = x << 12;
    *(int *)(p + 0x14c0c) = y << 12;
    switch (made % 6) {
    case 0:
      *(int *)(p + 85008) = RandomRangeInclusive_01ff80b4(target_01ffe200, -16384, 0);
      *(int *)(p + 85012) = RandomRangeInclusive_01ff80b4(target_01ffe200, -16384, 0);
      break;
    case 1:
      *(int *)(p + 85008) = RandomRangeInclusive_01ff80b4(target_01ffe200, 0, 16384);
      *(int *)(p + 85012) = RandomRangeInclusive_01ff80b4(target_01ffe200, -16384, 0);
      break;
    case 2:
      *(int *)(p + 85008) = RandomRangeInclusive_01ff80b4(target_01ffe200, 0, 16384);
      *(int *)(p + 85012) = RandomRangeInclusive_01ff80b4(target_01ffe200, 0, 16384);
      break;
    case 3:
      *(int *)(p + 85008) = RandomRangeInclusive_01ff80b4(target_01ffe200, -16384, 0);
      *(int *)(p + 85012) = RandomRangeInclusive_01ff80b4(target_01ffe200, 0, 16384);
      break;
    case 4:
    default:
      *(int *)(p + 85008) = RandomRangeInclusive_01ff80b4(target_01ffe200, -4096, 4096);
      *(int *)(p + 85012) = RandomRangeInclusive_01ff80b4(target_01ffe200, -4096, 4096);
      break;
    }
    short animation = RandomRangeInclusive_01ff80b4(target_01ffe200, 0, 2) + 66;
    u8 *w = ((Widget *)(s + 0x4334))[i + 48].bytes;
    SetSpriteAnimationIndex(w + 200, animation);
    SetSpritePosition_021e0318(w, x, y);
    SetControlVisibility(w, 1);
    ++made;
    if (!--count)
      break;
  }
}
