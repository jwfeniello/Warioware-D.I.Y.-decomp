/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenProfileEntryScreen ov006_021dff2c_usa_OpenProfileEntryScreen
#define SetControlVisibility target_0200ea20
#define LoadScreenTilemap target_02009380
#define Thunk_DestructMusicArrangeScene_021e212c target_021e212c
#define LoadTwoResources target_0200136c
#define SetMasterVolume target_0200620c
#define SetProfileControlsVisibility target_021e0dd8
#define ShowControlWithParams target_02012198
#define SetSpriteAnimationIndex target_0200aa2c
#define SetMenuMessageTextExpanded target_02043ae4
#define StartSoundStreamIfInactive target_020183a4
#define ActivateButtonAndPlaySound target_02037bd4
#define GetMessageString target_0200c3cc
#define ConfigureMenuDisplayMode target_021e20bc
#define SelectProfileMenuItem target_021e0e64
#define SeekControlAnimationToEnd target_0200e360
#define SetControlOffsetY target_0200f53c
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

extern "C" void OpenProfileEntryScreen(u8 *s) {
  LoadTwoResources(target_021e2064);
  SetMasterVolume(target_020ca010, 50, 1);
  target_020c94f4.secondary |= 7;
  target_020c94f4.primary |= 9;
  LoadScreenTilemap(target_021a0b20, Thunk_DestructMusicArrangeScene_021e212c, 0, 0);
  LoadScreenTilemap(target_021a0b34, target_021e217c, 0, 0);
  LoadScreenTilemap(target_021a0ad0, target_021e2158, 0, 0);
  LoadScreenTilemap(target_021a0b0c, target_021e218c, 0, 0);
  SetProfileControlsVisibility(s);
  SetControlVisibility(s + 19640, 1);
  SetControlVisibility(s + 20592, 1);
  SetSpriteAnimationIndex(s + 0x5138, 36);
  SetControlVisibility(s + 17952, 1);
  SetControlVisibility(s + 18168, 0);
  SetControlVisibility(s + 18536, 0);
  SetControlVisibility(s + 18904, 1);
  {
    MemberCallbackRecord cb = target_021e17a0[33];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 19012) = cb;
  }
  SetControlVisibility(s + 19272, 0);
  SetControlVisibility(s + 16048, 1);
  {
    MemberCallbackRecord cb = target_021e17a0[13];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 148) = cb;
  }
  SetMenuMessageTextExpanded(s + 0x23e8, GetMessageString(target_021a2760, 0x180007));
  StartSoundStreamIfInactive(s + 0x10b88);
  for (int i = 0; i < 8; i++)
    ((int *)(s + 0x11bc0))[i] = 0;
  ShowControlWithParams(s + 0x5438, 1, 16, 1, 1);
  *(MemberCallbackRecord *)(s + 0x54ec) = target_020bfc00;
  ActivateButtonAndPlaySound(s, s + 0x3f88, 0, 0, 0);
}
