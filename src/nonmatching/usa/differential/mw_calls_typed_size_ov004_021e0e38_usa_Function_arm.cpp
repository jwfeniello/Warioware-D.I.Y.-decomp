typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;

extern "C" void target_021e0d4c(void *, int);
extern "C" void target_021ea290(void *, int, int);
extern "C" void target_021e3b8c(void *, int);
extern "C" void target_020399c8(void *, int);
extern "C" void target_020116a4(void *, int);
extern "C" void target_0200ea20(void *, int);
extern "C" void target_02037bd4(void *, void *, int, int, int);
extern "C" void target_0200ef78(void *, void *);
extern "C" void target_02039948(void *);
extern "C" void target_02043688(void *);
extern "C" void target_02043aa0(void *, int);
extern "C" void target_02043ae4(void *, int);
extern "C" int target_0200c3cc(void *, int);
extern "C" void target_021e4cbc(void *, int);
extern "C" void target_021e612c(void *, int);
extern "C" void target_021e27e0(void *, int);
extern "C" void target_021e657c(void *, int);
extern "C" void target_0200ef44(void *, int, int);
extern "C" void target_021e5084(void *, int);
extern "C" void target_021e6170(void *);
extern "C" void target_0200f610(void *, int);
extern "C" void target_0200f53c(void *, int);
extern "C" void target_0200f5e0(void *, int);
extern "C" void target_0200f520(void *, int);
extern "C" void target_0200f67c(void *, int);
extern "C" int target_021ea560(void *, int);
extern "C" int target_021ea4b8(void *, int);
extern "C" void target_021e4c34(void *, void *);
extern "C" void target_021e4764(void *, int);
extern "C" void target_021e54b8(void *, int);
extern "C" void target_021e5214(void *, int);
extern "C" void target_021e37e4(void *);
extern "C" void target_021e5a4c(void *, int, int);
extern "C" void target_021e57ac(void *);
extern "C" void target_021e5928(void *, int, int);
extern "C" void target_021e5c2c(void *, int);
extern "C" void target_021e605c(void *, int);
extern "C" void target_021e4eb4(void *, void *, int, int, int, int, int, int,
                                int);
extern "C" void target_021e5d04(void *, int, int);
extern "C" void target_021e5fcc(void *, int, int);
extern "C" void target_020118bc(void *, int, int, int);
extern "C" void target_02012198(void *, int, int, int, int);

extern "C" u8 target_021a5847[];
extern "C" u8 target_021a2b5c[];
extern "C" u8 target_021a2760[];
extern "C" u8 target_021a2b73[];
extern "C" u8 target_021a2b71[];
extern "C" u8 target_021a2b72[];
extern "C" s16 target_021a2b76;
extern "C" int target_021cb878;
extern "C" u8 target_021eb480[];
extern "C" u8 target_021ea6c4[];
extern "C" u8 target_021ea6dc[];
extern "C" u8 target_020bfc00[];

#define W(o) (*(int *)(self + (o)))
#define H(o) (*(s16 *)(self + (o)))
#define B(o) (self[(o)])
#define T(o) (*(int *)(target_021eb480 + (o)))
#define P38 (self ? self + 0x38 : (u8 *)0)
#define LINK(at, f, lo)                                                           \
  do {                                                                         \
    *(u8 **)(self + (at)) = P38;                                               \
    W(f) = T(lo);                                                       \
    W((f) + 4) = T((lo) + 4) - 0x70;                                          \
  } while (0)
#define MSG(id) target_02043ae4(self + 0x23e8, target_0200c3cc(target_021a2760, (id)))
#define SETBIT0(o, c)                                                          \
  do {                                                                         \
    if (c)                                                                     \
      B(o) = (B(o) & ~1) | 1;                                                  \
    else                                                                       \
      B(o) = B(o) & ~1;                                                        \
  } while (0)
#define LOW5(o, v) (B(o) = (B(o) & ~0x1f) | (v))
#define G76 ((int)target_021a2b76)

