/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateStageEndingSprites ov023_021e9218_usa_AnimateStageEndingSprites
#define SetControlVisibility target_0200ea20
#define SetAnimationIfChanged target_0200aa6c
#define SetSpriteAnimationIndex target_0200aa2c
#define LinearInterpolate target_0200c4b8
#define BeginTransferPromptTransition target_021ee264
#define ApplySpriteIfEnabled target_02005b84
#define LoadPaletteFromBuffer target_02007b0c
#define LoadSceneResourceMemory target_0200b1c0
#define ApplyStageBackgroundCue target_021edba4
#define ApplySceneTileLayerStep target_021ed9a8
#define ApplySceneLayerStep_021ed7c4 target_021ed7c4
#define ApplySceneLayerStep_021ed69c target_021ed69c
#define GetSpriteShapeSizeIndex target_02007eb0
#define InterpolateQuadratic target_0200c4e8
#define StartInterpolationReversed target_0200c558
/* NAMES END */
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned u32;
struct Widget {
  u8 data[368];
};
extern "C" {
extern u8 target_021a0a6c[];
extern u8 target_021ee708[];
extern u8 target_020c94f4[];
extern u8 target_021a0b70[];
extern u8 target_02215d3c[];
extern u8 target_021ee4c8[];
extern u8 target_021eeb1c[];
extern u8 BeginTransferPromptTransition[];
extern u8 target_021f0d50[];
void ApplySpriteIfEnabled(u8 *, int), SetAnimationIfChanged(u8 *, int),
    SetSpriteAnimationIndex(u8 *, int), SetControlVisibility(u8 *, int),
    LoadPaletteFromBuffer(u8 *, u8 *, int),
    LoadSceneResourceMemory(u8 *, int, u8 *, int, int),
    ApplyStageBackgroundCue(u8 *, int, u8 *, int),
    ApplySceneTileLayerStep(u8 *, int, u8 *, int),
    ApplySceneLayerStep_021ed7c4(u8 *, int, u8 *, int),
    ApplySceneLayerStep_021ed69c(u8 *, int, u8 *, int);
int GetSpriteShapeSizeIndex(int), LinearInterpolate(int, int, int, int, int),
    InterpolateQuadratic(int, int, int, int, int),
    StartInterpolationReversed(int, int, int, int, int);
}
struct Position {
  short x, y;
};

