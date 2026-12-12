/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ArrangeStageTokens ov023_021e9fd0_usa_ArrangeStageTokens
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define SetSpritePosition_021e920c target_021e920c
#define PlaySoundEffectAlt target_02005bb0
#define ApplySpriteIfEnabled target_02005b84
#define SetSceneTrackPitch target_021e41c4
#define SetAnimationIfChanged target_0200aa6c
#define ApplySceneLayerStep_021ed7c4 target_021ed7c4
#define ApplySceneLayerStep_021ed69c target_021ed69c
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

extern "C" void ArrangeStageTokens(u8 *s) {
  for (int i = 0; i < 3; i++)
    SetControlVisibility(&((Widget *)(s + 0x43344))[i], 1);
  for (int i = 0; i < 4; i++) {
    Widget *w = &((Widget *)(s + 0x43794))[i];
    w->speed = (target_020c0b70 << 12) / 120;
    SetControlVisibility(w, 0);
  }
  for (int i = 0; i < target_021a2c44; i++) {
    Widget *w = &((Widget *)(s + 0x43794))[i];
    SetControlVisibility(w, 1);
    if (i < *(int *)(s + 0x411f4))
      SetSpriteAnimationIndex(w->image, 11);
    SetSpritePosition_021e920c(w, i * 48 + (128 - ((target_021a2c44 - 1) * 48) / 2), 94);
  }
  *(int *)(s + 0x44f90) = (target_020c0b70 << 12) / 120;
  SetControlVisibility(s + 0x44e94, 1);
  *(short *)(s + 0x44ea8) = 177;
  *(short *)(s + 0x44eaa) = 137;
  SetSpriteAnimationIndex(s + 0x44f5c, 10);
  SetControlVisibility(s + 0x44d24, 0);
  for (int i = 0; i < 3; i++)
    SetControlVisibility(&((Widget *)(s + 0x448d4))[i], 0);
  PlaySoundEffectAlt(s + 0x411c8, 1);
  ApplySpriteIfEnabled(s + 0x411c8, 482);
  SetSceneTrackPitch(s);
  *(int *)(target_020c94f4 + 104) = 1;
  *(int *)(target_020c94f4 + 108) = 1;
  *(int *)(target_020c94f4 + 400) = 1;
  *(int *)(target_020c94f4 + 404) = 1;
}
