/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateFallingSceneParticles ov011_021e24f4_usa_UpdateFallingSceneParticles
#define ResetFallingSceneParticle target_021e25f4
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define SetSpriteAnimationIndex target_0200aa2c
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

struct Field2 { u8 before[0x150a8]; int scale; };
struct SprE { u8 a[0x14]; short x, y; u8 b[0x16c - 0x18]; short pal; u8 c[2]; };
struct Spr { u8 before[0xb70c]; SprE items[24]; };
#pragma always_inline on
static inline int FxMul(int a, int b) { return (int)(((long long)a * b + 0x800) >> 12); }

static inline void Place(u8 *sp, short pal, int x, int y) { *(short *)(sp + 0xb878) = pal; *(short *)(sp + 0xb720) = x; *(short *)(sp + 0xb722) = y; }
static inline void Pos(u8 *sp, int x, int y) { *(short *)(sp + 0xb720) = x; *(short *)(sp + 0xb722) = y; }

extern "C" void UpdateFallingSceneParticles(u8 *s) {
  for (int i = 0; i < 24; i++) {
    u8 *q = s + i * 16;
    int scale = *(int *)(s + 0x150a8);
    int dy = FxMul(((Field *)s)->items[i].dy, scale);
    int dx = FxMul(((Field *)s)->items[i].dx, scale);
    ((Field *)s)->items[i].x += dx;
    ((Field *)s)->items[i].y += dy;
    int *px = (int *)(q + 0x14f04);
    int *py = (int *)(q + 0x14f08);
    int x = ((Field *)s)->items[i].x >> 12;
    int y = ((Field *)s)->items[i].y >> 12;
    if (y > 520) {
      ResetFallingSceneParticle(s, i);
      x = *px >> 12;
      y = *py >> 12;
    }
    if (y > 256) {
      ((Spr *)s)->items[i].pal = 24;
      ((Spr *)s)->items[i].x = x;
      ((Spr *)s)->items[i].y = y - 256;
    } else {
      ((Spr *)s)->items[i].pal = 40;
      ((Spr *)s)->items[i].x = x;
      ((Spr *)s)->items[i].y = y;
    }
  }
}