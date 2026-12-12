/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetCreationPreviewControls ov012_021e2acc_usa_ResetCreationPreviewControls
#define ActivateButtonAndPlaySound target_02037bd4
#define SetEntryAnimation target_02011960
#define InitTempoTiming target_020346e8
#define SetSpriteAnimationIndex target_0200aa2c
#define PositionSongPreviewCursor target_021e904c
#define SetBgLayersVisibility_021e9d74 target_021e9d74
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define SetAnimationCallback target_0200ee5c
#define RestartControlAnimation target_0200f274
#define ShowControlWithParams target_02012198
#define ResetMenuSoundState target_02005f8c
#define CopyMicrogameScriptData target_0202efe4
/* NAMES END */
typedef unsigned char u8;
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Callback)();
extern "C" {
extern Action target_021ecd00[];
extern Callback gNoCallback;
extern u8 gSaveManager[], target_021b5d24[], target_021a5d24[],
    gSaveManagerHigh[], target_021a2b66, target_020ca010[];
extern int target_021a2ca8, target_021a2c98;
void target_0202f1a8(u8 *, u8 *, int, int, u8 *),
    SetAnimationCallback(u8 *, int, Callback), RestartControlAnimation(u8 *, int),
    ShowControlWithParams(u8 *, int, int, int, int), ResetMenuSoundState(u8 *, int);
}
extern "C" {
void CopyMicrogameScriptData(u8 *, u8 *, int, int),
    ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int), SetEntryAnimation(u8 *, int, int),
    InitTempoTiming(u8 *, int), SetSpriteAnimationIndex(u8 *, int),
    PositionSongPreviewCursor(u8 *), SetBgLayersVisibility_021e9d74(u8 *, int),
    SetControlVisibility(u8 *, int);
extern u8 target_0219f010[];
}

extern "C" void ResetCreationPreviewControls(u8 *s, u8 *w) {
  if (w)
    ActivateButtonAndPlaySound(s, w, 0, 1, 0);
  SetEntryAnimation(s + 0x112e4, 0, 0);
  *(Callback *)(s + 0x11350) = static_cast<Callback>(target_021ecd00[71]);
  *(int *)(s + 0x1e81c) = 0;
  target_0219f010[0xd3] = 0;
  InitTempoTiming(s + 0x1e838, 0);
  *(int *)(s + 0x1e820) = 0;
  s[0x11558] |= 4;
  SetSpriteAnimationIndex(s + 0x115f4, 115);
  PositionSongPreviewCursor(s);
  SetBgLayersVisibility_021e9d74(s, 0);
  for (int i = 44; i <= 48; ++i)
    SetControlVisibility(s + 0x1152c + i * 368, 0);
}
