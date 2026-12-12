/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartStageKeyframeTrack ov023_021ea784_usa_StartStageKeyframeTrack
#define gPlayTempo target_020c0b70
#define StartWidgetMotionDefault target_0200d75c
#define _s32_div_f target_020b3f68
#define gScreens target_020c94f4
#define SetControlVisibility target_0200ea20
#define gPlayMaxLives target_021a2c44
#define SetSpriteAnimationIndex target_0200aa2c
#define ApplySceneLayerStep_021ed7c4 target_021ed7c4
#define ApplySceneLayerStep_021ed69c target_021ed69c
#define UpdateAnimationTimer target_0200d814
#define SetAnimationIfChanged target_0200aa6c
#define SetSpritePosition_021e920c target_021e920c
#define PlaySoundEffectAlt target_02005bb0
#define PlaySoundIfEnabled target_02005b84
#define SetPlayMusicTempo target_021e41c4
#define PlaySoundEffect target_02005ba4
#define SetTrackTempoAndPitch target_021e42ec
/* NAMES END */
typedef unsigned char u8;
struct Widget {
  u8 padding[20];
  short x, y;
  u8 middle[176], image[52];
  int speed;
  u8 tail[112];
};
extern "C" {
extern int gPlayMaxLives, gPlayTempo;
extern u8 gScreens[], target_021ee920[], target_021ee5e8[];
void SetControlVisibility(void *, int), SetSpriteAnimationIndex(void *, short),
    SetAnimationIfChanged(void *, int), SetSpritePosition_021e920c(Widget *, short, short),
    PlaySoundEffectAlt(u8 *, int), PlaySoundIfEnabled(u8 *, int),
    SetPlayMusicTempo(u8 *), ApplySceneLayerStep_021ed7c4(u8 *, int, u8 *, int),
    ApplySceneLayerStep_021ed69c(u8 *, int, u8 *, int), PlaySoundEffect(u8 *, int),
    SetTrackTempoAndPitch(u8 *, u8 *);
}
extern "C" {
extern int target_021ee0a4[], target_021ee08c[], target_021ee098[];
}
extern "C" {
extern u8 target_021ee330[], target_021ee3b4[];
void UpdateAnimationTimer(void *),
    StartWidgetMotionDefault(void *, unsigned short, int, int, int, int);
int _s32_div_f(int, int);
}

extern "C" void StartStageKeyframeTrack(u8 *s) {
  for (int i = 0; i < 3; i++)
    SetControlVisibility(&((Widget *)(s + 0x43344))[i], 1);
  for (int i = 0; i < 4; i++)
    SetControlVisibility(&((Widget *)(s + 0x43794))[i], i < gPlayMaxLives);
  *(short *)(s + 0x44ea8) = 177;
  *(short *)(s + 0x44eaa) = 137;
  SetSpriteAnimationIndex(s + 0x44f5c, 10);
  SetControlVisibility(s + 0x44e94, 1);
  ApplySceneLayerStep_021ed7c4(s, 0, target_021ee330, 11);
  ApplySceneLayerStep_021ed69c(s, 0, target_021ee3b4, 11);
  *(int *)(gScreens + 104) = 1;
  *(int *)(gScreens + 108) = 1;
  *(int *)(gScreens + 400) = 1;
  *(int *)(gScreens + 404) = 1;
  *(short *)(s + 0x43d68) = 0;
  *(short *)(s + 0x43d6a) = 0;
  SetControlVisibility(s + 0x43d54, 1);
  UpdateAnimationTimer(s + 0x43d78);
  StartWidgetMotionDefault(s + 0x43d78, _s32_div_f(0, gPlayTempo), 1, 130, 256,
                  1);
  StartWidgetMotionDefault(s + 0x43d78, _s32_div_f(840, gPlayTempo), 1, 130,
                  256, 1);
  StartWidgetMotionDefault(s + 0x43d78, _s32_div_f(2400, gPlayTempo), 1, 130,
                  96, 1);
  StartWidgetMotionDefault(s + 0x43d78, _s32_div_f(9840, gPlayTempo), 1, 130,
                  96, 1);
  StartWidgetMotionDefault(s + 0x43d78, _s32_div_f(12600, gPlayTempo), 1, 130,
                  -64, 1);
  s[0x43d80] &= ~2;
}
