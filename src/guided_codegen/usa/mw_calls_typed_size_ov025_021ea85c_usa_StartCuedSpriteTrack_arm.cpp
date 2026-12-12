/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartCuedSpriteTrack ov025_021ea85c_usa_StartCuedSpriteTrack
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
#define gPlayTempo target_020c0b70
#define _s32_div_f target_020b3f68
#define StartWidgetMotionDefault target_0200d75c
#define LoadSceneSpriteTiles target_021ef5d0
#define UpdateAnimationTimer target_0200d814
#define SetSpriteAnimationIndex target_0200aa2c
#define PushAnimationKeyframe target_0200d7bc
#define LoadCuedSpriteTrackTiles target_021ef734
#define PlaySoundEffectAlt target_02005bb0
#define PlaySoundIfEnabled target_02005b84
#define gPalettes target_021a0a6c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadPaletteFromBuffer target_02007b0c
#define SetAnimationIfChanged target_0200aa6c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gScreens[], gPalettes[], target_021f098c[];
extern int gPlayTempo;
int GetSpriteShapeSizeIndex(int), _s32_div_f(int, int);
void LoadPaletteFromBuffer(void *, void *, int), LoadSceneSpriteTiles(void *),
    SetControlVisibility(void *, int), SetAnimationIfChanged(void *, int),
    UpdateAnimationTimer(void *),
    StartWidgetMotionDefault(void *, unsigned short, short, short, short, int);
}
typedef unsigned short u16;
extern "C" {
void SetSpriteAnimationIndex(void *, int),
    PushAnimationKeyframe(void *, u16, int, int, int, int, int, int),
    LoadCuedSpriteTrackTiles(void *), PlaySoundEffectAlt(void *, int),
    PlaySoundIfEnabled(void *, int);
}

extern "C" void StartCuedSpriteTrack(u8 *scene) {
  int i;
  int j;

  i = 0;
  do {
    SetControlVisibility((void *)((i * 0x170) + (scene + 0x4290C)), 1);
    i += 1;
  } while (i < 3);
  (*(int *)(scene + 0x42E58)) = _s32_div_f(gPlayTempo << 0xC, 0x78);
  SetControlVisibility(scene + 0x42D5C, 0);
  SetControlVisibility(scene + 0x42D5C, 1);
  (*(short *)(scene + 0x42D70)) = 0x78;
  (*(short *)(scene + 0x42D72)) = 0x14;
  SetControlVisibility(scene + 0x43A4C, 1);
  SetControlVisibility(scene + 0x43BBC, 1);
  SetControlVisibility(scene + 0x42ECC, 1);
  if ((*(u8 *)(scene + 0x44FED)) == 0) {
    SetControlVisibility(scene + 0x4303C, 1);
  }
  SetControlVisibility(scene + 0x431AC, 0);
  SetControlVisibility(scene + 0x4331C, 0);
  SetControlVisibility(scene + 0x4348C, 0);
  SetControlVisibility(scene + 0x435FC, 0);
  SetControlVisibility(scene + 0x4376C, 0);
  SetControlVisibility(scene + 0x438DC, 0);
  (*(short *)(scene + 0x42EE0)) = 0;
  (*(short *)(scene + 0x42EE2)) = 0;
  SetSpriteAnimationIndex(scene + 0x42F94, 5);
  UpdateAnimationTimer(scene + 0x42EF0);
  StartWidgetMotionDefault((scene + 0x42EF0), _s32_div_f(0, gPlayTempo), 5,
                  0x78, 0x7D, 0);
  StartWidgetMotionDefault((scene + 0x42EF0), _s32_div_f(0xB40, gPlayTempo), 5,
                  0x78, 0x7D, 0);
  StartWidgetMotionDefault((scene + 0x42EF0), _s32_div_f(0xBB8, gPlayTempo), 4,
                  0x78, 0x7D, 0);
  StartWidgetMotionDefault((scene + 0x42EF0), _s32_div_f(0x30C0, gPlayTempo),
                  4, 0x78, 0x7D, 0);
  PushAnimationKeyframe(scene + 0x42EF0,
                  (u16)_s32_div_f(0x3138, gPlayTempo), 3, 0x76, 0x7B,
                  4U, 1U, 0x117);
  StartWidgetMotionDefault((scene + 0x42EF0), _s32_div_f(0x3570, gPlayTempo),
                  3, 0x76, 0x56, 4);
  (*(u8 *)(scene + 0x42EF8)) = (u8)((*(u8 *)(scene + 0x42EF8)) & ~2);
  (*(int *)(gScreens + 0x10)) =
      (int)((*(int *)(gScreens + 0x10)) | 2);
  (*(int *)(gScreens + 0x138)) =
      (int)((*(int *)(gScreens + 0x138)) | 2);
  if ((*(u8 *)(scene + 0x44FE1)) != 0) {
    LoadCuedSpriteTrackTiles(scene);
    SetControlVisibility(scene + 0x43D2C, 1);
    SetControlVisibility(scene + 0x4303C, 0);
    j = 0;
    do {
      SetControlVisibility((void *)((j * 0x170) + (scene + 0x4290C)), 0);
      j += 1;
    } while (j < 3);
  } else {
    LoadSceneSpriteTiles(scene);
    SetControlVisibility(scene + 0x43D2C, 0);
  }
  (*(signed char *)(scene + 0x44FF8)) = 0;
  (*(signed char *)(scene + 0x44FF9)) = 0;
  (*(int *)(scene + 0x44FDC)) = 0;
  (*(int *)(gScreens + 0xBC)) = 0;
  (*(int *)(gScreens + 0x1E4)) = 0;
  (*(int *)(gScreens + 0x68)) = 1;
  (*(int *)(gScreens + 0x6C)) = 1;
  (*(int *)(gScreens + 0x190)) = 1;
  (*(int *)(gScreens + 0x194)) = 1;
  PlaySoundEffectAlt(scene + 0x411c8, 1);
  PlaySoundIfEnabled((scene + 0x411C8), 0x1EF);
}
