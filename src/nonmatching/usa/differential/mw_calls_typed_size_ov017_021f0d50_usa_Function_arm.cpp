typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))

typedef int (*StepFn)(int *);

extern "C" void target_02095524(int, void *, int);
extern "C" int target_0200c3cc(void *, int);
extern "C" int target_0208a018(void *, int);
extern "C" void target_01ff8398(void *, int);
extern "C" void target_01ff842c(void *, int, int, int, int, int);
extern "C" u8 *target_021f1290(void *, int);
extern "C" s8 *target_0208a060(void *, int);
extern "C" void target_01ff89bc(void *, int, int, int);
extern "C" u8 target_021ff932[];
extern "C" u8 target_021a2760[];
extern "C" u8 target_021ff958[];
extern "C" s32 target_021ff8f0[4];
extern "C" s32 target_021a2c94;

static inline u8 *hdr(u8 *obj) { return *(u8 **)(*(u8 **)obj + 8); }

extern "C" void ov017_021f0d50_usa_Function(u8 *self, int arg) {
  u8 *d = self + 0x1d000;
  u16 sl = *(u16 *)(target_021ff932 + I32(d, 0xe34) * 6 + I32(d, 0xe38) * 2);
  U16(self, 0x1de50) = sl;
  U16(self, 0x1de52) = sl;
  u8 *buf = self + 0x1de54;
  I32(d, 0xe4c) = (s32)buf;
  I32(d, 0xe48) = 0;
  u8 *obj = self + 0x2504 + I32(d, 0xe38) * 8;
  target_02095524(0, buf, U16(self, 0x1de50) * U16(self, 0x1de52));
  int st = target_0200c3cc(target_021a2760, S16(self, 0x51fa) + 0xe001d);
  for (int i = 0; i < I32(d, 0xe24); i++) {
    for (int j = 0; j < 11; j++)
      ((StepFn)I32(obj, 4))(&st);
    st++;
  }
  for (int i = 0; i < S16(self, 0x1de20); i++)
    ((StepFn)I32(obj, 4))(&st);
  int ch = target_0208a018(obj, ((StepFn)I32(obj, 4))(&st));
  target_01ff8398(self + 0x2574, 0);
  target_01ff842c(self + 0x2574, 4, 4, 0x18, 0x18, target_021ff958[d[0xe3c] - 1]);
  if (ch != 0xffff) {
    u8 *bits = target_021f1290(obj, ch);
    int h = target_0208a060(obj, ch)[2];
    int w = hdr(obj)[1];
    int r6 = target_0208a060(obj, ch)[0];
    int ox = (sl - w) / 2;
    int sx = (0x20 - w) / 2;
    int oy = (sl - h) / 2;
    int sy = (0x20 - h) / 2;
    int mode = I32(d, 0xe30);
    if (mode == 1 || mode == 3) {
      int t = ox;
      ox = oy;
      oy = t;
      t = sx;
      sx = sy;
      sy = t;
    }
    int bit = 0;
    u8 *base = buf + oy;
    int lim = sl - 2;
    int fp, r8;
    for (int y = 0; y < hdr(obj)[1]; y++) {
      int ry = (w - 1) - y;
      int hm = h - 1;
      for (int x = 0; x < hdr(obj)[0]; x++) {
        if ((u8)(*bits << bit) & 0x80) {
          switch (I32(d, 0xe30)) {
          case 0:
            fp = y;
            r8 = d[0xe2c] ? hm - (x + r6) : x + r6;
            break;
          case 1:
            r8 = ry;
            fp = d[0xe2c] ? hm - (x + r6) : x + r6;
            break;
          case 2:
            fp = ry;
            r8 = d[0xe2c] ? x + r6 : hm - (x + r6);
            break;
          case 3:
            r8 = y;
            fp = d[0xe2c] ? x + r6 : hm - (x + r6);
            break;
          }
          int row = ox + fp;
          int rowoff = sl * row;
          base[r8 + rowoff] = d[0xe3c];
          target_01ff89bc(self + 0x2574, sy + r8, sx + fp, d[0xe3c]);
          if (target_021a2c94 == 2) {
            s32 n[4];
            n[0] = target_021ff8f0[0];
            n[1] = target_021ff8f0[1];
            n[2] = target_021ff8f0[2];
            n[3] = target_021ff8f0[3];
            if (r8 >= 1)
              n[0] = oy + r8 - 1 + rowoff;
            if (r8 <= lim)
              n[1] = oy + r8 + 1 + rowoff;
            if (fp >= 1)
              n[2] = sl * (row - 1) + (oy + r8);
            if (fp <= lim)
              n[3] = sl * (row + 1) + (oy + r8);
            for (int k = 0; k < 4; k++) {
              int idx = n[k];
              if (idx >= 0 && buf[idx] == 0) {
                if (d[0xe3c] == 1)
                  buf[idx] = 0xe;
                else
                  buf[idx] = 1;
              }
            }
          }
        }
        if (bit == 7) {
          bit = 0;
          bits++;
        } else {
          bit++;
        }
      }
    }
  }
  d[0xdec] = 1;
  I32(d, 0xdf0) = arg;
}
