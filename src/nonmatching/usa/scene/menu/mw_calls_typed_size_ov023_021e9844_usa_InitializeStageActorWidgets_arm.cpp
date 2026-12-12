/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeStageActorWidgets ov023_021e9844_usa_InitializeStageActorWidgets
#define SetSpriteAnimParams target_020118bc
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetControlVisibility target_0200ea20
#define GetSpriteShapeSizeIndex target_02007eb0
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadPaletteFromBuffer target_02007b0c
#define LoadSceneResourceMemory target_0200b1c0
#define SetSpritePosition_021e920c target_021e920c
#define PlaySoundEffectAlt target_02005bb0
#define ApplySceneLayerStep_021ed7c4 target_021ed7c4
#define ApplySceneLayerStep_021ed69c target_021ed69c
#define InitStageActorWidget target_021ed56c
#define SetAnimationIfChanged target_0200aa6c
#define ApplySpriteIfEnabled target_02005b84
#define SetSceneTrackPitch target_021e41c4
#define PlaySoundEffect target_02005ba4
#define SetTrackTempoAndPitch target_021e42ec
#define InitializeSceneSpritePositions target_021ee330
#define UpdateAnimationTimer target_0200d814
#define StartWidgetMotionDefault target_0200d75c
#define _s32_div_f target_020b3f68
#define BeginTransferPromptTransition target_021ee264
#define LoadTwoResources target_0200136c
#define SetSceneLayerParams target_02008ddc
#define ApplyStageBackgroundCue target_021edba4
#define ApplySceneTileLayerStep target_021ed9a8
#define LoadSceneResourceDefault target_02007a58
#define LoadSceneResourceFile target_0200b0d8
#define ApplySceneLayerStep_021edde4 target_021edde4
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
extern "C" {
extern u8 target_0221957c[], target_021f0440[];
extern short target_021eee26[], target_021eee20[];
void InitStageActorWidget(void *);
}

