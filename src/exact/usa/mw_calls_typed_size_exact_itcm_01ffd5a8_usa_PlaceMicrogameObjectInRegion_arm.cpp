typedef unsigned char u8;

struct Obj {
  u8 pad0[8];
  int px, py;
  u8 pad1[0x34 - 0x10];
  int rx1, ry1, rx2, ry2;
  u8 pad2[0x48 - 0x44];
  int vx, vy;
  u8 pad3[0x54 - 0x50];
  int kind;
  u8 pad4[0xb0 - 0x58];
  int adj[4][4];
  u8 pad5[0x2a14 - 0xf0];
};

struct Rng {
  u8 state[4];
};

struct Game {
  u8 *ctx;
  u8 pad[0x4c];
  Obj objs[14];
  u8 pad2[0x2779c - (0x50 + 14 * 0x2a14)];
  Rng rng;
};

extern "C" {
int target_02030fec(u8 *, int), target_02030964(u8 *, int),
    target_01ff80b4(Rng *, int, int), target_01ff97f0(Obj *, u8 *, Obj *, int);
}
static inline int pixel(int pos) { return (pos + 0x10000000) / 4096 - 65536; }


extern "C" void itcm_01ffd5a8_usa_PlaceMicrogameObjectInRegion(Game *s, int id,
                                                               int x1, int y1,
                                                               int x2, int y2,
                                                               bool unrestricted,
                                                               int attempts) {
  Obj *obj = &s->objs[id];
  obj->rx1 = x1;
  obj->ry1 = y1;
  obj->rx2 = x2;
  obj->ry2 = y2;
  int side = (target_02030fec(s->ctx, id) + 1) * 16;
  int kind = s->objs[id].kind;
  x1 = x1 + side / 2 - s->objs[id].adj[1][kind];
  x2 = x2 - side / 2 + s->objs[id].adj[0][kind] + 1;
  y1 = y1 + side / 2 - s->objs[id].adj[2][kind];
  y2 = y2 - side / 2 + s->objs[id].adj[3][kind] + 1;
  if (x1 > x2)
    x1 = x2 = (x1 + x2) / 2;
  if (y1 > y2)
    y1 = y2 = (y1 + y2) / 2;
  int x = 0, y = 0;
  if (unrestricted) {
    x = target_01ff80b4(&s->rng, x1, x2);
    y = target_01ff80b4(&s->rng, y1, y2);
  } else {
    int best = 0;
    for (int n = 0; n < attempts; ++n) {
      int cx = target_01ff80b4(&s->rng, x1, x2);
      int cy = target_01ff80b4(&s->rng, y1, y2);
      int nearest = 4096;
      s->objs[id].px = cx << 12;
      s->objs[id].py = cy << 12;
      bool overlap = false;
      for (int i = 0; i < 15; ++i) {
        if (id == i || !target_02030964(s->ctx, i))
          continue;
        Obj *other = &s->objs[i];
        if (other->px == 0x10000000 || other->py == 0x10000000)
          continue;
        if (target_01ff97f0(&s->objs[id], s->ctx, other, 1))
          overlap = true;
        int dx = cx - pixel(other->px), dy = cy - pixel(other->py);
        int dist = dx * dx + dy * dy;
        if (dist < nearest)
          nearest = dist;
      }
      if (!overlap) {
        x = cx;
        y = cy;
        break;
      }
      if (best <= nearest) {
        best = nearest;
        x = cx;
        y = cy;
      }
    }
  }
  s->objs[id].px = x << 12;
  s->objs[id].py = y << 12;
  s->objs[id].vx = 0;
  s->objs[id].vy = 0;
}
