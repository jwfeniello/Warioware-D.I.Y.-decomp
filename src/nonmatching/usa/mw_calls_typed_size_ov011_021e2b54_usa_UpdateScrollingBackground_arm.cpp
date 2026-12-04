typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned u32;
#define M2C_FIELD(p, t, k) (*(t)((u8 *)(p) + (k)))
extern "C" {
void target_02008fac(...), target_0200906c(...), target_0200ea20(...);
extern u8 target_020c94f4[];
extern u8 target_021a0ad0[];
extern u8 target_021a0af8[];
extern u8 target_021a0b20[];
extern u8 target_021a0b48[];
extern u8 target_021e36f8[];
extern u8 target_021e36fc[];
extern u8 target_021e38c8[];
extern u8 target_021e38cc[];
extern u8 target_021e38d0[];
extern u8 target_021e38d4[];
extern u8 target_021e4120[];
}

extern "C" void ov011_021e2b54_usa_UpdateScrollingBackground(u8 *arg0) {
  s16 temp_r6;
  s16 temp_r7;
  s32 temp_ip;
  s32 temp_r0;
  s32 temp_r0_2;
  s32 temp_r11;
  s32 temp_r1;
  s32 temp_r1_2;
  s32 temp_r1_3;
  s32 temp_r1_4;
  s32 temp_r1_5;
  s32 temp_r1_6;
  s32 temp_r2;
  s32 temp_r2_2;
  s32 temp_r2_3;
  s32 temp_r2_4;
  s32 temp_r2_5;
  s32 temp_r3;
  s32 temp_r3_2;
  s32 temp_r3_3;
  s32 temp_r3_4;
  s32 temp_r5_2;
  s32 temp_r5_3;
  s32 temp_r5_4;
  s32 temp_r5_5;
  s32 temp_r7_2;
  s32 var_r0;
  s32 var_r0_2;
  s32 var_r10;
  s32 var_r1;
  s32 var_r2;
  s32 var_r2_2;
  s32 var_r2_3;
  s32 var_r2_4;
  s32 var_r2_5;
  s32 var_r2_6;
  s32 var_r2_7;
  s32 var_r5;
  s32 var_r7;
  u32 temp_r2_6;
  u32 temp_r5;
  u32 temp_r8;
  u32 temp_r9;
  u8 *temp_r4;
  u8 *temp_r4_2;

  temp_r2 = M2C_FIELD(arg0, s32 *, 0x150A8);
  temp_r2_2 = M2C_FIELD(arg0, s32 *, 0x14f00) +
              (int)(((long long)temp_r2 * 0x1111 + 2048) >> 12);
  M2C_FIELD(arg0, s32 *, 0x14F00) = temp_r2_2;
  if (temp_r2_2 > 0x200000) {
    M2C_FIELD(arg0, s32 *, 0x14F00) =
        (s32)(M2C_FIELD(arg0, s32 *, 0x14F00) - 0x200000);
  }
  temp_r5_2 = 0 - ((s32)M2C_FIELD(arg0, s32 *, 0x14F00) >> 0xC);
  M2C_FIELD(target_020c94f4, s32 *, 0xB8) = temp_r5_2;
  temp_r0 = -0xC0 - ((s32)M2C_FIELD(arg0, s32 *, 0x14F00) >> 0xC);
  M2C_FIELD(target_020c94f4, s32 *, 0x1E0) = temp_r0;
  M2C_FIELD(target_020c94f4, s32 *, 0xC8) = temp_r5_2;
  M2C_FIELD(target_020c94f4, s32 *, 0x1F0) = temp_r0;
  var_r7 = 0;
  do {
    var_r5 = M2C_FIELD((target_021e4120 + (var_r7 << 6)), s16 *, 4) +
             ((s32)M2C_FIELD(arg0, s32 *, 0x14F00) >> 0xC);
    temp_r3 = (var_r7 * 0x170) + (s32)arg0;
    if (var_r5 > 0x100) {
      var_r5 -= 0x200;
    }
    var_r7 += 1;
    M2C_FIELD(temp_r3, s16 *, 0x13622) = (s16)var_r5;
  } while (var_r7 < 8);
  temp_r2_3 = M2C_FIELD(arg0, s32 *, 0x150A0);
  if (((s32)M2C_FIELD(arg0, s32 *, 0x1509C) > temp_r2_3) &&
      (*(int *)(target_021e36f8 + (temp_r2_3 * 8)) != 0)) {
    var_r0 = 1;
    temp_r3_2 = *(int *)(target_021e36fc + (temp_r2_3 * 8));
    temp_r1 = temp_r3_2 * 0x170;
    temp_r5_3 = (temp_r3_2 + 4) * 0x170;
    temp_r7 = M2C_FIELD((arg0 + temp_r1), s16 *, 0x13622);
    temp_r6 = M2C_FIELD((arg0 + temp_r5_3), s16 *, 0x13622);
    if (((s32)temp_r7 > -0x20) && ((s32)temp_r7 < 0xE0)) {
      var_r0 = 0;
    }
    if (((s32)temp_r6 > -0x20) && ((s32)temp_r6 < 0xE0)) {
      var_r0 = 0;
    }
    if (var_r0 != 0) {
      target_0200ea20(arg0 + 0x1360C + temp_r1, 1);
      target_0200ea20(arg0 + 0x1360C + temp_r5_3, 1);
      M2C_FIELD(arg0, s32 *, 0x150A0) =
          (s32)(M2C_FIELD(arg0, s32 *, 0x150A0) + 1);
    }
  }
  if (M2C_FIELD(arg0, s32 *, 0x15090) != M2C_FIELD(arg0, s32 *, 0x15094)) {
    temp_r2_4 = M2C_FIELD(arg0, s32 *, 0x150A0);
    if (((s32)M2C_FIELD(arg0, s32 *, 0x1509C) > temp_r2_4) &&
        (*(int *)(target_021e36f8 + (temp_r2_4 * 8)) == 0)) {
      temp_r5_4 = *(int *)(target_021e36fc + (temp_r2_4 * 8));
      temp_r8 = *(int *)(target_021e38d0 + (temp_r5_4 * 0x10));
      temp_r9 = *(int *)(target_021e38d4 + (temp_r5_4 * 0x10));
      temp_r11 = *(int *)(target_021e38c8 + (temp_r5_4 * 0x10));
      temp_r7_2 = *(int *)(target_021e38cc + (temp_r5_4 * 0x10));
      var_r10 = 0;
      do {
        temp_ip = var_r10 * 0x14;
        target_0200906c(arg0 + 0x24E4 + temp_ip, temp_r11, temp_r7_2, temp_r8,
                        temp_r9, arg0 + 0x2520 + temp_ip, temp_r11, temp_r7_2);
        var_r10 += 1;
      } while (var_r10 < 3);
      temp_r1_2 = M2C_FIELD(arg0, s32 *, 0x15094);
      if (M2C_FIELD(arg0, s32 *, 0x15088) == 0) {
        target_02008fac(target_021a0af8, 0,
                        (void *)((temp_r1_2 * 0x14) + (s32)(arg0 + 0x24E4)));
        target_02008fac(target_021a0b48, 0,
                        (void *)((M2C_FIELD(arg0, s32 *, 0x15094) * 0x14) +
                                 (s32)(arg0 + 0x24E4)));
      } else {
        target_02008fac(target_021a0ad0, 0,
                        (void *)((temp_r1_2 * 0x14) + (s32)(arg0 + 0x24E4)));
        target_02008fac(target_021a0b20, 0,
                        (void *)((M2C_FIELD(arg0, s32 *, 0x15094) * 0x14) +
                                 (s32)(arg0 + 0x24E4)));
      }
      M2C_FIELD(arg0, s32 *, 0x150A0) =
          (s32)(M2C_FIELD(arg0, s32 *, 0x150A0) + 1);
    }
    M2C_FIELD(target_020c94f4, s32 *, 0x10) = 0x15;
    M2C_FIELD(target_020c94f4, s32 *, 0x138) = 0x1F;
    temp_r3_3 = M2C_FIELD(arg0, s32 *, 0x15098) + 1;
    M2C_FIELD(arg0, s32 *, 0x15098) = temp_r3_3;
    temp_r3_4 = (temp_r3_3 / 4);
    if (M2C_FIELD(arg0, s32 *, 0x15088) == 0) {
      var_r1 = 1;
      M2C_FIELD(target_020c94f4, s32 *, 0x11C) = 1;
      var_r0_2 = 4;
    } else {
      var_r1 = 4;
      M2C_FIELD(target_020c94f4, s32 *, 0x11C) = 4;
      var_r0_2 = 1;
    }
    M2C_FIELD(target_020c94f4, s32 *, 0x120) = var_r0_2;
    M2C_FIELD(target_020c94f4, s32 *, 0x244) = var_r1;
    M2C_FIELD(target_020c94f4, s32 *, 0x248) = var_r0_2;
    temp_r2_5 = 0x10 - temp_r3_4;
    M2C_FIELD(target_020c94f4, s32 *, 0x124) = temp_r2_5;
    M2C_FIELD(target_020c94f4, s32 *, 0x128) = temp_r3_4;
    M2C_FIELD(target_020c94f4, s32 *, 0x118) = 1;
    M2C_FIELD(target_020c94f4, s32 *, 0x24C) = temp_r2_5;
    M2C_FIELD(target_020c94f4, s32 *, 0x250) = temp_r3_4;
    M2C_FIELD(target_020c94f4, s32 *, 0x240) = 1;
    if (temp_r3_4 >= 0x10) {
      temp_r1_3 = M2C_FIELD(arg0, s32 *, 0x15094);
      M2C_FIELD(arg0, s32 *, 0x15090) = temp_r1_3;
      var_r2 = temp_r1_3 + 1;
      if (var_r2 >= 3) {
        var_r2 = 0;
      }
      temp_r5_5 = var_r2 * 0x14;
      if (M2C_FIELD(arg0, s32 *, 0x15088) == 0) {
        temp_r4 = arg0 + 0x24E4;
        M2C_FIELD(arg0, s32 *, 0x15088) = 1;
        target_02008fac(target_021a0ad0, 0, temp_r4 + temp_r5_5);
        target_02008fac(target_021a0b20, 0, temp_r4 + temp_r5_5);
        M2C_FIELD(target_020c94f4, s32 *, 0x64) = 3;
        M2C_FIELD(target_020c94f4, s32 *, 0x6C) = 2;
        M2C_FIELD(target_020c94f4, s32 *, 0x18C) = 3;
        M2C_FIELD(target_020c94f4, s32 *, 0x194) = 2;
        M2C_FIELD(target_020c94f4, s32 *, 0x10) = 0x14;
        M2C_FIELD(target_020c94f4, s32 *, 0x138) = 0x1E;
        return;
      }
      temp_r4_2 = arg0 + 0x24E4;
      M2C_FIELD(arg0, s32 *, 0x15088) = 0;
      target_02008fac(target_021a0af8, 0, temp_r4_2 + temp_r5_5);
      target_02008fac(target_021a0b48, 0, temp_r4_2 + temp_r5_5);
      M2C_FIELD(target_020c94f4, s32 *, 0x64) = 2;
      M2C_FIELD(target_020c94f4, s32 *, 0x6C) = 3;
      M2C_FIELD(target_020c94f4, s32 *, 0x18C) = 2;
      M2C_FIELD(target_020c94f4, s32 *, 0x194) = 3;
      M2C_FIELD(target_020c94f4, s32 *, 0x10) = 0x11;
      M2C_FIELD(target_020c94f4, s32 *, 0x138) = 0x1B;
    }
  } else {
    temp_r2_6 = M2C_FIELD(arg0, u32 *, 0x1494C);
    temp_r0_2 = (s32)M2C_FIELD(arg0, s32 *, 0x14958) >> 0xC;
    switch (temp_r2_6) {
    default:
      return;
    case 0:
      if (M2C_FIELD(arg0, s32 *, 0x15088) != 0) {
        M2C_FIELD(target_020c94f4, s32 *, 0x11C) = 2;
        M2C_FIELD(target_020c94f4, s32 *, 0x120) = 0x14;
        var_r2_2 = 0x16;
      } else {
        M2C_FIELD(target_020c94f4, s32 *, 0x11C) = 2;
        M2C_FIELD(target_020c94f4, s32 *, 0x120) = 0x11;
        var_r2_2 = 0x13;
      }
      M2C_FIELD(target_020c94f4, s32 *, 0x10) = var_r2_2;
      if (temp_r0_2 < 0x3C) {
        var_r2_3 = 0;
      } else if (temp_r0_2 < 0x7C) {
        temp_r1_4 = temp_r0_2 - 0x3C;
        var_r2_3 = (temp_r1_4 / 4);
      } else if (temp_r0_2 >= 0x1A0) {
        temp_r1_5 = 0x1E0 - temp_r0_2;
        var_r2_3 = (temp_r1_5 / 4);
      } else {
        var_r2_3 = 0x10;
      }
      if (var_r2_3 > 0x10) {
        var_r2_3 = 0x10;
      }
      if (var_r2_3 < 0) {
        var_r2_3 = 0;
      }
      M2C_FIELD(target_020c94f4, s32 *, 0x124) = var_r2_3;
      M2C_FIELD(target_020c94f4, s32 *, 0x128) = (s32)(0x10 - var_r2_3);
      M2C_FIELD(target_020c94f4, s32 *, 0x118) = 1;
      return;
    case 5:
      if (M2C_FIELD(arg0, s32 *, 0x15088) != 0) {
        M2C_FIELD(target_020c94f4, s32 *, 0x11C) = 2;
        M2C_FIELD(target_020c94f4, s32 *, 0x120) = 0x14;
        var_r2_4 = 0x16;
      } else {
        M2C_FIELD(target_020c94f4, s32 *, 0x11C) = 2;
        M2C_FIELD(target_020c94f4, s32 *, 0x120) = 0x11;
        var_r2_4 = 0x13;
      }
      M2C_FIELD(target_020c94f4, s32 *, 0x10) = var_r2_4;
      var_r2_5 = (temp_r0_2 / 4);
      if (var_r2_5 > 0x10) {
        var_r2_5 = 0x10;
      }
      M2C_FIELD(target_020c94f4, s32 *, 0x124) = var_r2_5;
      M2C_FIELD(target_020c94f4, s32 *, 0x128) = (s32)(0x10 - var_r2_5);
      M2C_FIELD(target_020c94f4, s32 *, 0x118) = 1;
      return;
    case 6:
      if (temp_r0_2 >= 0xB0) {
        temp_r1_6 = 0xF0 - temp_r0_2;
        var_r2_6 = (temp_r1_6 / 4);
      } else {
        var_r2_6 = 0x10;
      }
      if (var_r2_6 > 0x10) {
        var_r2_6 = 0x10;
      }
      if (var_r2_6 < 0) {
        var_r2_6 = 0;
      }
      M2C_FIELD(target_020c94f4, s32 *, 0x124) = var_r2_6;
      M2C_FIELD(target_020c94f4, s32 *, 0x128) = (s32)(0x10 - var_r2_6);
      M2C_FIELD(target_020c94f4, s32 *, 0x118) = 1;
      return;
    case 7:
      var_r2_7 = (temp_r0_2 / 4);
      if (var_r2_7 > 0x10) {
        var_r2_7 = 0x10;
      }
      M2C_FIELD(target_020c94f4, s32 *, 0x124) = var_r2_7;
      M2C_FIELD(target_020c94f4, s32 *, 0x128) = (s32)(0x10 - var_r2_7);
      M2C_FIELD(target_020c94f4, s32 *, 0x118) = 1;

      return;
    }
  }
}