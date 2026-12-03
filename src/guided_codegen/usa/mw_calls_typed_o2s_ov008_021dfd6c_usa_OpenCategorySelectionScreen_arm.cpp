typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
typedef short s16;
struct Pair {
  int words[2];
};
extern "C" {
extern u8 target_021a0a6c[];
extern u8 target_021e5da8[];
extern u8 target_020ca010[];
extern u8 target_021a0b48[];
extern u8 target_021e63d0[];
extern u8 target_021a2760[];
extern u8 target_021a0b34[];
extern u8 target_021e5da6[];
extern u8 target_021a0ad0[];
extern u8 target_021cad24[];
extern u8 target_021a2d24[];
extern u8 target_021a0b20[];
extern u8 target_021e63f0[];
extern u8 target_021e6400[];
extern u8 target_020bfc00[];
extern u8 target_021e63a4[];
extern u8 target_021e6410[];
extern u8 target_021e63b0[];
extern u8 target_020c94f4[];
extern u8 target_0219f010[];
extern int target_021a2c34;
void target_02003b50(u8 *);
void target_02009380(u8 *, u8 *, int, int);
void target_0200ee2c(u8 *, int);
void target_0200604c(u8 *, int);
void target_02005f30(u8 *, int);
void target_0200ef44(u8 *, int, int);
void target_0200ea20(u8 *, int);
int target_02007eb0(int);
void target_02011960(u8 *, int, int);
void target_0202c25c(u8 *);
void target_02012198(u8 *, int, int, int, int);
void target_0200136c(u8 *);
void target_02005f8c(u8 *, int);
void target_02005ba4(u8 *, int);
int target_02039df4();
void target_02038de4(u8 *, u8 *);
void target_02007a58(u8 *, u8 *, int);
void target_020088e0(int, u8 *, int, int);
void target_02003e9c(u8 *);
void target_0200e47c(u8 *);
u8 *target_0200c3cc(u8 *, int);
void target_02008e20(u8 *, int);
void target_020085c0(int, int);
}

struct Save {
  u8 prefix[0x6b6];
  u8 unlocked[3];
};

extern "C" void ov008_021dfd6c_usa_OpenCategorySelectionScreen(u8 *s) {
  s32 temp_r3;
  s32 temp_r3_2;
  s32 var_r3;

  if (*(u8 *)(target_021cad24 + 0xB08) != 0) {
    target_0202c25c(target_021a2d24);
  }
  target_02003b50(target_020c94f4);
  *(s32 *)(target_020c94f4 + 0x10) = 0x11;
  *(s32 *)(target_020c94f4 + 0x138) = 0x17;
  *(s32 *)(target_020c94f4 + 0x14C) = 1;
  *(s32 *)(target_020c94f4 + 0x158) = 4;
  *(s32 *)(target_020c94f4 + 0x170) = 1;
  *(s32 *)(target_020c94f4 + 0x18C) = 2;
  *(s32 *)(target_020c94f4 + 0x190) = 1;
  *(s32 *)(target_020c94f4 + 0x194) = 0;
  *(s32 *)(target_020c94f4 + 0x1E8) = 8;
  target_02003e9c(target_020c94f4);
  target_0200136c(target_021e63a4);
  target_02007a58((0xC * target_02007eb0(0x14)) + target_021a0a6c,
                  target_021e63b0, 0);
  target_02007a58((0xC * target_02007eb0(0x24)) + target_021a0a6c,
                  target_021e63b0, 0);
  target_020088e0(0x34, target_021e63d0, 0, 1);
  target_02009380(target_021a0ad0, target_021e63f0, 0, 0);
  target_02009380(target_021a0b20, target_021e6400, 0, 0);
  target_02009380(target_021a0b48, target_021e6410, 0, 0);
  target_02008e20(target_021a0b34, 0U);
  target_020085c0(0x25, 0);
  u8 *save = target_021a2d24;
  for (; target_021a2c34 < 3; ++target_021a2c34) {
    if ((save + target_021a2c34)[0x6b6])
      break;
  }
  if (target_021a2c34 == 3) {
    target_021a2c34 = 0;
    target_0200ea20(s + 0x22B94, 0);
  }
  temp_r3 = target_021a2c34 << 6;
  target_0200ef44(((target_021a2c34 * 0x170) + (s + 0x22744)),
                  *(short *)(target_021e5da6 + temp_r3),
                  *(short *)(target_021e5da8 + temp_r3));
  temp_r3_2 = target_021a2c34 << 6;
  target_0200ef44(s + 0x22B94, *(short *)(target_021e5da6 + temp_r3_2),
                  *(short *)(target_021e5da8 + temp_r3_2));
  target_02011960(s + 0x22E74, 0, 0);
  target_02011960(s + 0x22FE4, 0, 0);
  target_02011960(s + 0x23154, 0, 0);
  target_0200e47c(s + 0x22D04);
  target_0200e47c(s + 0x22E74);
  target_0200e47c(s + 0x22FE4);
  target_0200e47c(s + 0x23154);
  target_0200ee2c(s + 0x22D04, 0);
  target_0200ee2c(s + 0x22E74, 0);
  target_0200ee2c(s + 0x22FE4, 0);
  target_0200ee2c(s + 0x23154, 0);
  target_0200ea20(s + 0x2266C, 1);
  target_0200ea20(s + 0x23714, 0);
  target_0200ea20(s + 0x24A9C, 0);
  target_0200ea20(s + 0x252A4, 0);
  target_0200ea20(s + 0x273F4, 0);
  target_0200ea20(s + 0x2A5AC, 0);
  target_0200ea20(s + 0x2EB84, 0);
  target_0200ea20(s + 0x2F7DC, 0);
  target_02012198(s + 0x2FA44, 1, 0x10, 1, 1U);
  *(Pair *)(s + 0x2faf8) = *(Pair *)target_020bfc00;
  target_0200604c(target_020ca010, 0x15);
  if (target_02039df4() != 0) {
    target_02005f30(target_020ca010, 0x150);
    target_02005ba4(s + 0x2265c, 0x139);
  } else {
    target_02005f8c(target_020ca010, 16);
  }
  target_02038de4(s,
                  target_0200c3cc(target_021a2760, target_021a2c34 + 0x40006));
  *(s32 *)(target_0219f010 + 0xD8) = 0x1E;
  *(s8 *)(target_0219f010 + 0xD3) = 1;
}
