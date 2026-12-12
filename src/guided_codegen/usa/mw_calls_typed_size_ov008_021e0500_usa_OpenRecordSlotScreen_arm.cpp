/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenRecordSlotScreen ov008_021e0500_usa_OpenRecordSlotScreen
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
#define LoadScreenTilemap target_02009380
#define gSaveManager target_021a2d24
#define RestartControlAnimation target_0200f274
#define gBgLayers target_021a0ad0
#define gNoCallback target_020bfc00
#define LoadSaveRecordToBuffer target_0202be60
#define LoadRecordSlotArchives target_021e3578
#define LoadTwoResources target_0200136c
#define ShowControlWithParams target_02012198
#define PlaySoundIfEnabled target_02005b84
#define IsStorageFlag2Clear target_02039df4
#define gSaveManagerHigh target_021cad24
#define ActivateButtonAndPlaySound target_02037bd4
#define MemCopy32 target_020955c4
#define SetRecordSlotHalfword target_0202a3dc
#define SetAnimationActive target_0200ee2c
#define PlaySoundEffect target_02005ba4
#define GetSaveRecordSize target_0202d410
#define GetRecordSlotHalfword target_0202a3f0
#define PlaySoundEffectAlt target_02005bb0
#define MoveControlToControl target_0200ef78
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define PushControlAnimationKeyframe target_0200d840
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern int target_021a2c34, target_021a2bec, target_021a2bf0;
extern u8 gSaveManager[], gSaveManagerHigh[];
extern MemberCallbackRecord target_021e5540[];
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    MemCopy32(u8 *, u8 *, unsigned), SetRecordSlotHalfword(u8 *, int, int, int),
    SetAnimationActive(u8 *, int), RestartControlAnimation(u8 *, int),
    PlaySoundEffect(u8 *, int);
unsigned GetSaveRecordSize(int);
short GetRecordSlotHalfword(u8 *, int, int);
}
extern "C" {
extern u8 target_021e63a4[], gBgLayers[], target_021a0b20[],
    gScreens[], *target_021e5700[], *target_021e56dc[];
extern MemberCallbackRecord gNoCallback;
void LoadSaveRecordToBuffer(u8 *, u8 *, int, int, int), LoadRecordSlotArchives(u8 *),
    LoadTwoResources(u8 *), LoadScreenTilemap(u8 *, u8 *, int, int),
    SetControlVisibility(u8 *, int), ShowControlWithParams(u8 *, int, int, int, int),
    PlaySoundIfEnabled(u8 *, int), PlaySoundEffectAlt(u8 *, int),
    MoveControlToControl(u8 *, u8 *), UpdateAnimationTimer(u8 *),
    SetWidgetPosition(u8 *, int, int), PushControlAnimationKeyframe(u8 *, int),
    SetSpriteAnimationIndex(u8 *, short);
int IsStorageFlag2Clear();
}

extern "C" void OpenRecordSlotScreen(u8 *s) {
  for (int i = 0; i < 2; i++)
    LoadSaveRecordToBuffer(gSaveManager, s + 0x24c8 + i * 65536, target_021a2c34,
                    10, i);
  LoadRecordSlotArchives(s);
  LoadTwoResources(target_021e63a4);
  LoadScreenTilemap(gBgLayers, target_021e5700[target_021a2c34], 0, 0);
  LoadScreenTilemap(target_021a0b20, target_021e56dc[target_021a2c34], 0, 0);
  *(int *)(gScreens + 16) = 17;
  *(int *)(gScreens + 0x138) = 17;
  SetControlVisibility(s + 0x2266c, 0);
  SetControlVisibility(s + 0x23714, 1);
  *(int *)(s + 0x23720) = 0;
  SetControlVisibility(s + 150172, 0);
  SetControlVisibility(s + 152228, 0);
  SetControlVisibility(s + 153916, 0);
  SetControlVisibility(s + 160756, 0);
  SetControlVisibility(s + 173484, 0);
  SetControlVisibility(s + 191364, 0);
  SetControlVisibility(s + 194524, 0);
  ShowControlWithParams(s + 0x2fa44, 1, 16, 1, 1);
  *(MemberCallbackRecord *)(s + 0x2faf8) = gNoCallback;
  if (IsStorageFlag2Clear())
    PlaySoundIfEnabled(s + 0x22654, 200);
  *(int *)(s + 68) = 0;
  RestartControlAnimation(s + 56, 60);
  {
    MemberCallbackRecord cb = target_021e5540[15];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 236) = cb;
  }
  {
    MemberCallbackRecord cb = target_021e5540[38];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 148) = cb;
  }
}
