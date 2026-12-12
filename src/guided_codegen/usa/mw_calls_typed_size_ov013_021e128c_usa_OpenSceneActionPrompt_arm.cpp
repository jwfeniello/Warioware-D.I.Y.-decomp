/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSceneActionPrompt_021e128c ov013_021e128c_usa_OpenSceneActionPrompt
#define GetScenePromptConfig target_0203a2dc
#define PickRandomSceneVariant_021e20ac target_021e20ac
#define ConfigurePromptWindow_020386ec target_020386ec
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaySoundEffect target_02005ba4
#define gEditLock target_021a2c24
#define gSaveManagerHigh target_021cad24
#define gSaveManager target_021a2d24
#define PickRandomSceneVariant_021e13b8 target_021e13b8
#define ResetSaveDataAndMarkDirty target_0202876c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_0219f010[], target_021a4d24[], gSaveManagerHigh[],
    gSaveManager[];
extern MemberCallbackRecord target_021e3440[];
int PickRandomSceneVariant_021e13b8(u8 *), PickRandomSceneVariant_021e20ac(u8 *);
void ResetSaveDataAndMarkDirty(u8 *), ConfigurePromptWindow_020386ec(u8 *, u8 *, MemberCallbackRecord),
    SetSpriteAnimationIndex(u8 *, int), GetScenePromptConfig(u8 *, int),
    PlaySoundEffect(u8 *, int);
}

extern "C" int gEditLock;

extern "C" void OpenSceneActionPrompt_021e128c(u8 *s) {
  int msg = GetMessageString(gMessageBank, PickRandomSceneVariant_021e20ac(s));
  SizePromptToText(s, s + 9472, msg, 512, 1, 11, 12, 20);
  ConfigurePromptWindow_020386ec(s, s + 50432, gNoCallback);
  SetSpriteAnimationIndex(s + 50632, 196);
  MemberCallbackRecord cb = target_021e3440[24];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 50612) = cb;
  switch (gEditLock) {
  case 0:
  case 4:
    GetScenePromptConfig(s + 50432, 9);
    break;
  case 2:
    GetScenePromptConfig(s + 50432, 11);
    break;
  }
  PlaySoundEffect(s + 9592, 88);
  target_0219f010[0xd3] = 1;
}
