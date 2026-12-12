/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateEndingCharacterSequence ov023_021ebbac_usa_AnimateEndingCharacterSequence
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define gScreens target_020c94f4
#define SetAnimationIfChanged target_0200aa6c
#define gPalettes target_021a0a6c
#define LoadPaletteFromBuffer target_02007b0c
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
#define GetSpriteShapeSizeIndex target_02007eb0
#define gPlayMaxLives target_021a2c44
#define PlaySoundIfEnabled target_02005b84
#define LoadSceneResourceMemory target_0200b1c0
#define ApplySceneLayerStep_021ed7c4 target_021ed7c4
#define ApplySceneLayerStep_021ed69c target_021ed69c
#define LinearInterpolate target_0200c4b8
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
#define gTouchInput target_020c97d8
#define PlaySoundEffect target_02005ba4
#define SetSpritePosition_021e920c target_021e920c
#define GetInputStateByte810 target_020059d8
/* NAMES END */
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned u32;
extern "C" {
extern u8 target_021ee4c8[];
extern u8 target_022426a4[];
extern u8 target_0223e3d0[];
extern u8 target_0223e594[];
extern u8 gMainBg1[];
extern u8 target_021a0af8[];
extern u8 gSubBg1[];
extern u8 target_02215d3c[];
extern u8 target_021a0b70[];
extern u8 target_021ee708[];
struct DisplayState {
  u8 pad0[0x10]; s32 main_ctrl; u8 pad14[0x104];
  s32 main_blend; s32 main_targets; u8 pad120[0xc]; s32 main_brightness; u8 pad130[8];
  s32 sub_ctrl; u8 pad13c[0x104];
  s32 sub_blend; s32 sub_targets; u8 pad248[0xc]; s32 sub_brightness;
};
extern DisplayState gScreens;
extern u8 target_02241b28[];
struct TablePos { short x, y; };
extern TablePos target_021ee104[];
extern TablePos target_021ee148[];
extern u8 target_02243f7c[];
extern u8 target_0223e4d4[];
extern u8 gTouchInput[];
extern u8 target_021f0d50[];
extern u8 target_02245a28[];
extern u8 target_021a0b48[];
extern u8 gPalettes[];
extern int gPlayMaxLives;
void PlaySoundIfEnabled(u8 *, int), PlaySoundEffect(u8 *, int),
    SetAnimationIfChanged(u8 *, int), SetSpriteAnimationIndex(u8 *, int),
    SetControlVisibility(u8 *, int), LoadPaletteFromBuffer(u8 *, u8 *, int),
    LoadSceneResourceMemory(u8 *, int, u8 *, int, int),
    ApplySceneLayerStep_021ed7c4(u8 *, int, u8 *, int),
    ApplySceneLayerStep_021ed69c(u8 *, int, u8 *, int), LoadSceneBackgroundCharData(int, u8 *, int, int),
    LoadTileResourceAt(u8 *, int, u8 *), SetSpritePosition_021e920c(u8 *, short, short);
int GetInputStateByte810(u8 *), GetSpriteShapeSizeIndex(int),
    LinearInterpolate(int, int, int, int, int);
}

