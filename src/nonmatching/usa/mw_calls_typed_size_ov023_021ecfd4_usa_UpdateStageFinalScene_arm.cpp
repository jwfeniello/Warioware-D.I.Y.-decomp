/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateStageFinalScene ov023_021ecfd4_usa_UpdateStageFinalScene
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define SetAnimationIfChanged target_0200aa6c
#define GetSpriteShapeSizeIndex target_02007eb0
#define ApplyStageBackgroundCue target_021edba4
#define LoadSceneResourceDefault target_02007a58
#define LoadSceneResourceFile target_0200b0d8
#define ApplySceneLayerStep_021edde4 target_021edde4
#define PlaySoundEffectAlt target_02005bb0
#define ApplySpriteIfEnabled target_02005b84
#define ApplySceneLayerStep_021ed7c4 target_021ed7c4
#define ApplySceneLayerStep_021ed69c target_021ed69c
#define PlaySoundEffect target_02005ba4
#define BeginTransferPromptTransition target_021ee264
#define LoadTwoResources target_0200136c
#define ApplySceneTileLayerStep target_021ed9a8
#define LoadPaletteFromBuffer target_02007b0c
#define LoadSceneResourceMemory target_0200b1c0
#define SetSpritePosition_021e920c target_021e920c
#define SetSceneTrackPitch target_021e41c4
#define SetTrackTempoAndPitch target_021e42ec
#define InitializeSceneSpritePositions target_021ee330
#define UpdateAnimationTimer target_0200d814
#define StartWidgetMotionDefault target_0200d75c
#define _s32_div_f target_020b3f68
#define SetSceneLayerParams target_02008ddc
#define SetSpriteAnimParams target_020118bc
#define AttachChildToVector_02010eb0 target_02010eb0
/* NAMES END */
typedef unsigned char u8;
struct Widget {
  u8 padding[20];
  short x, y;
  u8 middle[176], image[52];
  int speed;
  u8 tail[112];
};
struct Motion {
  int x, y, dx, dy;
};
extern "C" {
extern int target_021a2c44, target_020c0b70;
extern u8 target_020c94f4[], target_021ee920[], target_021ee5e8[];
void SetControlVisibility(void *, int), SetSpriteAnimationIndex(void *, short),
    SetAnimationIfChanged(void *, int), SetSpritePosition_021e920c(Widget *, short, short),
    PlaySoundEffectAlt(u8 *, int), ApplySpriteIfEnabled(u8 *, int),
    SetSceneTrackPitch(u8 *), ApplySceneLayerStep_021ed7c4(u8 *, int, u8 *, int),
    ApplySceneLayerStep_021ed69c(u8 *, int, u8 *, int), PlaySoundEffect(u8 *, int),
    SetTrackTempoAndPitch(u8 *, u8 *);
}
extern "C" {
extern int target_021ee0a4[], target_021ee08c[], target_021ee098[];
}
extern "C" {
extern u8 InitializeSceneSpritePositions[], target_021ee3b4[];
void UpdateAnimationTimer(void *),
    StartWidgetMotionDefault(void *, unsigned short, int, int, int, int);
int _s32_div_f(int, int);
}
extern "C" {
extern u8 target_021f03f4[], target_021a0af8[], target_021eeb1c[],
    BeginTransferPromptTransition[], target_021a0a6c[], target_021f0420[], target_021a0b70[],
    target_021f0430[];
void LoadTwoResources(void *), SetSceneLayerParams(void *, int, int),
    ApplyStageBackgroundCue(void *, int, void *, int),
    ApplySceneTileLayerStep(void *, int, void *, int),
    LoadSceneResourceDefault(void *, void *, int),
    LoadSceneResourceFile(void *, int, void *, int, int),
    SetSpriteAnimParams(void *, int, int, int), AttachChildToVector_02010eb0(void *, void *);
int GetSpriteShapeSizeIndex(int);
}
extern "C" {
extern u8 target_021ee0b0[], target_021ee854[], target_021f0d50[],
    target_02215d3c[], target_021ee4c8[], target_021ee708[];
void ApplySceneLayerStep_021edde4(void *, int, void *, int),
    LoadPaletteFromBuffer(void *, void *, int),
    LoadSceneResourceMemory(void *, int, void *, int, int);
}

struct EndingPosition {
  short x, y;
};
struct EndingWidget {
  u8 data[368];
};

