typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
typedef short s16;
struct Pair {
  int words[2];
};
extern "C" {
extern u8 target_021a0ad0[];
extern u8 target_021a0ae4[];
extern u8 target_021cad24[];
extern u8 target_021e64d4[];
extern u8 target_021e56f4[];
extern u8 target_0219f010[];
extern u8 target_021a0b34[];
extern u8 target_021e63a4[];
extern u8 target_021e5da6[];
extern u8 target_021e56d0[];
extern u8 target_021a0b20[];
extern u8 target_021a0b5c[];
extern u8 target_021a2760[];
extern u8 target_020c94f4[];
extern u8 target_021a0af8[];
extern u8 target_021b5d24[];
extern u8 target_021a0a6c[];
extern u8 target_021e5da8[];
extern u8 target_021e64c4[];
extern u8 target_021a0b48[];
extern u8 target_020bfc00[];
extern int target_021a2bf0;
extern int target_021a2bec;
extern int target_021a2c34;
void target_02011960(u8 *, int, int);
void target_0200ef44(u8 *, int, int);
int target_0202da58(u8 *);
void target_020088e0(int, u8 *, int, int);
void target_021e3244(u8 *);
void target_0200136c(u8 *);
void target_02008e20(u8 *, int);
void target_0200ea20(u8 *, int);
void target_02038de4(u8 *, u8 *);
void target_02038ca0(u8 *, u8 *, u8 *);
void target_02009380(u8 *, u8 *, int, int);
void target_0200ee2c(u8 *, int);
void target_02012198(u8 *, int, int, int, int);
void target_021e2c6c(u8 *);
void target_021e2f18(u8 *);
u8 *target_0200c3cc(u8 *, int);
void target_0200d840(u8 *, int);
void target_0200d814(u8 *);
void target_020085c0(int, int);
void target_02007a58(u8 *, u8 *, int);
void target_0200e4a4(u8 *);
void target_0200aa2c(u8 *, int);
int target_02007eb0(int);
void target_02003e9c(u8 *);
void target_0200e560(u8 *, int, int);
void target_021e2d8c(u8 *);
void target_02003b50(u8 *);
}

struct Panel {
  u8 data[36];
  u8 animation[332];
};

