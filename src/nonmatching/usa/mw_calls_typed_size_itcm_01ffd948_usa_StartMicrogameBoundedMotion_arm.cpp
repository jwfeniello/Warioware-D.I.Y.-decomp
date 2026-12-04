typedef unsigned char u8;
typedef unsigned short u16;
#define F(p, n) (*(int *)((p) + (n)))
extern "C" {
int target_02030fec(u8 *, int), target_0208f860(int, int),
    target_020b3f68(int, int);
unsigned target_01ff8024(u8 *);
extern const int target_020b7d28[];
extern const short target_020ba9c0[];
}

extern "C" void itcm_01ffd948_usa_StartMicrogameBoundedMotion(u8 *s, int id) {
  int offset = id * 0x2a14;
  int size = (target_02030fec(*(u8 **)s, id) + 1) * 16;
  u8 *o = s + offset;
  u8 *b = o + F(o, 0xa4) * 4;
  int half = size / 2;
  int left = F(o, 0x84) + half - F(b, 0x110),
      right = F(o, 0x8c) - half + F(b, 0x100) + 1,
      top = F(o, 0x88) + half - F(b, 0x120),
      bottom = F(o, 0x90) - half + F(b, 0x130) + 1;
  int x = F(o, 0x58), y = F(o, 0x5c);
  if (F(o, 0x98) == 0 && F(o, 0x9c) == 0) {
    u16 *angle = (u16 *)(s + 0x94 + offset);
    *angle = target_01ff8024(s + 0x2779c);
    id = target_020b7d28[F(o, 0x6c)];
    switch (F(o, 0x7c)) {
    case 2:
      if (x < (left << 12) || x > (right << 12) || y < (top << 12) ||
          y > (bottom << 12)) {
        int dx = (((left + right) << 12) / 2 - x) / 4096,
            dy = (((top + bottom) << 12) / 2 - y) / 4096;
        *angle = target_020b3f68(target_0208f860(dy, dx) << 15, 0x3243);
      }
      F(o, 0x98) = id * target_020ba9c0[(*angle >> 4) * 2 + 1] / 4096;
      F(o, 0x9c) = id * target_020ba9c0[(*angle >> 4) * 2] / 4096;
      break;
    case 3:
      if (target_01ff8024(s + 0x2779c) & 1)
        F(o, 0x98) = -id / 2;
      else
        F(o, 0x98) = id / 2;
      F(o, 0x9c) = 0;
      break;
    }
  }
}