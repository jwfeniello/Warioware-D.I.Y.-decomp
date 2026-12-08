typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef unsigned u32;
struct Widget {
  u8 data[368];
};
extern "C" {
extern u8 target_021ee4c8[];
extern u8 target_022426a4[];
extern u8 target_0223e3d0[];
extern u8 target_0223e594[];
extern u8 target_021a0ae4[];
extern u8 target_021a0af8[];
extern u8 target_021a0b34[];
extern u8 target_02215d3c[];
extern u8 target_021a0b70[];
extern u8 target_021ee708[];
struct DisplayState {
  u8 pad0[0x10]; s32 main_ctrl; u8 pad14[0x104];
  s32 main_blend; s32 main_targets; u8 pad120[0xc]; s32 main_brightness; u8 pad130[8];
  s32 sub_ctrl; u8 pad13c[0x104];
  s32 sub_blend; s32 sub_targets; u8 pad248[0xc]; s32 sub_brightness;
};
extern DisplayState target_020c94f4;
extern u8 target_02241b28[];
struct TablePos { short x, y; };
extern TablePos target_021ee104[];
extern TablePos target_021ee148[];
extern u8 target_02243f7c[];
extern u8 target_0223e4d4[];
extern u8 target_020c97d8[];
extern u8 target_021f0d50[];
extern u8 target_02245a28[];
extern u8 target_021a0b48[];
extern u8 target_021a0a6c[];
extern int target_021a2c44;
void target_02005b84(u8 *, int), target_02005ba4(u8 *, int),
    target_0200aa6c(u8 *, int), target_0200aa2c(u8 *, int),
    target_0200ea20(u8 *, int), target_02007b0c(u8 *, u8 *, int),
    target_0200b1c0(u8 *, int, u8 *, int, int),
    target_021ed7c4(u8 *, int, u8 *, int),
    target_021ed69c(u8 *, int, u8 *, int), target_02008a28(int, u8 *, int, int),
    target_02008fac(u8 *, int, u8 *), target_021e920c(u8 *, short, short);
int target_020059d8(u8 *), target_02007eb0(int),
    target_0200c4b8(int, int, int, int, int);
}

