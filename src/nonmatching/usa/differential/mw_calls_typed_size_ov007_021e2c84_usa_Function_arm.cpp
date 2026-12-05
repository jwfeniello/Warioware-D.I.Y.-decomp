typedef unsigned char u8;
typedef short s16;
typedef int s32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))

extern "C" int target_0200c558(int, int, int, int, int);
extern "C" void target_021e3360(void *);
extern "C" void target_0200f084(void *, int, int, int, int);
extern "C" void target_021e3cb0(void *, int);
extern "C" int target_020b3f68(int, int);
extern "C" u8 target_020c94f4[];
extern "C" u8 target_021e5f00[];
extern "C" u8 target_021e6000[];
extern "C" u8 target_021e6300[];
extern "C" u8 target_021e6500[];
extern "C" u8 target_021e6600[];

extern "C" void ov007_021e2c84_usa_Function(u8 *self) {
  u8 *a = self + 0x11000;
  if (I32(a, 0x93c) != 0) {
    I32(a, 0x93c)--;
    I32(a, 0x92c) = target_0200c558(8 - I32(a, 0x93c), 0, 8, I32(a, 0x934),
                                    I32(a, 0x930));
  }
  I32(target_020c94f4, 0xd0) = I32(a, 0x92c) % 32 - 0x52;
  int scroll = I32(a, 0x92c);
  int q = scroll / 16;
  int m = scroll % 16;
  if (I32(a, 0x940) != q)
    target_021e3360(self);
  S16(self, 0x85d2) = (I32(a, 0xc44 + I32(a, 0xc40) * 4) - q) * 16 + 0x5a - m;
  if (I32(a, 0x93c) != 0)
    target_0200f084(self + 0x872c, 0x7c,
                    (s16)((I32(a, 0xc44 + I32(a, 0xc40) * 4) - q) * 16 + 0x5a -
                          m),
                    0, 4);
  else
    target_0200f084(self + 0x872c, 0x7c,
                    (s16)((I32(a, 0xc44 + I32(a, 0xc40) * 4) - q) * 16 + 0x5a -
                          m),
                    8, 4);

  int b0 = S16(target_021e5f00, 4);
  int b1 = S16(target_021e6000, 0x84);
  int b2 = S16(target_021e6000, 0xc4);
  int b3 = S16(target_021e6300, 0x84);
  int b4 = S16(target_021e6500, 4);
  int b5 = S16(target_021e6600, 0x84);
  for (int i = 0; i < 6; i++) {
    int idx = I32(a, 0x944 + i * 4);
    if (a[0xfb5] == 0)
      target_021e3cb0(self, i);
    int r = target_0200c558(8 - I32(a, 0xc38), 0, 8,
                            I32(self, 0x11968 + idx * 4) << 12, 0);
    int off = (r >> 12) - m;
    int d = (I32(a, 0x944 + i * 4) - q) * 16;
    u8 *row = self + i * 0x170;
    u8 *row2 = self + i * 2 * 0x170;
    S16(row, 0x5212) = off + (b0 + d);
    S16(row2, 0x5ab2) = off + (b1 + d);
    S16(row2, 0x5c22) = off + (b2 + d);
    S16(row, 0x6bf2) = off + (b3 + d);
    S16(row, 0x7492) = off + (b4 + d);
    S16(row, 0x7d32) = off + (b5 + d);
  }
  if (I32(a, 0x964) == 0) {
    for (int j = 0; j < 9; j++)
      S16(self, j * 0x170 + 0x99f2) = I32(self, 0x11f88 + j * 4);
    S16(self, 0xa6e2) = S16(self, 0x99f2) - 2;
    S16(self, 0xa852) = S16(self, 0xa572) + 2;
    int r = target_020b3f68(I32(a, 0x92c) << 12, I32(a, 0x938));
    s16 t = (s16)((r * I32(a, 0xfac)) / 4096);
    for (int j = 0; j < 9; j++)
      S16(self, j * 0x170 + 0x99f2) += t;
    S16(self, 0xa6e2) += t;
    S16(self, 0xa852) += t;
  }
}