extern "C" int UpdateStageFinalScene(u8 *s, int arg1) {
  int phase;
  int elapsed;
  int frame;
  int brightness;
  int i;

  frame = arg1 >> 0xC;
  brightness = 0;
  if (((*(u8 *)(s + 0x4501C)) == 0) && (frame >= 0x10)) {
    PlaySoundEffectAlt(s + 0x411c8, 16);
    ApplySpriteIfEnabled((s + 0x411C8), 0x1E7);
    (*(u8 *)(s + 0x4501C)) = 1U;
  }
  if (((*(u8 *)(s + 0x46068)) == 0) && (frame >= 0x88)) {
    PlaySoundEffect(s + 0x46060, 294);
    (*(u8 *)(s + 0x46068)) = 1U;
  }
  phase = (*(int *)(s + 0x45018));
  switch (phase) {
  case 0:
    brightness = (0 - frame) * 2;
    if (frame >= 8) {
      (*(int *)(s + 0x45018)) = 1;
      i = 0;
      do {
        SetControlVisibility((void *)((i * 0x170) + (s + 0x44314)), 0);
        i += 1;
      } while (i < 4);
      SetControlVisibility(s + 0x44E94, 0);
      SetControlVisibility(s + 0x44D24, 0);
      LoadTwoResources(target_021f03f4);
      LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x18)) + target_021a0a6c,
                      target_021f0420, 0);
      LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x28)) + target_021a0a6c,
                      target_021f0420, 0);
      LoadSceneResourceFile(target_021a0b70, 0x10, target_021f0430, 0, 1U);
      LoadSceneResourceFile(target_021a0b70, 0x20, target_021f0430, 0, 1U);
      SetSpriteAnimationIndex(s + 0x45288, 0x10);
      (*(short *)(s + 0x451D4)) = 0x57;
      (*(short *)(s + 0x451D6)) = 0x37;
      SetControlVisibility(s + 0x451C0, 1);
      SetSpriteAnimationIndex(s + 0x453F8, 0xF);
      (*(short *)(s + 0x45344)) = 0x6C;
      (*(short *)(s + 0x45346)) = 0x94;
      SetControlVisibility(s + 0x45330, 1);
      SetSpriteAnimationIndex(s + 0x45568, 0xE);
      {
        short *pos = (short *)(s + 283828);
        pos[0] = 64;
        pos[1] = 147;
      }
      SetControlVisibility(s + 0x454A0, 1);
      SetSpriteAnimationIndex(s + 0x456D8, 0xD);
      ((EndingPosition *)(s + 284196))->x = 207;
      ((EndingPosition *)(s + 284196))->y = 117;
      SetControlVisibility(s + 0x45610, 1);
      (*(int *)(target_020c94f4 + 0x68)) = 0;
      (*(int *)(target_020c94f4 + 0x190)) = 0;
      ApplyStageBackgroundCue(s, 0, target_021ee0b0, 2);
      ApplySceneLayerStep_021edde4(s, 0, target_021ee854, 0x11);
    }
    break;
  case 1:
    if (frame > 0x15E) {
      brightness = 0 - ((frame - 0x15E) * 2);
    } else if (frame <= 0x11) {
      brightness = ((frame - 9) * 2) - 0x10;
    } else {
      brightness = 0;
    }
    ApplyStageBackgroundCue(s, frame - 0x10, target_021ee0b0, 2);
    elapsed = frame - 0x10;
    if (elapsed <= 0x78) {
      ApplySceneLayerStep_021edde4(s, elapsed, target_021ee854, 0x11);
    } else {

      ApplySceneTileLayerStep(s, frame % 64, BeginTransferPromptTransition, 8);
    }
    if (frame > 0x112) {
      SetAnimationIfChanged(s + 0x456D8, 0xC);
    } else if (frame > 0xD1) {
      SetAnimationIfChanged(s + 0x45288, 0xA);
      SetAnimationIfChanged(s + 0x453F8, 8);
    } else if (frame > 0x81) {
      SetSpriteAnimationIndex(s + 0x45288, 9);
      SetSpriteAnimationIndex(s + 0x453F8, 7);
      SetControlVisibility(s + 0x454A0, 0);
      SetSpriteAnimationIndex(s + 0x456D8, 0xB);
    }
    if (frame >= 0x166) {
      SetControlVisibility(s + 0x451C0, 0);
      SetControlVisibility(s + 0x45330, 0);
      SetControlVisibility(s + 0x45610, 0);
      LoadPaletteFromBuffer((void *)((0xC * GetSpriteShapeSizeIndex(0x18)) + target_021a0a6c),
                      target_021f0d50, 0);
      LoadSceneResourceMemory(target_021a0b70, 0x10, target_02215d3c, 0, 1U);
      (*(short *)(s + 0x44EA8)) = 0xB1;
      (*(short *)(s + 0x44EAA)) = 0x89;
      SetSpriteAnimationIndex(s + 0x44F5C, 0xA);
      SetControlVisibility(s + 0x44E94, 1);
      (*(int *)(s + 0x45018)) = 2;
    }
    break;
  case 2:
    if (frame < 0x16F) {
      brightness = ((frame - 0x167) * 2) - 0x10;
    } else {
      brightness = 0;
    }
    ApplySceneLayerStep_021ed7c4(s, 0, target_021ee4c8, 0xC);
    ApplySceneLayerStep_021ed69c(s, 0, target_021ee708, 0xD);
    break;
  }
  if (brightness > 0) {
    brightness = 0;
  }
  if (brightness < -0x10) {
    brightness = -0x10;
  }
  (*(int *)(target_020c94f4 + 0x118)) = 2;
  (*(int *)(target_020c94f4 + 0x11C)) = 0x16;
  (*(int *)(target_020c94f4 + 0x12C)) = brightness;
  (*(int *)(target_020c94f4 + 0x240)) = 2;
  (*(int *)(target_020c94f4 + 0x244)) = 0x16;
  (*(int *)(target_020c94f4 + 0x254)) = brightness;
  if (frame >= 0x178) {
    return 1;
  }
  return 0;
}