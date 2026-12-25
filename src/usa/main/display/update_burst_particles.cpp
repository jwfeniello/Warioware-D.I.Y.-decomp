typedef unsigned char u8;
typedef unsigned int u32;
typedef long long s64;

struct Vec16 {
  short x, y;
};

struct Burst {
  u8 pad0[0x18];
  int left;      // 0x18: the canvas on the screen
  int right;     // 0x1c
  int top;       // 0x20
  int bottom;    // 0x24
  u8 pad1[0x3c - 0x28];
  int speed;     // 0x3c
  int height;    // 0x40
  int width;     // 0x44
  int count;     // 0x48
  u8 pad2[4];
  int radius;    // 0x50
  u8 pad3[4];
  int lastRadius; // 0x58
  u8 pad4[4];
  u32 stage;     // 0x60
  Vec16 *pos;    // 0x64
  Vec16 *vel;    // 0x68
  u8 pad5[0x78 - 0x6c];
  int color;     // 0x78
};

extern "C" u32 NextMicrogameRandomValue(void *);
extern "C" u8 gRandom[];
extern "C" int FX_Sqrt(int);
extern "C" void DrawCanvasLine(Burst *, int, int, int, int, int);

#define FX32_ONE 0x1000
#define FX_MUL(a, b) ((int)(((s64)(a) * (b) + 0x800) >> 12))
#define MAX_RADIUS 700
#define LAST_STAGE 16

/* One frame of the canvas clear with lines that shoot out from the middle in all
 * directions, drawn in the blank colour; wave after wave, each with more speed.
 * Returns 1 after the last. A line's end is its start plus its direction times
 * the growth of the squared radius, so it gets faster outwards. */
extern "C" int UpdateBurstParticles(Burst *b) {
  int w, h, q, quadrant, len;
  int i;

  if (b->speed == 0) {
    /* A new wave: a random direction for each line, one eighth of the circle after
     * the other, and a start a little way from the middle. */
    w = b->width;
    h = b->height;
    q = w >> 2;
    for (i = 0; i < b->count; i++) {
      quadrant = i % 8;
      len = NextMicrogameRandomValue(gRandom) % (u32)q + 2;
      int dx, dy;
      if (quadrant < 4) {
        dx = NextMicrogameRandomValue(gRandom) % (FX32_ONE + 1u);
        dy = FX_Sqrt(FX32_ONE - FX_MUL(dx, dx));
      } else {
        dy = NextMicrogameRandomValue(gRandom) % (FX32_ONE + 1u);
        dx = FX_Sqrt(FX32_ONE - FX_MUL(dy, dy));
      }
      if (quadrant & 1)
        dx = -dx;
      if (quadrant & 2)
        dy = -dy;
      int x = dx * len;
      int y = dy * len;
      x = b->left + (h >> 1) + (x >> 12);
      y = b->top + (w >> 1) + (y >> 12);
      b->pos[i].x = x;
      b->pos[i].y = y;
      b->vel[i].x = dx;
      b->vel[i].y = dy;
    }
    b->speed = 4;
    b->radius = b->stage * 10 + 100;
    b->lastRadius = 0;
  } else {
    int last = b->lastRadius;
    int radius = b->radius;
    int growth = radius * radius - last * last;
    /* Short steps are drawn again from the same start until they are long enough. */
    int commit = growth > 0xa000;
    if (commit)
      b->lastRadius = radius;
    for (i = 0; i < b->count; i++) {
      int dx = b->vel[i].x;
      if (dx == 0 && b->vel[i].y == 0)
        continue;
      int dy = b->vel[i].y;
      int oldX = b->pos[i].x;
      int oldY = b->pos[i].y;
      int x = oldX + (FX_MUL(dx, growth) >> 12);
      int y = oldY + (FX_MUL(dy, growth) >> 12);
      DrawCanvasLine(b, oldX, oldY, x, y, b->color);
      if (commit) {
        b->pos[i].x = x;
        b->pos[i].y = y;
      }
      if (x < b->left || x >= b->right || y < b->top || y >= b->bottom) {
        /* out of the canvas: this line is done */
        b->vel[i].x = 0;
        b->vel[i].y = 0;
      }
    }
  }

  int radius = b->radius;
  if (radius > MAX_RADIUS) {
    if (b->stage > LAST_STAGE)
      return 1;
    b->stage += 2;
    b->speed = 0;
  } else {
    b->radius = radius + b->speed;
    b->speed = b->speed + b->stage * 2;
  }
  return 0;
}