extern "C" void AnimateEndingCharacterSequence(u8 *s,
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
    ApplySceneLayerStep_021ed7c4(s, frame, target_021ee4c8, 0xC);
    ApplySceneLayerStep_021ed69c(s, frame, target_021ee708, 0xD);
    if (frame >= 0x18) {
      SetAnimationIfChanged(s + 0x45858, 0x1A);
      SetControlVisibility(s + 0x45790, 1);
    }
    if (frame >= 0x6C) {
      SetAnimationIfChanged(s + 0x45858, 0x1B);
      brightness = LinearInterpolate(frame, 0x6C, 0x77, 0, -0x10);
    }
    break;
  case 1:
    temp_r5 = frame - 0x76;
    temp_r0 = *(s32 *)(s + 0x45788) - 1;
    *(s32 *)(s + 0x45788) = temp_r0;
    if (temp_r0 <= 0) {
      *(s32 *)(s + 0x45788) = 0;
      SetControlVisibility(s + 0x45D50, 0);
      SetControlVisibility(s + 0x45A70, 0);
    } else if (temp_r0 <= 7) {
      temp_r2 = *(s32 *)(s + 0x4578C);
      if (temp_r2 >= *(s32 *)(s + 0x46030)) {
        temp_r0_2 = *(s32 *)(s + 0x4605C);
        switch (temp_r0_2) {
        case 0:
          SetControlVisibility(s + 0x45BE0, 0);
          break;
        case 1:
          SetAnimationIfChanged(s + 0x45CA8, 8);
          *(s16 *)(s + 0x45BF4) = 0x87;
          *(s16 *)(s + 0x45BF6) = 0x67;
          break;
        default:
          SetAnimationIfChanged(s + 0x45CA8, 9);
          *(s16 *)(s + 0x45BF4) = 0x86;
          *(s16 *)(s + 0x45BF6) = 0x74;
          break;
        }
        temp_r0_3 = *(int *)(s + 0x46034 + ((*(s32 *)(s + 0x46030) - 1) * 4));
        if (temp_r0_3 == 1 || temp_r0_3 == 4 || temp_r0_3 == 6 || temp_r0_3 == 9 || temp_r0_3 == 0xE) {
          SetAnimationIfChanged(s + 0x45F88, 4);
        } else {
          SetAnimationIfChanged(s + 0x45F88, 3);
        }
      } else {
        SetSpriteAnimationIndex(s + 0x45CA8,
                        (s16)(*(int *)(s + 0x46034 + (temp_r2 * 4)) + 0xA));
        temp_r8 = *(int *)(s + 0x46034 + (*(s32 *)(s + 0x4578C) * 4));
        *(s16 *)(s + 0x45BF4) = target_021ee104[temp_r8].x;
        *(s16 *)(s + 0x45BF6) = target_021ee104[temp_r8].y;
        temp_r0_4 = *(int *)(s + 0x46034 + (*(s32 *)(s + 0x4578C) * 4));
        if ((temp_r0_4 != 1) && (temp_r0_4 != 4) && (temp_r0_4 != 6) &&
            (temp_r0_4 != 9) && (temp_r0_4 != 0xE)) {

        } else {
          SetAnimationIfChanged(s + 0x45F88, 2);
        }
      }
      SetSpriteAnimationIndex(
          s + 0x45E18,
          (s16)(*(int *)(s + 0x46034 + ((*(s32 *)(s + 0x4578C) - 1) * 4)) +
                0xA));
      temp_r3_2 = *(int *)(s + 0x46034 + ((*(s32 *)(s + 0x4578C) - 1) * 4));
      *(s16 *)(s + 0x45D64) = target_021ee148[temp_r3_2].x;
      *(s16 *)(s + 0x45D66) = target_021ee148[temp_r3_2].y;
      SetControlVisibility(s + 0x45D50, 1);
    } else {
      SetControlVisibility(s + 0x45D50, 0);
    }
    if ((GetInputStateByte810(gTouchInput) != 0) &&
        (*(s32 *)(s + 0x45788) == 0) &&
        (*(s32 *)(s + 0x4578C) < *(s32 *)(s + 0x46030))) {
      SetSpriteAnimationIndex(s + 0x459C8, 6);
      SetSpriteAnimationIndex(s + 0x45B38, 0x1B);
      SetControlVisibility(s + 0x45A70, 1);
      *(s32 *)(s + 0x45788) = 0xE;
      *(s32 *)(s + 0x4578C) = (*(s32 *)(s + 0x4578C) + 1);
      PlaySoundEffect(s + 0x46060, 0x125);
    }
    if (temp_r5 >= 0xE6) {
      brightness = 0 - ((temp_r5 - 0xE6) * 8);
    }
    break;
  case 2:
    temp_r5_2 = frame + 0xFFFFFE9A;
    ApplySceneLayerStep_021ed7c4(s, temp_r5_2, target_021ee4c8, 0xC);
    ApplySceneLayerStep_021ed69c(s, temp_r5_2, target_021ee708, 0xD);
    if (frame >= 0x169) {
      SetAnimationIfChanged(s + 0x45858, 0x1B);
      SetControlVisibility(s + 0x45790, 1);
    }
    if (temp_r5_2 <= 0xB) {
      brightness = LinearInterpolate(temp_r5_2, 0, 0xB, -0x10, 0);
    }
    break;
  }
  temp_r0_5 = *(s32 *)(s + 0x45784);
  switch (temp_r0_5) {
  case 0:
    if (frame >= 0x76) {
      var_r8 = 0;
      do {
        SetControlVisibility(((var_r8 * 0x170) + (s + 0x43344)), 0);
        var_r8 += 1;
      } while (var_r8 < 3);
      var_r8_2 = 0;
      do {
        SetControlVisibility(((var_r8_2 * 0x170) + (s + 0x43794)), 0);
        var_r8_2 += 1;
      } while (var_r8_2 < 4);
      SetControlVisibility(s + 0x44E94, 0);
      SetSpriteAnimationIndex(s + 0x45858, 0);
      SetControlVisibility(s + 0x45790, 0);
      {
        gScreens.main_ctrl |= 6;
        gScreens.sub_ctrl |= 6;
      }
      LoadPaletteFromBuffer(((0xC * GetSpriteShapeSizeIndex(0x14)) + gPalettes),
                      target_0223e3d0, 0);
      LoadPaletteFromBuffer(((0xC * GetSpriteShapeSizeIndex(0x24)) + gPalettes),
                      target_0223e4d4, 0);
      LoadSceneBackgroundCharData(0x15, target_02241b28, 0, 1);
      LoadSceneBackgroundCharData(0x16, target_022426a4, 0, 1);
      LoadSceneBackgroundCharData(0x25, target_02245a28, 0, 1);
      LoadSceneBackgroundCharData(0x26, target_02243f7c, 0, 1);
      LoadTileResourceAt(gMainBg1, 0, s + 0x432F4);
      LoadTileResourceAt(target_021a0af8, 0, s + 0x43308);
      LoadTileResourceAt(gSubBg1, 0, s + 0x4331C);
      LoadTileResourceAt(target_021a0b48, 0, s + 0x43330);
      *(s32 *)(s + 0x45004) = -1;
      *(s32 *)(s + 0x45008) = -1;
      *(s32 *)(s + 0x4500C) = -1;
      *(s32 *)(s + 0x45010) = -1;
      LoadPaletteFromBuffer(((0xC * GetSpriteShapeSizeIndex(0x18)) + gPalettes),
                      target_0223e3d0, 0);
      LoadSceneResourceMemory(target_021a0b70, 0x10, target_0223e594, 0, 1U);
      SetSpriteAnimationIndex(s + 0x459C8, 5);
      *(s16 *)(s + 0x45914) = 0x86;
      *(s16 *)(s + 0x45916) = 0x8D;
      SetControlVisibility(s + 0x45900, 1);
      *(s16 *)(s + 0x45A84) = 0x86;
      *(s16 *)(s + 0x45A86) = 0x8D;
      SetControlVisibility(s + 0x45A70, 0);
      SetSpriteAnimationIndex(s + 0x45CA8, (s16)(*(s32 *)(s + 0x46034) + 0xA));
      temp_r3_3 = *(s32 *)(s + 0x46034);
      *(s16 *)(s + 0x45BF4) = target_021ee104[temp_r3_3].x;
      *(s16 *)(s + 0x45BF6) = target_021ee104[temp_r3_3].y;
      *(s16 *)(s + 0x45BF4) = 0x87;
      *(s16 *)(s + 0x45BF6) = 0x60;
      SetControlVisibility(s + 0x45BE0, 1);
      SetSpriteAnimationIndex(s + 0x45F88, 1);
      *(s16 *)(s + 0x45ED4) = 0x57;
      *(s16 *)(s + 0x45ED6) = 0x95;
      SetControlVisibility(s + 0x45EC0, 1);
      PlaySoundIfEnabled((s + 0x411C8), 0x1EB);
      *(s32 *)(s + 0x45784) = 1;
    }
    break;
  case 1:
    if (frame >= 0x166) {
      SetControlVisibility(s + 0x45900, 0);
      SetControlVisibility(s + 0x45A70, 0);
      SetControlVisibility(s + 0x45BE0, 0);
      SetControlVisibility(s + 0x45D50, 0);
      SetControlVisibility(s + 0x45EC0, 0);
      var_r8_3 = 0;
      do {
        SetControlVisibility(((var_r8_3 * 0x170) + (s + 0x43344)), 1);
        var_r8_3 += 1;
      } while (var_r8_3 < 3);
      for (var_r8_4 = 0; var_r8_4 < gPlayMaxLives; var_r8_4++) {
        temp_r9 = (var_r8_4 * 0x170) + (s + 0x43794);
        SetControlVisibility(temp_r9, 1);
        if (var_r8_4 < *(s32 *)(s + 0x411F4)) {
          SetSpriteAnimationIndex(temp_r9 + 0xC8, 0xB);
        }
        SetSpritePosition_021e920c(temp_r9,
                        (s16)(var_r8_4 * 0x30 + (0x80 - (gPlayMaxLives - 1) * 0x30 / 2)),
                        0x5E);
      }
      SetControlVisibility(s + 0x44E94, 1);
      LoadPaletteFromBuffer(((0xC * GetSpriteShapeSizeIndex(0x18)) + gPalettes),
                      target_021f0d50, 0);
      LoadSceneResourceMemory(target_021a0b70, 0x10, target_02215d3c, 0, 1U);
      PlaySoundIfEnabled((s + 0x411C8), 0x1EC);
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
  gScreens.main_blend = 2;
  gScreens.main_targets = 0x16;
  gScreens.main_brightness = brightness;
  gScreens.sub_blend = 2;
  gScreens.sub_targets = 0x16;
  gScreens.sub_brightness = brightness;
}