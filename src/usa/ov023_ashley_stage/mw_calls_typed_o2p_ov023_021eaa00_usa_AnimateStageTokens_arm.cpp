/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_UpdateWonOutro ov023_021eaa00_usa_AnimateStageTokens
#define SetAnimationIfChanged target_0200aa6c
#define ApplySceneLayerStep_021ed7c4 target_021ed7c4
#define ApplySceneLayerStep_021ed69c target_021ed69c
#define PlaySoundEffect target_02005ba4
#define SetTrackTempoAndPitch target_021e42ec
#define gPlayMaxLives target_021a2c44
#define gPlayTempo target_020c0b70
#define gScreens target_020c94f4
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define SetSpritePosition_021e920c target_021e920c
#define PlaySoundEffectAlt target_02005bb0
#define PlaySoundIfEnabled target_02005b84
#define SetPlayMusicTempo target_021e41c4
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
extern int gPlayMaxLives, gPlayTempo;
extern u8 gScreens[], target_021ee920[], target_021ee5e8[];
void SetControlVisibility(void *, int), SetSpriteAnimationIndex(void *, short),
    SetAnimationIfChanged(void *, int), SetSpritePosition_021e920c(Widget *, short, short),
    PlaySoundEffectAlt(u8 *, int), PlaySoundIfEnabled(u8 *, int),
    SetPlayMusicTempo(u8 *), ApplySceneLayerStep_021ed7c4(u8 *, int, u8 *, int),
    ApplySceneLayerStep_021ed69c(u8 *, int, u8 *, int), PlaySoundEffect(u8 *, int),
    SetTrackTempoAndPitch(u8 *, u8 *);
}
struct Layout {
  u8 padding[0x45020];
  Motion motion[3];
};
struct Widgets {
  u8 padding[0x448d4];
  Widget tokens[3];
};
static inline void position(Widget *w, short x, short y) {
  w->x = x;
  w->y = y;
}

extern "C" void AshleyStage_UpdateWonOutro(u8 *s, int timer) {
  int t = timer >> 12;
  ApplySceneLayerStep_021ed7c4(s, t, target_021ee920, 19);
  ApplySceneLayerStep_021ed69c(s, t, target_021ee5e8, 12);
  if (t > 30) {
    int i = 0;
    do {
      u8 *m = s + i * 16, *z = s + i * 368;
      Layout *r = (Layout *)s;
      Widgets *w = (Widgets *)s;
      (*(int *)(m + 0x45020)) += (*(int *)(m + 0x45028));
      (*(int *)(m + 0x45024)) += (*(int *)(m + 0x4502c));
      position(&w->tokens[i], (*(int *)(m + 0x45020)) >> 12,
               (*(int *)(m + 0x45024)) >> 12);
      ++i;
    } while (i < 3);
    if (!s[0x46068]) {
      PlaySoundEffect(s + 0x46060, 291);
      SetTrackTempoAndPitch(s, s + 0x46060);
      s[0x46068] = 1;
    }
  }
  if (t > 34) {
    *(short *)(s + 0x44ea8) = 177;
    *(short *)(s + 0x44eaa) = 137;
    SetAnimationIfChanged(s + 0x44f5c, 11);
  }
}
