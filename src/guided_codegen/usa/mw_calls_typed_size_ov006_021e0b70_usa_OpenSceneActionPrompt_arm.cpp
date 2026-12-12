/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSceneActionPrompt_021e0b70 ov006_021e0b70_usa_OpenSceneActionPrompt
#define gSaveManager target_021a2d24
#define ResetSaveDataAndMarkDirty target_0202876c
#define ConfigurePromptWindow_020386ec target_020386ec
#define SetSpriteAnimationIndex target_0200aa2c
#define GetScenePromptConfig target_0203a2dc
#define PlaySoundEffect target_02005ba4
#define gSaveManagerHigh target_021cad24
#define PickRandomSceneVariant_021e13b8 target_021e13b8
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_0219f010[], target_021a4d24[], gSaveManagerHigh[],
    gSaveManager[];
extern MemberCallbackRecord target_021e17a0[];
int PickRandomSceneVariant_021e13b8(u8 *), target_021e20ac(u8 *);
void ResetSaveDataAndMarkDirty(u8 *), ConfigurePromptWindow_020386ec(u8 *, u8 *, MemberCallbackRecord),
    SetSpriteAnimationIndex(u8 *, int), GetScenePromptConfig(u8 *, int),
    PlaySoundEffect(u8 *, int);
}

extern "C" void OpenSceneActionPrompt_021e0b70(u8 *s) {
  int msg = GetMessageString(gMessageBank, 0x18000e);
  SizePromptToText(s, s + 9492, msg, 768, 1, 11, 12, 20);
  ConfigurePromptWindow_020386ec(s, s + 21160, gNoCallback);
  ResetSaveDataAndMarkDirty(gSaveManager);
  SetSpriteAnimationIndex(s + 21360, 68);
  GetScenePromptConfig(s + 21160, 1);
  MemberCallbackRecord cb = target_021e17a0[25];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 21340) = cb;
  PlaySoundEffect(s + 288, 88);
  target_0219f010[0xd3] = 1;
}
