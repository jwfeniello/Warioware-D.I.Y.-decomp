/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenProfileSelectionScreen ov006_021df47c_usa_OpenProfileSelectionScreen
#define SetControlVisibility target_0200ea20
#define LoadScreenTilemap target_02009380
#define SeekControlAnimationToEnd target_0200e360
#define Thunk_DestructMusicArrangeScene_021e212c target_021e212c
#define ConfigureMenuDisplayMode target_021e20bc
#define LoadTwoResources target_0200136c
#define SetMasterVolume target_0200620c
#define SetProfileControlsVisibility target_021e0dd8
#define SelectProfileMenuItem target_021e0e64
#define SetControlOffsetY target_0200f53c
#define ShowControlWithParams target_02012198
#define SetSpriteAnimationIndex target_0200aa2c
#define SetMenuMessageTextExpanded target_02043ae4
#define StartSoundStreamIfInactive target_020183a4
#define ActivateButtonAndPlaySound target_02037bd4
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_021e2064[], target_020ca010[], target_021a0b20[],
    target_021a0ad0[], target_021a0b34[], target_021a0b0c[], Thunk_DestructMusicArrangeScene_021e212c[],
    ConfigureMenuDisplayMode[], target_021e217c[], target_021e2158[], target_021e218c[],
    target_021a2760[];
extern MemberCallbackRecord target_021e17a0[], target_020bfc00;
void LoadTwoResources(u8 *), SetMasterVolume(u8 *, int, int),
    LoadScreenTilemap(u8 *, u8 *, int, int), SetProfileControlsVisibility(u8 *),
    SetControlVisibility(u8 *, int), SelectProfileMenuItem(u8 *, int),
    SeekControlAnimationToEnd(u8 *), SetControlOffsetY(u8 *, int),
    target_021e044c(u8 *, u8 *), ShowControlWithParams(u8 *, int, int, int, int),
    SetSpriteAnimationIndex(u8 *, int), SetMenuMessageTextExpanded(u8 *, u8 *),
    StartSoundStreamIfInactive(u8 *), ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int);
u8 *GetMessageString(u8 *, int);
}
struct Display {
  u8 p[16];
  unsigned primary;
  u8 skip[0x124];
  unsigned secondary;
};
extern "C" Display target_020c94f4;

extern "C" void OpenProfileSelectionScreen(u8 *s,
                                                              u8 *control) {
  LoadTwoResources(target_021e2064);
  SetMasterVolume(target_020ca010, 127, 1);
  volatile Display *d = &target_020c94f4;
  volatile Display *d2 = &target_020c94f4;
  unsigned flags = d->secondary;
  flags &= ~2;
  flags |= 5;
  d->secondary = flags;
  unsigned bits = d2->primary;
  d2->primary = bits & ~12;
  LoadScreenTilemap(target_021a0b20, Thunk_DestructMusicArrangeScene_021e212c, 0, 0);
  LoadScreenTilemap(target_021a0ad0, ConfigureMenuDisplayMode, 0, 0);
  SetProfileControlsVisibility(s);
  SetControlVisibility(s + 19640, 1);
  SetControlVisibility(s + 20592, 0);
  SetControlVisibility(s + 9512, 1);
  SetControlVisibility(s + 17952, 1);
  SetControlVisibility(s + 18168, 1);
  {
    MemberCallbackRecord cb = target_021e17a0[32];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 18276) = cb;
  }
  SetControlVisibility(s + 18536, 0);
  SetControlVisibility(s + 18904, 0);
  SetControlVisibility(s + 19272, 1);
  {
    MemberCallbackRecord cb = target_021e17a0[2];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 19380) = cb;
  }
  SelectProfileMenuItem(s, *(int *)(s + 0x11be4));
  SeekControlAnimationToEnd(s + 0x2ea0);
  SetControlOffsetY(s + 0x4b48, 32);
  SeekControlAnimationToEnd(s + 0x4b48);
  target_021e044c(s, control);
  ShowControlWithParams(s + 0x5438, 1, 16, 1, 1);
  *(MemberCallbackRecord *)(s + 0x54ec) = target_020bfc00;
}
