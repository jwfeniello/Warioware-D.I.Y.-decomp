/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitFallingSceneParticles ov011_021e23ec_usa_InitFallingSceneParticles
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define SetSpriteAnimationIndex target_0200aa2c
#define ResetFallingSceneParticle target_021e25f4
/* NAMES END */
typedef unsigned char u8;
struct Particle {
  int x, y, dx, dy;
};
struct Field {
  u8 before[0x14f04];
  Particle items[24];
};
struct Sprite {
  u8 head[200], animation[168];
};
struct Sprites {
  u8 before[0xb70c];
  Sprite items[24];
};
extern "C" {
extern u8 target_01ffe200[];
int RandomRangeInclusive_01ff80b4(u8 *, int, int);
void SetSpriteAnimationIndex(u8 *, short), ResetFallingSceneParticle(u8 *, int);
}

extern "C" void InitFallingSceneParticles(u8 *s) {
  for (int i = 0; i < 24; i++) {
    int x = RandomRangeInclusive_01ff80b4(target_01ffe200, 8 * 4096, 248 * 4096);
    int y = RandomRangeInclusive_01ff80b4(target_01ffe200, 8 * 4096, 504 * 4096);
    ((Field *)s)->items[i].x = x;
    ((Field *)s)->items[i].y = y;
    int speed = RandomRangeInclusive_01ff80b4(target_01ffe200, 4096, 5 * 4096);
    ((Field *)s)->items[i].dx = 0;
    ((Field *)s)->items[i].dy = speed;
    int pattern = RandomRangeInclusive_01ff80b4(target_01ffe200, 0, 1);
    if (speed > 3 * 4096)
      SetSpriteAnimationIndex(((Sprite *)(s + 0xb70c))[i].animation, pattern * 3 + 69);
    else if (speed > 2 * 4096)
      SetSpriteAnimationIndex(((Sprite *)(s + 0xb70c))[i].animation, pattern * 3 + 70);
    else
      SetSpriteAnimationIndex(((Sprite *)(s + 0xb70c))[i].animation, pattern * 3 + 71);
  }
}
