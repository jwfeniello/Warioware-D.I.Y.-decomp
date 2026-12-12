/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartStageWaveTrack ov023_021eb554_usa_StartStageWaveTrack
#define StartWidgetMotionDefault target_0200d75c
#define _s32_div_f target_020b3f68
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateAnimationTimer target_0200d814
#define ApplySpriteIfEnabled target_02005b84
#define SetAnimationIfChanged target_0200aa6c
#define SetSpritePosition_021e920c target_021e920c
#define PlaySoundEffectAlt target_02005bb0
#define SetSceneTrackPitch target_021e41c4
#define ApplySceneLayerStep_021ed7c4 target_021ed7c4
#define ApplySceneLayerStep_021ed69c target_021ed69c
#define PlaySoundEffect target_02005ba4
#define SetTrackTempoAndPitch target_021e42ec
#define InitializeSceneSpritePositions target_021ee330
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

extern "C" void StartStageWaveTrack(u8 *s) {
  ApplySpriteIfEnabled(s + 0x411c8, 489);
  for (int i = 0; i < target_021a2c44; i++)
    if (i < *(int *)(s + 0x411f4))
      SetSpriteAnimationIndex(((Widget *)(s + 0x43794))[i].image, 11);
  *(short *)(s + 0x44ea8) = 177;
  *(short *)(s + 0x44eaa) = 137;
  SetSpriteAnimationIndex(s + 0x44f5c, 10);
  SetControlVisibility(s + 0x44e94, 1);
  *(short *)(s + 279336) = 0;
  *(short *)(s + 279338) = 0;
  *(short *)(s + 279372) = 0;
  *(short *)(s + 279374) = 0;
  SetControlVisibility(s + 0x44314, 0);
  UpdateAnimationTimer(s + 0x44338);
  SetSpriteAnimationIndex(s + 0x443dc, 25);
  *(short *)(s + 0x43d68) = 0;
  *(short *)(s + 0x43d6a) = 0;
  SetControlVisibility(s + 0x43d54, 1);
  UpdateAnimationTimer(s + 0x43d78);
  StartWidgetMotionDefault(s + 0x43d78, _s32_div_f(0, target_020c0b70), 2, 384, 97,
                  4);
  StartWidgetMotionDefault(s + 0x43d78, _s32_div_f(3840, target_020c0b70), 2, 384,
                  97, 4);
  StartWidgetMotionDefault(s + 0x43d78, _s32_div_f(12960, target_020c0b70), 2, 128,
                  97, 2);
  StartWidgetMotionDefault(s + 0x43d78, _s32_div_f(24000, target_020c0b70), 2, 128,
                  97, 2);
  StartWidgetMotionDefault(s + 0x43d78, _s32_div_f(27600, target_020c0b70), 2, -128,
                  97, 2);
  s[0x43d80] &= ~2;
}
