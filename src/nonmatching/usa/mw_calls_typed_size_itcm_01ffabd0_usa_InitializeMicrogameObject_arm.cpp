typedef unsigned char u8;
#define FIELD(p, n) (*(int *)((p) + (n)))
extern "C" {
int target_02030964(u8 *, int), target_02030a34(u8 *, int, int),
    target_01ff80b4(u8 *, int, int);
void target_01ffd420(u8 *, int, int),
    target_01ffd5a8(u8 *, int, int, int, int, int, int, int);
}

extern "C" void itcm_01ffabd0_usa_InitializeMicrogameObject(u8 *s, int id) {
  u8 *obj = s + id * 0x2a14;
  (s + 0x50)[id * 0x2a14] = 0;
  if (id < 0 || id >= 15 || !target_02030964(*(u8 **)s, id) ||
      !target_02030a34(*(u8 **)s, id, 0))
    return;
  (s + 0x50)[id * 0x2a14] = 1;
  FIELD(obj, 0xa4) = FIELD(((u8 *)s + id * 0x6c0), 0x2bb8c);
  FIELD(obj, 0xa8) = FIELD(((u8 *)s + id * 0x6c0), 0x2bb90);
  FIELD(obj, 0xac) = FIELD(((u8 *)s + id * 0x6c0), 0x2bb94);
  obj[0x55] = 0;
  obj[0x56] = 0;
  FIELD(obj, 0xb0) = 0;
  switch (FIELD(((u8 *)s + id * 0x6c0), 0x2bbb8)) {
  case 0: {
    int x = FIELD(((u8 *)s + id * 0x6c0), 0x2bbc8),
        y = FIELD(((u8 *)s + id * 0x6c0), 0x2bbcc),
        x2 = FIELD(((u8 *)s + id * 0x6c0), 0x2bbd0),
        y2 = FIELD(((u8 *)s + id * 0x6c0), 0x2bbd4);
    FIELD(obj, 0x68) = 0;
    switch (FIELD(((u8 *)s + id * 0x6c0), 0x2bbbc)) {
    case 0:
      FIELD(obj, 0x58) = x << 12;
      FIELD(obj, 0x5c) = y << 12;
      target_01ffd420(s, id, 0);
      break;
    case 1:
      switch (FIELD(((u8 *)s + id * 0x6c0), 0x2bbc0)) {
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
    FIELD(obj, 0x70) = FIELD(((u8 *)s + id * 0x6c0), 0x2bbc4);
    FIELD(obj, 0x58) = 0x10000000;
    FIELD(obj, 0x5c) = 0x10000000;
    FIELD(obj, 0x60) = (FIELD(((u8 *)s + id * 0x6c0), 0x2bbc8) - 96) << 12;
    FIELD(obj, 0x64) = (FIELD(((u8 *)s + id * 0x6c0), 0x2bbcc) - 64) << 12;
    break;
  }
  {
    int rule = 1;
    for (;;) {
      if (!(rule < 6))
        break;
      if (obj[0x50])
        for (int pass = 0; pass < 6; ++pass)
          for (int i = 0; i < 6; ++i) {
            u8 *t = s + id * 0x480 + rule * 192 + i * 32;
            if (FIELD(t, 0x27804) == 2 && FIELD(t, 0x27808) == 1) {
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
              FIELD(obj + rule * 24 + i * 4, 0x2944) =
                  target_01ff80b4(s + 0x2779c, low, high);
            }
          }
      ++rule;
    }
  }
}