extern "C" int AnimateStageEndingSprites(u8 *s, int time) {
  s32 frame;
  s32 brightness;
  u32 phase;
  u32 nextPhase;

  frame = time >> 0xC;
  brightness = 0;
  if ((*(u8 *)(s + 0x4501C) == 0) && (frame >= 0x349)) {
    ApplySpriteIfEnabled((s + 0x411C8), 0x1E1);
    *(u8 *)(s + 0x4501C) = 1U;
  }
  phase = *(u32 *)(s + 0x45780);
  switch (phase) {
  default:
    break;
  case 0:
    if (frame > 0x50) {
      SetAnimationIfChanged(s + 0x45118, 3);
    } else if (frame > 0x28) {
      SetAnimationIfChanged(s + 0x45118, 2);
    }
    break;
  case 1:
    if (frame >= 0x231) {
      brightness = LinearInterpolate(frame, 0x231, 0x23A, 0, -0x10);
    } else {
      brightness = 0;
      if (frame <= 0x8E) {
        brightness = LinearInterpolate(frame, 0x7A, 0x8E, -0x10, 0);
      }
    }
    if ((frame >= 0xFA) && (frame <= 0x14E)) {
      *(s32 *)(target_020c94f4 + 0xC4) =
          InterpolateQuadratic(frame, 0xFA, 0x14E, 0, 0x80);
    }
    if ((frame >= 0x14F) && (frame <= 0x1A1)) {
      *(s32 *)(target_020c94f4 + 0xC4) =
          StartInterpolationReversed(frame, 0x14f, 0x1a1, 128, 256);
    }
    *(s16 *)(s + 0x451D4) = (s16)(0x1AB - *(s32 *)(target_020c94f4 + 0xC4));
    *(s16 *)(s + 0x454B4) = (s16)(0x1A8 - *(s32 *)(target_020c94f4 + 0xC4));
    if (frame >= 0x1D6) {
      SetAnimationIfChanged(s + 0x45568, 5);
      SetControlVisibility(s + 0x454A0, 1);
    }
    break;
  case 2:
    brightness = 0;
    if (frame <= 0x244) {
      brightness = LinearInterpolate(frame, 0x23A, 0x244, -0x10, 0);
    }
    break;
  case 3:
    if (frame >= 0x392) {
      SetAnimationIfChanged(s + 0x45288, 0xA);
      SetAnimationIfChanged(s + 0x453F8, 8);
    }
    if (frame >= 0x3D3) {
      SetAnimationIfChanged(s + 0x456D8, 0xC);
    }
    if (frame >= 0x416) {
      brightness = LinearInterpolate(frame, 0x416, 0x422, 0, -0x10);
    }
    break;
  case 4:
    if (frame <= 0x430) {
      brightness = LinearInterpolate(frame, 0x426, 0x430, -0x10, 0);
    }
    break;
  }
  nextPhase = *(u32 *)(s + 0x45780);
  switch (nextPhase) {
  case 4:
    break;
  case 0:
    if (frame > 0x79) {
      SetControlVisibility(s + 0x45050, 0);
      SetSpriteAnimationIndex(s + 0x45288, 4);
      *(s16 *)(s + 0x451D4) = 0x1AB;
      *(s16 *)(s + 0x451D6) = 0x57;
      SetControlVisibility(s + 0x451C0, 1);
      {
        *(volatile short *)(s + 0x454b4) = 424;
        *(volatile short *)(s + 0x454b6) = 110;
      }
      brightness = -16;
      *(u32 *)(s + 0x45780) = 1U;
    }
    break;
  case 1:
    if (frame > 0x23A) {
      *(s32 *)(target_020c94f4 + 0xC4) = 0;
      SetSpriteAnimationIndex(s + 0x45288, 6);
      *(s16 *)(s + 0x451D4) = 0x4F;
      *(s16 *)(s + 0x451D6) = 0x62;
      SetControlVisibility(s + 0x451C0, 1);
      SetControlVisibility(s + 0x454A0, 0);
      *(u32 *)(s + 0x45780) = 2U;
    }
    break;
  case 2:
    if (frame > 0x2D1) {
      SetSpriteAnimationIndex(s + 0x45288, 9);
      *(s16 *)(s + 0x451D4) = 0x57;
      *(s16 *)(s + 0x451D6) = 0x37;
      SetControlVisibility(s + 0x451C0, 1);
      SetSpriteAnimationIndex(s + 0x456D8, 0xB);
      *(s16 *)(s + 0x45624) = 0xCF;
      *(s16 *)(s + 0x45626) = 0x75;
      SetControlVisibility(s + 0x45610, 1);
      SetSpriteAnimationIndex(s + 0x453F8, 7);
      *(s16 *)(s + 0x45344) = 0x6C;
      *(s16 *)(s + 0x45346) = 0x94;
      SetControlVisibility(s + 0x45330, 1);
      *(u32 *)(s + 0x45780) = 3U;
    }
    break;
  case 3:
    if (frame > 0x426) {
      SetControlVisibility(s + 0x451C0, 0);
      SetControlVisibility(s + 0x45330, 0);
      SetControlVisibility(s + 0x45610, 0);
      LoadPaletteFromBuffer(((0xC * GetSpriteShapeSizeIndex(0x18)) + target_021a0a6c),
                      target_021f0d50, 0);
      LoadSceneResourceMemory(target_021a0b70, 0x10, target_02215d3c, 0, 1U);
      SetControlVisibility(s + 0x44E94, 1);
      *(s32 *)(s + 0x45004) = -1;
      *(s32 *)(s + 0x45008) = -1;
      *(u32 *)(s + 0x45780) = 4U;
    }
    break;
  }
  if (*(u32 *)(s + 0x45780) != 4) {
    ApplyStageBackgroundCue(s, frame, target_021eeb1c, 0x1C);

    ApplySceneTileLayerStep(s, (frame % 64), BeginTransferPromptTransition, 8);
  } else {
    ApplySceneLayerStep_021ed7c4(s, 0, target_021ee4c8, 0xC);
    ApplySceneLayerStep_021ed69c(s, 0, target_021ee708, 0xD);
  }
  if (brightness > 0) {
    brightness = 0;
  }
  if (brightness < -0x10) {
    brightness = -0x10;
  }
  *(s32 *)(target_020c94f4 + 0x118) = 2;
  *(s32 *)(target_020c94f4 + 0x11C) = 0x16;
  *(s32 *)(target_020c94f4 + 0x12C) = brightness;
  *(s32 *)(target_020c94f4 + 0x240) = 2;
  *(s32 *)(target_020c94f4 + 0x244) = 0x16;
  *(s32 *)(target_020c94f4 + 0x254) = brightness;
  if (frame > 0x438) {
    return 1;
  }
  return 0;
}
