/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_OnLevelUp ov023_021eb904_usa_ShuffleStageSequence
#define gRandom target_01ffe200
#define NextMicrogameRandomValue target_01ff8024
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define gPlayTempo target_020c0b70
#define PlaySoundIfEnabled target_02005b84
#define gPlayMaxLives target_021a2c44
#define gScreens target_020c94f4
#define SetAnimationIfChanged target_0200aa6c
#define SetSpritePosition_021e920c target_021e920c
#define PlaySoundEffectAlt target_02005bb0
#define SetPlayMusicTempo target_021e41c4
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
extern u8 gRandom[];
unsigned NextMicrogameRandomValue(void *);
}

extern "C" void AshleyStage_OnLevelUp(u8 *s) {
  int deck[17];
  *(int *)(s + 284548) = 0;
  *(int *)(s + 284552) = 0;
  *(int *)(s + 284556) = 0;
  *(int *)(s + 286812) = 0;
  if (NextMicrogameRandomValue(gRandom) % 5 == 0)
    (*(int *)(s + 0x4605c)) = 1;
  unsigned roll = NextMicrogameRandomValue(gRandom) % 10;
  if (roll == 0)
    (*(int *)(s + 0x46030)) = 1;
  else if (roll <= 4)
    (*(int *)(s + 0x46030)) = 3;
  else if (roll <= 6)
    (*(int *)(s + 0x46030)) = 5;
  else {
    (*(int *)(s + 0x46030)) = 10;
    (*(int *)(s + 0x4605c)) = 2;
  }
  for (int i = 0; i < 17; i++)
    deck[i] = i;
  for (int i = 16; i > 0; i--) {
    int j = NextMicrogameRandomValue(gRandom) % (i + 1);
    int t = deck[i];
    deck[i] = deck[j];
    deck[j] = t;
  }
  if ((deck[0] == 1 || deck[0] == 4 || deck[0] == 6 || deck[0] == 9 ||
       deck[0] == 14))
    for (int i = 16; i >= 0; i--) {
      int t = deck[i];
      if (!(t == 1 || t == 4 || t == 6 || t == 9 || t == 14)) {
        deck[i] = deck[0];
        deck[0] = t;
        break;
      }
    }
  if ((NextMicrogameRandomValue(gRandom) & 1) && (*(int *)(s + 0x46030)) > 1)
    for (int i = 16; i >= 0; i--) {
      int t = deck[i];
      if ((t == 1 || t == 4 || t == 6 || t == 9 || t == 14)) {
        deck[i] = deck[(*(int *)(s + 0x46030)) - 1];
        deck[(*(int *)(s + 0x46030)) - 1] = t;
        break;
      }
    }
  for (int i = 0; i < (*(int *)(s + 0x46030)); i++)
    ((int *)(s + 0x46034))[i] = deck[i];
  *(int *)(s + 0x44f90) = (gPlayTempo << 12) / 120;
  SetControlVisibility(s + 0x44e94, 1);
  *(short *)(s + 0x44ea8) = 177;
  *(short *)(s + 0x44eaa) = 137;
  SetSpriteAnimationIndex(s + 0x44f5c, 10);
  SetSpriteAnimationIndex(s + 0x45858, 0);
  *(short *)(s + 0x457a4) = 48;
  *(short *)(s + 0x457a6) = 24;
  SetControlVisibility(s + 0x45790, 0);
  PlaySoundIfEnabled(s + 0x411c8, 490);
}