extern "C" void ov023_021ebbac_usa_AnimateEndingCharacterSequence(u8 *s,
                                                                  int time) {
  s32 brightness;
  s32 temp_r0;
  s32 temp_r0_2;
  s32 temp_r0_3;
  s32 temp_r0_4;
  s32 temp_r0_5;
  s32 temp_r2;
  s32 temp_r3;
  s32 temp_r3_2;
  s32 temp_r3_3;
  s32 frame;
  s32 temp_r5;
  s32 temp_r5_2;
  s32 temp_r8;
  s32 var_r8;
  s32 var_r8_2;
  s32 var_r8_3;
  s32 var_r8_4;
  s32 special;
  u32 temp_r1;
  u8 *temp_r9;

  temp_r3 = *(s32 *)(s + 0x45784);
  frame = time >> 0xC;
  brightness = 0;
  switch (temp_r3) {
  case 0:
    target_021ed7c4(s, frame, target_021ee4c8, 0xC);
    target_021ed69c(s, frame, target_021ee708, 0xD);
    if (frame >= 0x18) {
      target_0200aa6c(s + 0x45858, 0x1A);
      target_0200ea20(s + 0x45790, 1);
    }
    if (frame >= 0x6C) {
      target_0200aa6c(s + 0x45858, 0x1B);
      brightness = target_0200c4b8(frame, 0x6C, 0x77, 0, -0x10);
    }
    break;
  case 1:
    temp_r5 = frame - 0x76;
    temp_r0 = *(s32 *)(s + 0x45788) - 1;
    *(s32 *)(s + 0x45788) = temp_r0;
    if (temp_r0 <= 0) {
      *(s32 *)(s + 0x45788) = 0;
      target_0200ea20(s + 0x45D50, 0);
      target_0200ea20(s + 0x45A70, 0);
    } else if (temp_r0 <= 7) {
      temp_r2 = *(s32 *)(s + 0x4578C);
      if (temp_r2 >= *(s32 *)(s + 0x46030)) {
        temp_r0_2 = *(s32 *)(s + 0x4605C);
        switch (temp_r0_2) {
        case 0:
          target_0200ea20(s + 0x45BE0, 0);
          break;
        case 1:
          target_0200aa6c(s + 0x45CA8, 8);
          *(s16 *)(s + 0x45BF4) = 0x87;
          *(s16 *)(s + 0x45BF6) = 0x67;
          break;
        default:
          target_0200aa6c(s + 0x45CA8, 9);
          *(s16 *)(s + 0x45BF4) = 0x86;
          *(s16 *)(s + 0x45BF6) = 0x74;
          break;
        }
        temp_r0_3 = *(int *)(s + 0x46034 + ((*(s32 *)(s + 0x46030) - 1) * 4));
        if (temp_r0_3 == 1 || temp_r0_3 == 4 || temp_r0_3 == 6 || temp_r0_3 == 9 || temp_r0_3 == 0xE) {
          target_0200aa6c(s + 0x45F88, 4);
        } else {
          target_0200aa6c(s + 0x45F88, 3);
        }
      } else {
        target_0200aa2c(s + 0x45CA8,
                        (s16)(*(int *)(s + 0x46034 + (temp_r2 * 4)) + 0xA));
        temp_r8 = *(int *)(s + 0x46034 + (*(s32 *)(s + 0x4578C) * 4));
        *(s16 *)(s + 0x45BF4) = target_021ee104[temp_r8].x;
        *(s16 *)(s + 0x45BF6) = target_021ee104[temp_r8].y;
        temp_r0_4 = *(int *)(s + 0x46034 + (*(s32 *)(s + 0x4578C) * 4));
        if ((temp_r0_4 != 1) && (temp_r0_4 != 4) && (temp_r0_4 != 6) &&
            (temp_r0_4 != 9) && (temp_r0_4 != 0xE)) {

        } else {
          target_0200aa6c(s + 0x45F88, 2);
        }
      }
      target_0200aa2c(
          s + 0x45E18,
          (s16)(*(int *)(s + 0x46034 + ((*(s32 *)(s + 0x4578C) - 1) * 4)) +
                0xA));
      temp_r3_2 = *(int *)(s + 0x46034 + ((*(s32 *)(s + 0x4578C) - 1) * 4));
      *(s16 *)(s + 0x45D64) = target_021ee148[temp_r3_2].x;
      *(s16 *)(s + 0x45D66) = target_021ee148[temp_r3_2].y;
      target_0200ea20(s + 0x45D50, 1);
    } else {
      target_0200ea20(s + 0x45D50, 0);
    }
    if ((target_020059d8(target_020c97d8) != 0) &&
        (*(s32 *)(s + 0x45788) == 0) &&
        (*(s32 *)(s + 0x4578C) < *(s32 *)(s + 0x46030))) {
      target_0200aa2c(s + 0x459C8, 6);
      target_0200aa2c(s + 0x45B38, 0x1B);
      target_0200ea20(s + 0x45A70, 1);
      *(s32 *)(s + 0x45788) = 0xE;
      *(s32 *)(s + 0x4578C) = (*(s32 *)(s + 0x4578C) + 1);
      target_02005ba4(s + 0x46060, 0x125);
    }
    if (temp_r5 >= 0xE6) {
      brightness = 0 - ((temp_r5 - 0xE6) * 8);
    }
    break;
  case 2:
    temp_r5_2 = frame + 0xFFFFFE9A;
    target_021ed7c4(s, temp_r5_2, target_021ee4c8, 0xC);
    target_021ed69c(s, temp_r5_2, target_021ee708, 0xD);
    if (frame >= 0x169) {
      target_0200aa6c(s + 0x45858, 0x1B);
      target_0200ea20(s + 0x45790, 1);
    }
    if (temp_r5_2 <= 0xB) {
      brightness = target_0200c4b8(temp_r5_2, 0, 0xB, -0x10, 0);
    }
    break;
  }
  temp_r0_5 = *(s32 *)(s + 0x45784);
  switch (temp_r0_5) {
  case 0:
    if (frame >= 0x76) {
      var_r8 = 0;
      do {
        target_0200ea20(((var_r8 * 0x170) + (s + 0x43344)), 0);
        var_r8 += 1;
      } while (var_r8 < 3);
      var_r8_2 = 0;
      do {
        target_0200ea20(((var_r8_2 * 0x170) + (s + 0x43794)), 0);
        var_r8_2 += 1;
      } while (var_r8_2 < 4);
      target_0200ea20(s + 0x44E94, 0);
      target_0200aa2c(s + 0x45858, 0);
      target_0200ea20(s + 0x45790, 0);
      {
        target_020c94f4.main_ctrl |= 6;
        target_020c94f4.sub_ctrl |= 6;
      }
      target_02007b0c(((0xC * target_02007eb0(0x14)) + target_021a0a6c),
                      target_0223e3d0, 0);
      target_02007b0c(((0xC * target_02007eb0(0x24)) + target_021a0a6c),
                      target_0223e4d4, 0);
      target_02008a28(0x15, target_02241b28, 0, 1);
      target_02008a28(0x16, target_022426a4, 0, 1);
      target_02008a28(0x25, target_02245a28, 0, 1);
      target_02008a28(0x26, target_02243f7c, 0, 1);
      target_02008fac(target_021a0ae4, 0, s + 0x432F4);
      target_02008fac(target_021a0af8, 0, s + 0x43308);
      target_02008fac(target_021a0b34, 0, s + 0x4331C);
      target_02008fac(target_021a0b48, 0, s + 0x43330);
      *(s32 *)(s + 0x45004) = -1;
      *(s32 *)(s + 0x45008) = -1;
      *(s32 *)(s + 0x4500C) = -1;
      *(s32 *)(s + 0x45010) = -1;
      target_02007b0c(((0xC * target_02007eb0(0x18)) + target_021a0a6c),
                      target_0223e3d0, 0);
      target_0200b1c0(target_021a0b70, 0x10, target_0223e594, 0, 1U);
      target_0200aa2c(s + 0x459C8, 5);
      *(s16 *)(s + 0x45914) = 0x86;
      *(s16 *)(s + 0x45916) = 0x8D;
      target_0200ea20(s + 0x45900, 1);
      *(s16 *)(s + 0x45A84) = 0x86;
      *(s16 *)(s + 0x45A86) = 0x8D;
      target_0200ea20(s + 0x45A70, 0);
      target_0200aa2c(s + 0x45CA8, (s16)(*(s32 *)(s + 0x46034) + 0xA));
      temp_r3_3 = *(s32 *)(s + 0x46034);
      *(s16 *)(s + 0x45BF4) = target_021ee104[temp_r3_3].x;
      *(s16 *)(s + 0x45BF6) = target_021ee104[temp_r3_3].y;
      *(s16 *)(s + 0x45BF4) = 0x87;
      *(s16 *)(s + 0x45BF6) = 0x60;
      target_0200ea20(s + 0x45BE0, 1);
      target_0200aa2c(s + 0x45F88, 1);
      *(s16 *)(s + 0x45ED4) = 0x57;
      *(s16 *)(s + 0x45ED6) = 0x95;
      target_0200ea20(s + 0x45EC0, 1);
      target_02005b84((s + 0x411C8), 0x1EB);
      *(s32 *)(s + 0x45784) = 1;
    }
    break;
  case 1:
    if (frame >= 0x166) {
      target_0200ea20(s + 0x45900, 0);
      target_0200ea20(s + 0x45A70, 0);
      target_0200ea20(s + 0x45BE0, 0);
      target_0200ea20(s + 0x45D50, 0);
      target_0200ea20(s + 0x45EC0, 0);
      var_r8_3 = 0;
      do {
        target_0200ea20(((var_r8_3 * 0x170) + (s + 0x43344)), 1);
        var_r8_3 += 1;
      } while (var_r8_3 < 3);
      for (var_r8_4 = 0; var_r8_4 < target_021a2c44; var_r8_4++) {
        temp_r9 = (var_r8_4 * 0x170) + (s + 0x43794);
        target_0200ea20(temp_r9, 1);
        if (var_r8_4 < *(s32 *)(s + 0x411F4)) {
          target_0200aa2c(temp_r9 + 0xC8, 0xB);
        }
        target_021e920c(temp_r9,
                        (s16)(var_r8_4 * 0x30 + (0x80 - (target_021a2c44 - 1) * 0x30 / 2)),
                        0x5E);
      }
      target_0200ea20(s + 0x44E94, 1);
      target_02007b0c(((0xC * target_02007eb0(0x18)) + target_021a0a6c),
                      target_021f0d50, 0);
      target_0200b1c0(target_021a0b70, 0x10, target_02215d3c, 0, 1U);
      target_02005b84((s + 0x411C8), 0x1EC);
      *(s32 *)(s + 0x45784) = 2;
    }
    break;
  case 2:
    break;
  }
  if (brightness > 0) {
    brightness = 0;
  }
  if (brightness < -0x10) {
    brightness = -0x10;
  }
  target_020c94f4.main_blend = 2;
  target_020c94f4.main_targets = 0x16;
  target_020c94f4.main_brightness = brightness;
  target_020c94f4.sub_blend = 2;
  target_020c94f4.sub_targets = 0x16;
  target_020c94f4.sub_brightness = brightness;
}