extern "C" void ov004_021e0e38_usa_Function(u8 *self, int mode) {
  int i;
  int k;
  int n;
  target_021e0d4c(self, 0);
  target_021ea290(self, 0, 0);
  B(0x3a18) = 0;
  B(0x3a19) = 0;
  B(0x2b42) = 0;
  switch (mode) {
  case 0:
    target_021e3b8c(self, mode);
    target_020399c8(self + 0x156c0, 0);
    W(0x1110c) = 0x1000;
    W(0x11110) = 0x1000;
    H(0x11114) = 0;
    W(0x11288) = 0x1000;
    W(0x1128c) = 0x1000;
    H(0x11290) = 0;
    target_020116a4(self + 0xf608, 1);
    target_020116a4(self + 0xf6e0, 1);
    target_0200ea20(self + 0x104b8, 0);
    if (target_021a5847[0]) {
      target_0200ea20(self + 0x10ec8, 1);
      target_0200ea20(self + 0x10908, 1);
    } else {
      target_0200ea20(self + 0x10ec8, 0);
      target_0200ea20(self + 0x10908, 0);
    }
    switch (target_021a2b5c[0]) {
    case 0:
      target_02037bd4(self, self + 0x10d58, 0, 0, 0);
      target_0200ef78(self + 0x10d58, self + 0x10628);
      break;
    case 1:
      target_02037bd4(self, self + 0x10d58, 0, 0, 0);
      target_0200ef78(self + 0x10d58, self + 0x10798);
      break;
    case 2:
      target_02037bd4(self, self + 0x10d58, 0, 1, 0);
      target_0200ef78(self + 0x10d58, self + 0x10908);
      break;
    }
    target_02039948(self + 0x101d8);
    target_02043688(self + 0x23e8);
    target_02043aa0(self + 0x23e8, 0x18);
    switch (W(0x2b50)) {
    case 1:
      MSG(0x8016b);
      break;
    case 2:
      MSG(0x8016a);
      break;
    case 3:
      MSG(0x80169);
      break;
    default:
      target_021e4cbc(self, mode);
      break;
    }
    if (B(0x2b48) == 0)
      target_021e612c(self, 2);
    break;
  case 2:
    target_021e3b8c(self, mode);
    target_020399c8(self + 0x156c0, 1);
    target_020116a4(self + 0xfa40, 1);
    target_0200ea20(self + 0x15830, 0);
    target_02039948(self + 0x156c0);
    target_021e27e0(self, target_021a2b73[0]);
    target_02043688(self + 0x23e8);
    target_02043aa0(self + 0x23e8, 0x18);
    switch (W(0x2b50)) {
    case 4:
      MSG(0x8016e);
      break;
    case 6:
      MSG(0x80171);
      break;
    case 7:
      MSG(0x80170);
      break;
    case 8:
      MSG(0x8016d);
      break;
    default:
      target_021e4cbc(self, mode);
      break;
    }
    break;
  case 3:
    target_020399c8(self + 0x156c0, 1);
    if (B(0x2b4a) == 0)
      target_021e657c(self, 3);
    B(0x2b4a) = 0;
    k = target_021a2b71[0];
    B(0x2b70) = 1;
    target_020116a4(self + 0xfb18, 1);
    target_0200ef78(self + 0x17c20, self + 0x16f30 + (k + 10) * 0x170);
    LINK(0x23bdc, 0x23bdc + 4, 0x370);
    target_0200ef44(self + 0x23b84, 0x104, 0x1c);
    target_02039948(self + 0x17210);
    target_021e5084(self, k);
    break;
  case 1:
    B(0x2b3e) = 0x10;
    B(0x2b3f) = 0xc;
    B(0x2b72) = 0;
    B(0x2b49) = 0;
    H(0x2b5e) = 0;
    W(0x2b54) = 3;
    H(0x2b6c) = 1;
    H(0x2b6e) = 0;
    target_021e3b8c(self, mode);
    target_021e657c(self, 1);
    B(0x2b70) = 1;
    target_020116a4(self + 0xf7b8, 1);
    target_020116a4(self + 0xf968, 1);
    target_020116a4(self + 0xf890, 1);
    target_0200ea20(self + 0x11780, 0);
    target_021e6170(self);
    target_0200f610(self + 0x11bd0, 0x30);
    target_0200f53c(self + 0x118f0, 0x30);
    LINK(0x19658, 0x19658 + 0x44, 0x310);
    LOW5(0x19622, 0xf);
    LOW5(0x19623, 0xa);
    LINK(0x197c8, 0x197c8 + 0x44, 0x448);
    LOW5(0x19792, 0xf);
    LOW5(0x19793, 0xa);
    *(u8 **)(self + 0x23b14) = P38;
    W(0x23b18) = T(0x1f8);
    W(0x23b1c) = T(0x1fc);
    W(0x23b70) = T(0x138);
    W(0x23b74) = T(0x13c) - 0x70;
    target_0200ef44(self + 0x23abc, 0, -4);
    LINK(0x23bdc, 0x23bdc + 4, 0x478);
    target_0200ef44(self + 0x23b84, 0x104, 0x1c);
    LINK(0x19938, 0x19994, 0x480);
    n = target_021ea560(self, mode);
    n -= target_021ea4b8(self, mode);
    target_0200ef44(self + 0x198e0, 0x78, (s16)(n * 32 + 0x30));
    LINK(0x187f8, 0x187f8 + 4, 0x230);
    LINK(0x18688, 0x18688 + 0x44, 0x490);
    LOW5(0x18652, 0x14);
    LOW5(0x18653, 0xf);
    target_021e4c34(self, self + 0x114a0);
    for (i = 1; i <= 12; i++)
      target_02037bd4(self, self + 0x18630 + i * 0x170, B(0x2b72), 0, 0);
    target_021e4764(self, target_021ea4b8(self, mode));
    n = target_021ea560(self, mode);
    SETBIT0(0x11bfc, *(int *)(self + n * 4 + 0x2b74) == 1);
    target_02043688(self + 0x23e8);
    target_02043aa0(self + 0x23e8, 0x18);
    if (W(0x2b50) == 9)
      MSG(0x80020);
    else
      target_021e4cbc(self, mode);
    break;
  case 4: {
    u8 tbl[3];
    tbl[0] = target_021ea6c4[0];
    tbl[1] = target_021ea6c4[1];
    tbl[2] = target_021ea6c4[2];
    k = target_021a2b71[0];
    target_020399c8(self + 0x156c0, 1);
    n = tbl[k];
    B(0x2b3e) = n;
    B(0x2b3f) = n - 4;
    B(0x2b72) = 1;
    B(0x2b49) = 0;
    H(0x2b5e) = 0;
    W(0x2b54) = 3;
    H(0x2b6c) = 1;
    H(0x2b6e) = 0;
    target_021e657c(self, 4);
    B(0x2b70) = 0;
    target_020116a4(self + 0xfcc8, 1);
    target_020116a4(self + 0xfda0, 1);
    target_021e6170(self);
    LINK(0x19658, 0x19658 + 0x44, 0x18);
    LOW5(0x19622, 0xf);
    LOW5(0x19623, 0xa);
    LINK(0x197c8, 0x197c8 + 0x44, 0x4b8);
    LOW5(0x19792, 0xf);
    LOW5(0x19793, 0xa);
    *(u8 **)(self + 0x23b14) = P38;
    W(0x23b18) = T(0x250);
    W(0x23b1c) = T(0x254);
    W(0x23b70) = T(0xe8);
    W(0x23b74) = T(0xec) - 0x70;
    target_0200ef44(self + 0x23abc, 0, -4);
    LINK(0x19938, 0x19994, 0x268);
    n = target_021ea560(self, mode);
    n -= target_021ea4b8(self, mode);
    target_0200ef44(self + 0x198e0, 0x78, (s16)(n * 32 + 0x30));
    LINK(0x187f8, 0x187f8 + 4, 0x120);
    LINK(0x18688, 0x18688 + 0x44, 0x500);
    LOW5(0x18652, 0x14);
    LOW5(0x18653, 0xf);
    LINK(0x23bdc, 0x23bdc + 4, 0x510);
    target_0200ef44(self + 0x23b84, 4, 0x1c);
    target_02039948(self + 0x19ea0);
    for (i = 1; i <= 12; i++)
      target_02037bd4(self, self + 0x18630 + i * 0x170, B(0x2b72), 0, 0);
    target_02037bd4(self, self + 0x1a180, 0, k, 0);
    target_021e54b8(self, k);
    target_021e5214(self, target_021ea4b8(self, mode));
    break;
  }
  case 5:
    target_021e37e4(self);
    target_021e3b8c(self, mode);
    target_020399c8(self + 0x21480, 2);
    target_020116a4(self + 0xfe78, 1);
    target_0200ea20(self + 0x218d0, 0);
    target_0200f610(self + 0x21d20, 0x30);
    LINK(0x23ca4, 0x23ca4 + 4, 0x280);
    target_02039948(self + 0x21480);
    target_021e5a4c(self, 5, G76);
    B(0x2b42) = 1;
    target_0200ef78(self + 0x1e230, self + 0x1b430 + G76 * 0x170);
    target_021e57ac(self);
    SETBIT0(0x21d4c, *(int *)(self + G76 * 4 + 0x2bb4) == 3);
    target_02043688(self + 0x23e8);
    target_02043aa0(self + 0x23e8, 0x18);
    if (W(0x2b50) == 10)
      MSG(0x800e4);
    else if (W(0x2b50) == 11)
      MSG(0x800e3);
    else
      target_021e4cbc(self, mode);
    break;
  case 6:
    target_021cb878 = G76;
    W(0x2b44) = 0;
    target_020116a4(self + 0xff50, 1);
    switch (target_021a2b72[0]) {
    case 0:
      target_0200ea20(self + 0x22730, 0);
      break;
    case 1:
      target_0200ea20(self + 0x225c0, 0);
      target_0200ea20(self + 0x22450, 0);
      break;
    }
    LINK(0x23ca4, 0x23ca4 + 4, 0x58);
    LINK(0x23d6c, 0x23d6c + 4, 0x30);
    target_0200ef44(self + 0x23d14, -0x100, 0);
    LINK(0x23e34, 0x23e34 + 4, 0x8);
    target_0200ef44(self + 0x23ddc, 0x100, 0);
    target_021e5928(self, 6, G76);
    target_021e5c2c(self, G76);
    target_021e5a4c(self, 6, G76);
    break;
  case 7:
    target_020116a4(self + 0x10028, 1);
    target_021e605c(self, G76);
    break;
  case 8:
    W(0x2b44) = *(int *)(self + *(int *)(*(u8 **)self - 0xc) + 0x20);
    B(0x2b4b) = 0;
    LINK(0x23ca4, 0x23ca4 + 4, 0x298);
    break;
  case 9: {
    int a0, a1, b0, b1;
    B(0x2b71) = 0;
    target_020116a4(self + 0x10100, 1);
    target_0200f5e0(self + 0x23870, 0x30);
    target_0200f520(self + 0x23700, 0x30);
    target_0200f67c(self + 0x23590, 0x30);
    *(u8 **)(self + 0x23ca4) = P38;
    a0 = T(0x2b0);
    a1 = T(0x2b4) - 0x70;
    W(0x23ca8) = a0;
    W(0x23cac) = a1;
    b0 = T(0x2b8);
    b1 = T(0x2bc) - 0x70;
    W(0x23d00) = b0;
    W(0x23d04) = b1;
    target_021e4eb4(self, self + 0x232b0, target_021ea6dc[G76], 0, 1, b0, b1,
                    a0, a1);
    target_021e5d04(self, G76, B(0x2b71));
    target_021e5fcc(self, G76, B(0x2b71));
    if (B(0x2b71) >= target_021ea6dc[G76] - 1) {
      SETBIT0(0x2389c, 1);
      SETBIT0(0x2372c, 0);
    } else {
      SETBIT0(0x2389c, 0);
      SETBIT0(0x2372c, 1);
    }
    SETBIT0(0x235bc, B(0x2b71) != 0);
    break;
  }
  }
  target_020118bc(self + 0x3a28, W(0x2c48), W(0x2c4c), 0);
  H(0x3a3c) = 0x80;
  H(0x3a3e) = 0x74;
  *(u8 **)(self + 0x3a80) = P38;
  target_0200ea20(self + 0x3a28, 0);
  *(u8 **)(self + 0x23a38) = P38;
  SETBIT0(0x23a01, 1);
  if (mode == 8)
    target_02012198(self + 0x239e0, 1, 8, 1, 1);
  else
    target_02012198(self + 0x239e0, 1, 0x10, 1, 1);
  W(0x23a94) = *(int *)target_020bfc00;
  W(0x23a98) = *(int *)(target_020bfc00 + 4);
}