extern "C" void ov008_021e08e0_usa_OpenCategoryRecordScreen(u8 *s) {
  s32 temp_r3;
  s32 temp_r3_2;
  u8 *temp_r8;
  s32 var_r2;
  s32 var_r7;
  s32 var_r9;

  *(u8 **)(target_021cad24 + 0xB2C) = target_021b5d24;
  target_02003b50(target_020c94f4);
  *(s32 *)(target_020c94f4 + 0x10) = 0x17;
  *(s32 *)(target_020c94f4 + 0x138) = 0x1F;
  *(s32 *)(target_020c94f4 + 0x14C) = 1;
  *(s32 *)(target_020c94f4 + 0x158) = 4;
  *(s32 *)(target_020c94f4 + 0x188) = 5;
  *(s32 *)(target_020c94f4 + 0x18C) = 2;
  *(s32 *)(target_020c94f4 + 0x190) = 1;
  *(s32 *)(target_020c94f4 + 0x194) = 3;
  *(s32 *)(target_020c94f4 + 0x1E8) = 0;
  target_02003e9c(target_020c94f4);
  target_0200136c(target_021e63a4);
  target_02007a58((0xC * target_02007eb0(0x14)) + target_021a0a6c,
                  target_021e64c4, 0);
  target_02007a58((0xC * target_02007eb0(0x24)) + target_021a0a6c,
                  target_021e64c4, 0);
  target_020088e0(0x34, target_021e64d4, 0, 1);
  target_020085c0(0x25, 0);
  target_020085c0(0x27, 0);
  target_02009380(target_021a0ad0, ((u8 **)target_021e56d0)[target_021a2c34], 0,
                  0);
  target_02009380(target_021a0b48, ((u8 **)target_021e56f4)[target_021a2c34], 0,
                  0);
  target_02008e20(target_021a0ae4, 0U);
  target_02008e20(target_021a0af8, 0U);
  target_02008e20(target_021a0b20, 0U);
  target_02008e20(target_021a0b34, 0U);
  target_02008e20(target_021a0b5c, 0U);
  *(s8 *)(target_021a0ad0 + 0x24) = 1;
  *(s8 *)(target_021a0ad0 + 0x38) = 1;
  *(s8 *)(target_021a0ad0 + 0x88) = 1;
  *(s8 *)(target_021a0ad0 + 0x9C) = 1;
  temp_r3 = target_021a2c34 << 6;
  target_0200ef44(((target_021a2c34 * 0x170) + (s + 0x22744)),
                  *(short *)(target_021e5da6 + temp_r3),
                  *(short *)(target_021e5da8 + temp_r3));
  temp_r3_2 = target_021a2c34 << 6;
  target_0200ef44(s + 0x22B94, *(short *)(target_021e5da6 + temp_r3_2),
                  *(short *)(target_021e5da8 + temp_r3_2));
  var_r7 = 0;
  do {
    temp_r8 = ((var_r7 + 3) * 0x170) + (s + 0x24B74);
    target_0200d814(temp_r8 + 0x24);
    target_0200e560(temp_r8, 0, 0);
    var_r7 += 1;
  } while (var_r7 < 2);
  target_0200d840(((Panel *)(s + 0x24b74))[target_021a2bec + 3].animation, 3);
  target_0200ea20(s + 0x2266C, 0);
  target_0200ea20(s + 0x23714, 0);
  target_0200ea20(s + 0x24A9C, 1);
  target_02011960(s + 0x237EC, 0, target_021a2c34 + 1);
  target_0200ee2c(s + 0x237EC, 1);
  target_0200e4a4(s + 0x2395C);
  target_0200e4a4(s + 0x23ACC);
  target_0200ea20(s + 0x23DAC, 1);
  target_0200ea20(s + 0x252A4, 1);
  target_0200ea20(s + 0x2593C, 0);
  target_0200ea20(s + 0x273F4, 0);
  target_0200ea20(s + 0x2A5AC, 0);
  target_0200ea20(s + 0x2EB84, 0);
  target_0200ea20(s + 0x2F7DC, 0);
  switch (target_021a2c34) {
  case 1:
    target_0200ea20(s + 0x2EB84,
                    target_0202da58(s + 0x24C8 + (target_021a2bec << 0x10)));
    break;
  case 2:
    target_0200ea20(s + 0x2F7DC,
                    target_0202da58(s + 0x24C8 + (target_021a2bec << 0x10)));
    break;
  }
  switch (target_021a2c34) {
  case 0:
    target_021a2bf0 = target_021a2bec + 1;
    break;
  case 1:
    target_021a2bf0 = target_021a2bec + 3;
    break;
  case 2:
    target_021a2bf0 = target_021a2bec + 5;
    break;
  }
  target_0200aa2c(s + 0x24714, (s16)(target_021a2bf0 + 0x51));
  var_r9 = 0;
  do {
    if (target_0202da58(s + 0x24C8 + (var_r9 << 0x10)) == 0) {
      var_r2 = 1;
    } else {
      var_r2 = 0;
    }
    target_02011960(((var_r9 * 0x170) + (s + 0x24B74)), 0,
                    (target_021a2c34 * 6) + var_r2);
    var_r9 += 1;
  } while (var_r9 < 2);
  target_02011960(s + 0x244DC, 0, target_021a2c34);
  target_02012198(s + 0x2FA44, 1, 0x10, 1, 1U);
  *(Pair *)(s + 0x2faf8) = *(Pair *)target_020bfc00;
  target_021e2c6c(s);
  target_021e2d8c(s);
  target_021e2f18(s);
  target_021e3244(s);
  target_02038de4(s,
                  target_0200c3cc(target_021a2760, target_021a2c34 + 0x40003));
  target_02038ca0(s, (s + 0x22528),
                  target_0200c3cc(target_021a2760, target_021a2c34 + 0x3000B));
  *(s32 *)(target_0219f010 + 0xD8) = 0;
  *(s8 *)(target_0219f010 + 0xD3) = 0;
}