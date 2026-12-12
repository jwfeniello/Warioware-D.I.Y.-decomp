/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeStageSceneWidgets ov023_021e8e30_usa_InitializeStageSceneWidgets
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define SetSpriteAnimParams target_020118bc
#define AttachChildToVector_02010eb0 target_02010eb0
#define LoadSceneResourceDefault target_02007a58
#define LoadSceneResourceFile target_0200b0d8
#define GetSpriteShapeSizeIndex target_02007eb0
#define ApplySpriteIfEnabled target_02005b84
#define PlaySoundEffect target_02005ba4
#define BeginTransferPromptTransition target_021ee264
#define LoadTwoResources target_0200136c
#define SetSceneLayerParams target_02008ddc
#define ApplyStageBackgroundCue target_021edba4
#define ApplySceneTileLayerStep target_021ed9a8
#define SetAnimationIfChanged target_0200aa6c
#define SetSpritePosition_021e920c target_021e920c
#define PlaySoundEffectAlt target_02005bb0
#define SetSceneTrackPitch target_021e41c4
#define ApplySceneLayerStep_021ed7c4 target_021ed7c4
#define ApplySceneLayerStep_021ed69c target_021ed69c
#define SetTrackTempoAndPitch target_021e42ec
#define InitializeSceneSpritePositions target_021ee330
#define UpdateAnimationTimer target_0200d814
#define StartWidgetMotionDefault target_0200d75c
#define _s32_div_f target_020b3f68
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

extern "C" void InitializeStageSceneWidgets(u8 *s) {
  LoadTwoResources(target_021f03f4);
  (*(int *)(target_020c94f4 + 0x30)) = 7;
  (*(int *)(target_020c94f4 + 0x158)) = 7;
  (*(int *)(target_020c94f4 + 0x48)) = 6;
  (*(int *)(target_020c94f4 + 0x170)) = 6;
  (*(int *)(target_020c94f4 + 0x10)) = 0x17;
  (*(int *)(target_020c94f4 + 0x138)) = 0x17;
  (*(int *)(target_020c94f4 + 0x64)) = 0;
  (*(int *)(target_020c94f4 + 0x68)) = 0;
  (*(int *)(target_020c94f4 + 0x6C)) = 1;
  (*(int *)(target_020c94f4 + 0x18C)) = 0;
  (*(int *)(target_020c94f4 + 0x190)) = 0;
  (*(int *)(target_020c94f4 + 0x194)) = 1;
  (*(int *)(target_020c94f4 + 0x34)) = 1;
  SetSceneLayerParams(target_021a0af8, 3, 0);
  ApplyStageBackgroundCue(s, 0, target_021eeb1c, 0x1C);
  ApplySceneTileLayerStep(s, 0, BeginTransferPromptTransition, 8);
  LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x18)) + target_021a0a6c,
                  target_021f0420, 0);
  LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x28)) + target_021a0a6c,
                  target_021f0420, 0);
  LoadSceneResourceFile(target_021a0b70, 0x10, target_021f0430, 0, 1U);
  LoadSceneResourceFile(target_021a0b70, 0x20, target_021f0430, 0, 1U);
  SetSpriteAnimParams(s + 0x45050, (*(int *)(s + 0x422F4)), (*(int *)(s + 0x422F8)),
                  0);
  (*(short *)(s + 0x451BC)) = 0x18;
  SetSpriteAnimationIndex(s + 0x45118, 1);
  (*(short *)(s + 0x45064)) = 0x80;
  (*(short *)(s + 0x45066)) = 0x51;
  SetControlVisibility(s + 0x45050, 1);
  SetSpriteAnimParams(s + 0x451C0, (*(int *)(s + 0x422F4)), (*(int *)(s + 0x422F8)),
                  0);
  (*(short *)(s + 0x4532C)) = 0x18;
  SetSpriteAnimationIndex(s + 0x45288, 0);
  SetControlVisibility(s + 0x451C0, 0);
  SetSpriteAnimParams(s + 0x45330, (*(int *)(s + 0x422F4)), (*(int *)(s + 0x422F8)),
                  0);
  (*(short *)(s + 0x4549C)) = 0x28;
  SetSpriteAnimationIndex(s + 0x453F8, 0);
  SetControlVisibility(s + 0x45330, 0);
  SetSpriteAnimParams(s + 0x454A0, (*(int *)(s + 0x422F4)), (*(int *)(s + 0x422F8)),
                  0);
  (*(short *)(s + 0x4560C)) = 0x18;
  SetSpriteAnimationIndex(s + 0x45568, 0);
  SetControlVisibility(s + 0x454A0, 0);
  SetSpriteAnimParams(s + 0x45610, (*(int *)(s + 0x422F4)), (*(int *)(s + 0x422F8)),
                  0);
  (*(short *)(s + 0x4577C)) = 0x18;
  SetSpriteAnimationIndex(s + 0x456D8, 0);
  SetControlVisibility(s + 0x45610, 0);
  SetSpriteAnimParams(s + 0x44E94, (*(int *)(s + 0x42304)), (*(int *)(s + 0x42308)),
                  0);
  (*(short *)(s + 0x45000)) = 0x18;
  (*(short *)(s + 0x44EA8)) = 0xB1;
  (*(short *)(s + 0x44EAA)) = 0x89;
  SetSpriteAnimationIndex(s + 0x44F5C, 0xA);
  SetControlVisibility(s + 0x44E94, 0);
  AttachChildToVector_02010eb0(s + 0x2704, s + 0x45050);
  AttachChildToVector_02010eb0(s + 0x2704, s + 0x451c0);
  AttachChildToVector_02010eb0(s + 0x2704, s + 0x45330);
  AttachChildToVector_02010eb0(s + 0x2704, s + 0x454a0);
  AttachChildToVector_02010eb0(s + 0x2704, s + 0x45610);
  AttachChildToVector_02010eb0(s + 0x2704, s + 0x44e94);
  (*(int *)(s + 0x45780)) = 0;
  (*(u8 *)(s + 0x4501C)) = 0;
  ApplySpriteIfEnabled((s + 0x411C8), 0x1E0);
  PlaySoundEffect(s + 0x46060, 290);
}
