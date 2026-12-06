typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
int target_02030fec(u8 *, int), target_0208f860(int, int),
    target_020b3f68(int, int);
unsigned target_01ff8024(u8 *);
extern const int target_020b7d28[];
extern const short target_020ba9c0[];
}

struct Rec {
  u8 pad0[0x58];
  int x, y;
  u8 pad60[0x6c - 0x60];
  int speedIndex;
  u8 pad70[0x7c - 0x70];
  int mode;
  u8 pad80[0x84 - 0x80];
  int left, top, right, bottom;
  u16 angle;
  u8 pad96[2];
  int vx, vy;
  u8 padA0[4];
  int which;
  u8 padA8[0x100 - 0xa8];
  int r100[4], r110[4], r120[4], r130[4];
  u8 pad140[0x2a14 - 0x140];
};

struct State {
  Rec rec[4];
};

extern "C" void itcm_01ffd948_usa_StartMicrogameBoundedMotion(u8 *s, int id) {
  State *st = (State *)s;
  int size = (target_02030fec(*(u8 **)s, id) + 1) * 16;
  Rec *o = &st->rec[id];
  int w = o->which;
  int half = size / 2;
  int left = o->left + half - o->r110[w],
      right = o->right - half + o->r100[w] + 1,
      top = o->top + half - o->r120[w],
      bottom = o->bottom - half + o->r130[w] + 1;
  int sp;
  int x = o->x, y = o->y;
  if (o->vx == 0 && o->vy == 0) {
    u16 a = target_01ff8024(s + 0x2779c);
    st->rec[id].angle = a;
    sp = target_020b7d28[st->rec[id].speedIndex];
    switch (st->rec[id].mode) {
    case 2:
      if (x < (left << 12) || x > (right << 12) || y < (top << 12) ||
          y > (bottom << 12)) {
        int dx = (((left + right) << 12) / 2 - x) / 4096,
            dy = (((top + bottom) << 12) / 2 - y) / 4096;
        st->rec[id].angle = target_020b3f68(target_0208f860(dy, dx) << 15, 0x3243);
      }
      st->rec[id].vx = sp * target_020ba9c0[(st->rec[id].angle >> 4) * 2 + 1] / 4096;
      st->rec[id].vy = sp * target_020ba9c0[(st->rec[id].angle >> 4) * 2] / 4096;
      break;
    case 3: {
      int v;
      if (target_01ff8024(s + 0x2779c) & 1)
        v = -sp / 2;
      else
        v = sp / 2;
      st->rec[id].vx = v;
      st->rec[id].vy = 0;
    }
      break;
    }
  }
}