extern "C" void InitializeStageActorWidgets(u8 *s) {
  InitStageActorWidget(s);
  (*(int *)(s + 0x45004)) = -1;
  (*(int *)(s + 0x45008)) = -1;
  PlaySoundEffectAlt(s + 0x46060, 1);
  (*(int *)(target_020c94f4 + 0x10)) =
      (int)((*(int *)(target_020c94f4 + 0x10)) | 2);
  (*(int *)(target_020c94f4 + 0x138)) =
      (int)((*(int *)(target_020c94f4 + 0x138)) | 2);
  (*(int *)(target_020c94f4 + 0xC4)) = 0;
  (*(int *)(target_020c94f4 + 0x118)) = 2;
  (*(int *)(target_020c94f4 + 0x11C)) = 0x16;
  (*(int *)(target_020c94f4 + 0x12C)) = 0;
  (*(int *)(target_020c94f4 + 0x240)) = 2;
  (*(int *)(target_020c94f4 + 0x244)) = 0x16;
  (*(int *)(target_020c94f4 + 0x254)) = 0;
  LoadSceneResourceMemory(target_021a0b70, 0x10, target_02215d3c, 0, 1U);
  LoadSceneResourceMemory(target_021a0b70, 0x20, target_0221957c, 0, 1U);
  LoadPaletteFromBuffer((void *)((0xC * GetSpriteShapeSizeIndex(0x14)) + target_021a0a6c),
                  target_021f0440, 0);
  LoadPaletteFromBuffer((void *)((0xC * GetSpriteShapeSizeIndex(0x24)) + target_021a0a6c),
                  target_021f0440, 0);
  LoadPaletteFromBuffer((void *)((0xC * GetSpriteShapeSizeIndex(0x18)) + target_021a0a6c),
                  target_021f0d50, 0);
  LoadPaletteFromBuffer((void *)((0xC * GetSpriteShapeSizeIndex(0x28)) + target_021a0a6c),
                  target_021f0d50, 0);
  **(short **)(target_021a0a6c + 12 * GetSpriteShapeSizeIndex(0x14) + 4) = 0;

  **(short **)(target_021a0a6c + 12 * GetSpriteShapeSizeIndex(0x24) + 4) = 0;
  for (int i = 0; i < 3; i++) {
    u8 *w = s + 0x43344 + i * 368;
    SetSpriteAnimParams(w, *(int *)(s + 0x42314), *(int *)(s + 0x42318), 0);
    *(short *)(s + i * 368 + 0x434b0) = 40;
    SetSpriteAnimationIndex(w + 200, 1);
    SetSpritePosition_021e920c((Widget *)w, target_021eee26[i], target_021eee20[i]);
  }
  for (int i = 0; i < 4; i++) {
    u8 *w = s + 0x43794 + i * 368;
    SetSpriteAnimParams(w, *(int *)(s + 0x42314), *(int *)(s + 0x42318), 0);
    *(short *)(s + i * 368 + 0x43900) = 40;
    SetSpriteAnimationIndex(w + 200, 11);
  }
  SetSpriteAnimParams(s + 0x44D24, (*(int *)(s + 0x42304)), (*(int *)(s + 0x42308)),
                  0);
  (*(short *)(s + 0x44E90)) = 0x18;
  SetSpriteAnimParams(s + 0x44E94, (*(int *)(s + 0x42304)), (*(int *)(s + 0x42308)),
                  0);
  (*(short *)(s + 0x45000)) = 0x18;
  (*(short *)(s + 0x44EA8)) = 0xB1;
  (*(short *)(s + 0x44EAA)) = 0x89;
  SetSpriteAnimationIndex(s + 0x44F5C, 0xA);
  for (int i = 0; i < 4; i++) {
    u8 *w = s + 0x44314 + i * 368;
    if (i == 3) {
      SetSpriteAnimParams(w, *(int *)(s + 0x42314), *(int *)(s + 0x42318), 0);
    } else {
      SetSpriteAnimParams(w, *(int *)(s + 0x42304), *(int *)(s + 0x42308), 0);
    }
    *(short *)(s + i * 368 + 0x44480) = 24;
    SetControlVisibility(w, 0);
  }
  SetSpriteAnimParams(s + 0x43D54, (*(int *)(s + 0x42304)), (*(int *)(s + 0x42308)),
                  0);
  (*(short *)(s + 0x43EC0)) = 0x18;
  SetControlVisibility(s + 0x43D54, 0);
  for (int i = 0; i < 3; i++) {
    u8 *w = s + 0x43ec4 + i * 368;
    SetSpriteAnimParams(w, *(int *)(s + 0x42304), *(int *)(s + 0x42308), 0);
    *(short *)(s + i * 368 + 0x44030) = 24;
    SetControlVisibility(w, 0);
  }
  for (int i = 0; i < 3; i++) {
    u8 *w = s + 0x448d4 + i * 368;
    SetSpriteAnimParams(w, *(int *)(s + 0x42314), *(int *)(s + 0x42318), 0);
    *(short *)(s + i * 368 + 0x44a40) = 40;
    SetSpriteAnimationIndex(w + 200, 16);
    SetControlVisibility(w, 0);
  }
  for (int i = 0; i < 3; i++)
    AttachChildToVector_02010eb0(s + 0x2704, s + 0x448d4 + i * 368);
  for (int i = 0; i < 3; i++)
    AttachChildToVector_02010eb0(s + 0x2704, s + 0x43344 + i * 368);
  for (int i = 0; i < 4; i++)
    AttachChildToVector_02010eb0(s + 0x2704, s + 0x43794 + i * 368);
  AttachChildToVector_02010eb0(s + 0x2704, s + 0x44d24);
  AttachChildToVector_02010eb0(s + 0x2704, s + 0x44e94);
  for (int i = 0; i < 4; i++)
    AttachChildToVector_02010eb0(s + 0x2704, s + 0x44314 + i * 368);
  for (int i = 2; i >= 0; i--)
    AttachChildToVector_02010eb0(s + 0x2704, s + 0x43ec4 + i * 368);
  AttachChildToVector_02010eb0(s + 0x2704, s + 0x43d54);
  SetSpriteAnimParams(s + 0x45790, (*(int *)(s + 0x42304)), (*(int *)(s + 0x42308)),
                  0);
  (*(short *)(s + 0x458FC)) = 0x18;
  SetControlVisibility(s + 0x45790, 0);
  AttachChildToVector_02010eb0(s + 0x2704, s + 0x45790);
  SetSpriteAnimParams(s + 0x45900, (*(int *)(s + 0x42324)), (*(int *)(s + 0x42328)),
                  0);
  (*(short *)(s + 0x45A6C)) = 0x18;
  SetControlVisibility(s + 0x45900, 0);
  SetSpriteAnimParams(s + 0x45BE0, (*(int *)(s + 0x42324)), (*(int *)(s + 0x42328)),
                  0);
  (*(short *)(s + 0x45D4C)) = 0x18;
  SetControlVisibility(s + 0x45BE0, 0);
  SetSpriteAnimParams(s + 0x45D50, (*(int *)(s + 0x42324)), (*(int *)(s + 0x42328)),
                  0);
  (*(short *)(s + 0x45EBC)) = 0x18;
  SetControlVisibility(s + 0x45D50, 0);
  SetSpriteAnimParams(s + 0x45A70, (*(int *)(s + 0x42324)), (*(int *)(s + 0x42328)),
                  0);
  (*(short *)(s + 0x45BDC)) = 0x18;
  SetControlVisibility(s + 0x45A70, 0);
  SetSpriteAnimParams(s + 0x45EC0, (*(int *)(s + 0x42324)), (*(int *)(s + 0x42328)),
                  0);
  (*(short *)(s + 0x4602C)) = 0x18;
  SetControlVisibility(s + 0x45EC0, 0);
  AttachChildToVector_02010eb0(s + 0x2704, s + 0x45900);
  AttachChildToVector_02010eb0(s + 0x2704, s + 0x45be0);
  AttachChildToVector_02010eb0(s + 0x2704, s + 0x45d50);
  AttachChildToVector_02010eb0(s + 0x2704, s + 0x45a70);
  AttachChildToVector_02010eb0(s + 0x2704, s + 0x45ec0);
  ApplySceneLayerStep_021ed7c4(s, 0, target_021ee4c8, 0xC);
  ApplySceneLayerStep_021ed69c(s, 0, target_021ee708, 0xD);
}