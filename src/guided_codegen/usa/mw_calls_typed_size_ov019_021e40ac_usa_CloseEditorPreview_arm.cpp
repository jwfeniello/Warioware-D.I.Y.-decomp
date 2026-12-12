/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseEditorPreview ov019_021e40ac_usa_CloseEditorPreview
#define SetControlVisibility target_0200ea20
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define ResetEditorIdleTimer target_02039d3c
#define ActivateButtonAndPlaySound target_02037bd4
#define SetEntryAnimation target_02011960
#define RefreshEditorPlaybackControls target_021e42c0
#define ShowPromptTextFromRecord target_02037d3c
#define RestartMicrogameRuntime target_01ff9d5c
#define PositionObjectSpriteOverlays target_02033068
#define UpdatePreviewTimeDisplay target_021e9c3c
#define RestartControlAnimation target_0200f274
#define GetSpriteShapeSizeIndex target_02007eb0
#define SetEditorControlByIndex target_02206510
#define NextMicrogameRandomValue target_01ff8024
#define MoveSpriteToObjectPos target_0200f144
#define StartEditorObjectMotionPreview target_021f908c
#define PlaySoundEffect target_02005ba4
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
extern Action target_0220b5e0[];
extern u8 target_01ffe200[];
int SetEditorControlByIndex(u8 *, int, int, int), NextMicrogameRandomValue(u8 *);
void MoveSpriteToObjectPos(u8 *, u8 *, int, int), SetControlVisibility(u8 *, int),
    StartEditorObjectMotionPreview(u8 *), PlaySoundEffect(u8 *, int), ResetEditorIdleTimer(u8 *);
}
#define I(n) (*(int *)(s + (n)))
struct Palette {
  int id;
  unsigned short *colors;
  int other;
};
extern "C" {
extern Palette target_021a0a6c[];
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    SetEntryAnimation(u8 *, int, int), RefreshEditorPlaybackControls(u8 *, u8 *),
    ShowPromptTextFromRecord(u8 *, u8 *, int), RestartMicrogameRuntime(u8 *),
    PositionObjectSpriteOverlays(u8 *), UpdatePreviewTimeDisplay(u8 *), RestartControlAnimation(u8 *, int),
    NNS_SndPlayerStopSeqByPlayerNo(int, int);
int GetSpriteShapeSizeIndex(int);
}

extern "C" void CloseEditorPreview(u8 *s, u8 *w) {
  if (w)
    ActivateButtonAndPlaySound(s, w, 0, 1, 0);
  if (!s[0x2b9c1]) {
    SetEntryAnimation(s + 0x5830, 0, 0);
    RefreshEditorPlaybackControls(s, 0);
  }
  if (w)
    ShowPromptTextFromRecord(s, w, 0);
  RestartMicrogameRuntime(s + 0x2b99c);
  for (int i = 0; i < 15; ++i)
    PositionObjectSpriteOverlays(s + 0x5db98 + i * 280);
  for (int i = 0; i < 16; ++i)
    target_021a0a6c[GetSpriteShapeSizeIndex(20)].colors[i + 16] = 0;
  SetControlVisibility(s + 0x7bc8, 0);
  SetControlVisibility(s + 0x6d28, 0);
  UpdatePreviewTimeDisplay(s);
  s[0x58] |= 128;
  RestartControlAnimation(s + 56, 16);
  *(Callback *)(s + 0xec) = static_cast<Callback>(target_0220b5e0[131]);
  for (int i = 0; i < 4; ++i)
    NNS_SndPlayerStopSeqByPlayerNo(i + 11, 0);
  NNS_SndPlayerStopSeqByPlayerNo(15, 0);
  ResetEditorIdleTimer(s);
}
