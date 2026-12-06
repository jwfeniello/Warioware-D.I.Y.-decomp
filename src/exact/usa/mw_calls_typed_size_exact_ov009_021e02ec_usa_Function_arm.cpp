typedef unsigned char u8;
typedef short s16;
typedef int s32;

extern "C" {
extern u8 target_020c94f4[];
extern u8 target_021a2d24[];
extern u8 target_021a5855[];
extern u8 target_021a58d5[];
struct CAD { u8 pad[0xb08]; u8 f; }; extern CAD target_021cad24;
void target_02001c50(void *, int);
void target_021e0dcc(u8 *, int);
void target_0200ea20(void *, int);
void target_0200a90c(void *);
void target_0200f084(void *, int, int, int, int);
int target_0200c4e8(int, int, int, int, int);
int target_0200c558(int, int, int, int, int);
void target_021e06fc(u8 *, int);
}

#define W(o) (*(s32 *)(self + (o)))
#define H(o) (*(s16 *)(self + (o)))
#define B(o) (*(u8 *)(self + (o)))

extern "C" void ov009_021e02ec_usa_Function(u8 *self) {
  int i;
  int r4;
  int r5;
  int vb = *(s32 *)(*(u8 **)self - 0xc);
  target_02001c50(self + 0x11244, *(s32 *)(self + vb + 0x1c));
  switch (W(0x11244)) {
  case 0:
    for (i = 0; i < 0x80; i++) {
      if (*(self + i + 0x24e8) == 0) {
        target_021e0dcc(self, i);
        break;
      }
    }
    if (W(0x11250) > 0x78000)
      W(0x11248) = 1;
    break;
  case 1: {
    for (i = 0; i < 0x80; i++) {
      if (*(self + i + 0x24e8) == 0)
        target_021e0dcc(self, i);
    }
    int v = (12 - W(0x11250) / 4096) * 0x155;
    if (v < 1) {
      target_0200ea20(self + 0x10ff8, 0);
      v = 1;
    }
    W(0x110d0) = v;
    target_0200a90c(self + 0x110c0);
    if (W(0x11250) > 0x10000) {
      target_0200ea20(self + 0x10db0, 0);
      *(s32 *)(target_020c94f4 + 0x10) = 0x13;
      W(0x11248) = 2;
      W(0x1125c) = 0;
      for (i = 0; i < 0x80; i++) {
        if (*(self + target_021a2d24[0x2b31 + i] + 0x3b68) != 0) {
          W(0x1125c) = i;
          break;
        }
      }
      target_0200f084(self + 0xcfa0, 0x78, (s16)(W(0x1125c) * 0x13 + 0x18), 0,
                      4);
    }
    break;
  }
  case 2: {
    int lim;
    r4 = W(0x1125c) * 0x13;
    lim = (W(0x11258) - 7) * 0x13;
    if (r4 > lim)
      r4 = lim;
    if (r4 < 0)
      r4 = 0;
    W(0x11264) += 0xc;
    r5 = 0;
    if (W(0x11264) >= r4) {
      W(0x11264) = r4;
      r5 = 1;
    }
    *(s32 *)(target_020c94f4 + 0xc0) = W(0x11264) % 0x98;
    H(0x3e46) = (-W(0x11264)) % 0xab;
    H(0xcede) = -W(0x11264);
    if (W(0x11250) > 0x18000 && r5 != 0) {
      W(0x11264) = r4;
      W(0x11268) = r4;
      W(0x112b0) = 8;
      W(0x112ac) = W(0x112a4);
      W(0x112a8) = 0;
      int idx = target_021a5855[W(0x1125c)];
      W(0x11260) = idx;
      if (target_021a58d5[idx] == 1) {
        target_021a58d5[idx] = 2;
        target_021cad24.f = 1;
      }
      target_021e06fc(self, W(0x11260));
      B(0x3c08) &= ~0x80;
      B(0x3e50) &= ~0x80;
      B(0xd410) &= ~0x80;
      W(0x11248) = 3;
    }
    break;
  }
  case 3:
    if (W(0x11258) != 0 && W(0x11250) > 0x2000 && W(0x112b0) != 0) {
      W(0x112b0)--;
      W(0x112a4) =
          target_0200c4e8(8 - W(0x112b0), 0, 8, W(0x112ac), W(0x112a8));
    }
    break;
  case 4:
    if (W(0x112b0) != 0) {
      W(0x112b0)--;
      W(0x112a4) =
          target_0200c558(8 - W(0x112b0), 0, 8, W(0x112ac), W(0x112a8));
      if (W(0x112b0) == 0 && W(0x112a4) != 0) {
        W(0x112b0) = 8;
        W(0x112ac) = W(0x112a4);
        W(0x112a8) = 0;
        target_021e06fc(self, W(0x11260));
        W(0x11248) = 3;
      }
    }
    break;
  }
}
