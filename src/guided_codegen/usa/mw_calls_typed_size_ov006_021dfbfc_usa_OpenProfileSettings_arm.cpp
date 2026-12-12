/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenProfileSettings ov006_021dfbfc_usa_OpenProfileSettings
#define SetControlVisibility target_0200ea20
#define LoadScreenTilemap target_02009380
#define SeekControlAnimationToEnd target_0200e360
#define LoadTwoResources target_0200136c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlOffsetY target_0200f53c
#define ShowControlWithParams target_02012198
#define SetProfileControlsVisibility target_021e0dd8
#define ShowProfileSettingsEntry target_021e0f88
#define Thunk_DestructMusicArrangeScene_021e212c target_021e212c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef int s32;
typedef unsigned u32;
#define FIELD_AT(p, t, k) (*(t)((u8 *)(p) + (k)))
extern "C" {
void LoadTwoResources(u8 *);
void LoadScreenTilemap(u8 *, u8 *, int, int);
void SetSpriteAnimationIndex(u8 *, short);
void SeekControlAnimationToEnd(u8 *);
int SetControlVisibility(u8 *, int);
void SetControlOffsetY(u8 *, int);
void ShowControlWithParams(u8 *, int, int, int, int);
extern MemberCallbackRecord target_020bfc00;
extern u8 target_020c94f4[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
void SetProfileControlsVisibility(u8 *);
void ShowProfileSettingsEntry(u8 *, int);
extern MemberCallbackRecord target_021e17a0[];
extern u8 target_021e2064[];
extern u8 Thunk_DestructMusicArrangeScene_021e212c[];
extern u8 target_021e2158[];
extern u8 target_021e216c[];
}

extern "C" void OpenProfileSettings(u8 *scene) {

  LoadTwoResources(target_021e2064);
  FIELD_AT(target_020c94f4, volatile s32 *, 0x138) =
      ((FIELD_AT(target_020c94f4, volatile s32 *, 0x138) & ~2) | 5);
  FIELD_AT(target_020c94f4, volatile s32 *, 0x10) =
      (FIELD_AT(target_020c94f4, volatile s32 *, 0x10) | 9);
  LoadScreenTilemap(target_021a0b20, Thunk_DestructMusicArrangeScene_021e212c, 0, 0);
  LoadScreenTilemap(target_021a0ad0, target_021e2158, 0, 0);
  LoadScreenTilemap(target_021a0b0c, target_021e216c, 0, 0);
  SetProfileControlsVisibility(scene);
  SetControlVisibility(scene + 0x4CB8, 1);
  SetControlVisibility(scene + 0x5070, 1);
  SetSpriteAnimationIndex(scene + 0x5138, 0x23);
  SetControlVisibility(scene + 0x3988, 1);
  SetControlVisibility(scene + 0x4620, 1);
  SetControlVisibility(scene + 0x46F8, 0);
  SetControlVisibility(scene + 0x4868, 1);
  {
    MemberCallbackRecord firstCallback = target_021e17a0[37];
    firstCallback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0x48D4) = firstCallback;
  }
  SetControlVisibility(scene + 0x49D8, 0);
  SetControlVisibility(scene + 0x4B48, 1);
  {
    MemberCallbackRecord secondCallback = target_021e17a0[36];
    secondCallback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0x4BB4) = secondCallback;
  }
  SetControlOffsetY(scene + 0x4B48, 0x20);
  ShowProfileSettingsEntry(scene, FIELD_AT(scene, s32 *, 0x11BE8));
  SeekControlAnimationToEnd(scene + 0x3D40);
  SeekControlAnimationToEnd(scene + 0x4B48);
  ShowControlWithParams(scene + 0x5438, 1, 0x10, 1, 1U);
  *(MemberCallbackRecord *)(scene + 0x54EC) = target_020bfc00;
}
