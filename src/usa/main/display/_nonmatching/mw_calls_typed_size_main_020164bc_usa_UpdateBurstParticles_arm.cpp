/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateBurstParticles main_020164bc_usa_UpdateBurstParticles
#define NextMicrogameRandomValue target_01ff8024
#define gRandom target_01ffe200
#define FX_Sqrt target_0208f6f8
#define DrawCanvasLine target_0201321c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;
typedef long long s64;

struct Vec16 {
  short x, y;
};

struct Burst {
  u8 pad0[0x18];
  int left;      // 0x18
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

/* One frame of the canvas clear with lines that shoot out from the middle in all
 * directions, drawn in the blank colour; wave after wave, each with more speed.
 * Returns 1 after the last. */
extern "C" int UpdateBurstParticles(Burst *b) {
  int i = 0;
  if (b->speed == 0) {
    int w = b->width;
    int h = b->height;
    int q = w >> 2;
    for (; i < b->count; i++) {
      int k = i % 8;
      int len = NextMicrogameRandomValue(gRandom) % (u32)q + 2;
      int dx, dy;
      if (k < 4) {
        dx = NextMicrogameRandomValue(gRandom) % 0x1001u;
        dy = FX_Sqrt(0x1000 - (int)(((s64)dx * dx + 0x800) >> 12));
      } else {
        dy = NextMicrogameRandomValue(gRandom) % 0x1001u;
        dx = FX_Sqrt(0x1000 - (int)(((s64)dy * dy + 0x800) >> 12));
      }
      if (k & 1)
        dx = -dx;
      if (k & 2)
        dy = -dy;
      int y = b->top + (w >> 1) + ((dy * len) >> 12);
      int x = b->left + (h >> 1) + ((dx * len) >> 12);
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
    int r = b->radius;
    int d = r * r - last * last;
    int commit = d > 0xa000;
    if (commit)
      b->lastRadius = r;
    for (; i < b->count; i++) {
      int vx = b->vel[i].x;
      if (vx == 0 && b->vel[i].y == 0)
        continue;
      int vy = b->vel[i].y;
      int ox = b->pos[i].x;
      int oy = b->pos[i].y;
      int nx = ox + ((int)(((s64)vx * d + 0x800) >> 12) >> 12);
      int ny = oy + ((int)(((s64)vy * d + 0x800) >> 12) >> 12);
      DrawCanvasLine(b, ox, oy, nx, ny, b->color);
      if (commit) {
        b->pos[i].x = nx;
        b->pos[i].y = ny;
      }
      if (nx < b->left || nx >= b->right || ny < b->top || ny >= b->bottom) {
        b->vel[i].x = 0;
        b->vel[i].y = 0;
      }
    }
  }
  int r = b->radius;
  if (r > 700) {
    if (b->stage > 16)
      return 1;
    b->stage += 2;
    b->speed = 0;
  } else {
    b->radius = r + b->speed;
    b->speed = b->speed + b->stage * 2;
  }
  return 0;
}
