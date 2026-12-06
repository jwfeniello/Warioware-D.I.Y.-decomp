typedef unsigned char u8;
#define FIELD(p, n) (*(int *)((p) + (n)))
#define OBJ (s + off)
#define CFG(n) FIELD(((u8 *)s + id * 0x6c0), n)
struct Obj { u8 b[0x2a14]; };
extern "C" {
int target_02030964(u8 *, int), target_02030a34(u8 *, int, int),
    target_01ff80b4(u8 *, int, int);
void target_01ffd420(u8 *, int, int),
    target_01ffd5a8(u8 *, int, int, int, int, int, int, int);
}

extern "C" void itcm_01ffabd0_usa_InitializeMicrogameObject(u8 *s, int id) {
  int nv;
  int off = id * 0x2a14;
  (s + 0x50)[off] = 0;
  if (id < 0 || id >= 15 || !target_02030964(*(u8 **)s, id) ||
      !target_02030a34(*(u8 **)s, id, 0))
    return;
  (s + 0x50)[off] = 1;
  u8 *obj = ((Obj *)s)[id].b;
  FIELD(obj, 0xa4) = CFG(0x2bb8c);
  FIELD(obj, 0xa8) = CFG(0x2bb90);
  FIELD(obj, 0xac) = CFG(0x2bb94);
  obj[0x55] = 0;
  obj[0x56] = 0;
  FIELD(obj, 0xb0) = 0;
  nv = off;
  switch (CFG(0x2bbb8)) {
  case 0: {
    int x = CFG(0x2bbc8), y = CFG(0x2bbcc), x2 = CFG(0x2bbd0),
        y2 = CFG(0x2bbd4);
    FIELD(OBJ, 0x68) = 0;
    switch (CFG(0x2bbbc)) {
    case 0:
      FIELD(OBJ, 0x58) = x << 12;
      FIELD(OBJ, 0x5c) = y << 12;
      target_01ffd420(s, id, 0);
      break;
    case 1:
      switch (CFG(0x2bbc0)) {
      case 0:
        target_01ffd5a8(s, id, x, y, x2, y2, 1, 24);
        break;
      case 1:
        target_01ffd5a8(s, id, x, y, x2, y2, 0, 24);
        break;
      }
      target_01ffd420(s, id, 0);
      break;
    }
    break;
  }
  case 1:
    FIELD(obj, 0x68) = 1;
    FIELD(obj, 0x70) = CFG(0x2bbc4);
    FIELD(obj, 0x58) = 0x10000000;
    FIELD(obj, 0x5c) = 0x10000000;
    FIELD(obj, 0x60) = (CFG(0x2bbc8) - 96) << 12;
    FIELD(obj, 0x64) = (CFG(0x2bbcc) - 64) << 12;
    break;
  }
  int rule, pass;
  u8 *o = s + nv;
  u8 *bb = s + id * 0x480;
  for (rule = 1; rule < 6; ++rule) {
    if (o[0x50]) {
      u8 *tb = bb + rule * 192;
      u8 *ob = o + rule * 24;
      for (pass = 0; pass < 6; ++pass)
        for (int i = 0; i < 6; ++i) {
          u8 *t = tb + i * 32;
          switch (FIELD(t, 0x27804)) { case 2: if (FIELD(t, 0x27808) == 1) {
          int low = FIELD(t, 0x2780c), high = FIELD(t, 0x27810);
          switch ((*(u8 **)s)[0xe605]) {
          case 0:
            if (low > 32)
              low = 32;
            if (high > 32)
              high = 32;
            break;
          case 1:
            if (low > 64)
              low = 64;
            if (high > 64)
              high = 64;
            break;
          }
          FIELD(ob + i * 4, 0x2944) =
              target_01ff80b4(s + 0x2779c, low, high); } }
        }
    }
  }
}
