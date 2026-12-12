/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSceneActionPrompt_021e0938 ov015_021e0938_usa_OpenSceneActionPrompt
#define gSaveManagerHigh target_021cad24
#define PickRandomSceneVariant_021e13b8 target_021e13b8
#define ConfigurePromptWindow_020386ec target_020386ec
#define SetSpriteAnimationIndex target_0200aa2c
#define GetScenePromptConfig target_0203a2dc
#define PlaySoundEffect target_02005ba4
#define gSaveManager target_021a2d24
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
extern MemberCallbackRecord target_021e3040[];
int PickRandomSceneVariant_021e13b8(u8 *), target_021e20ac(u8 *);
void ResetSaveDataAndMarkDirty(u8 *), ConfigurePromptWindow_020386ec(u8 *, u8 *, MemberCallbackRecord),
    SetSpriteAnimationIndex(u8 *, int), GetScenePromptConfig(u8 *, int),
    PlaySoundEffect(u8 *, int);
}

extern "C" void OpenSceneActionPrompt_021e0938(u8 *s) {
  int msg = GetMessageString(gMessageBank, PickRandomSceneVariant_021e13b8(s));
  SizePromptToText(s, s + 75080, msg, 512, 1, 11, 12, 20);
  ConfigurePromptWindow_020386ec(s, s + 89820, gNoCallback);
  target_021a4d24[0xd72] = *(int *)(gSaveManagerHigh + 0xb48);
  SetSpriteAnimationIndex(s + 90020, 34);
  MemberCallbackRecord cb = target_021e3040[16];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 90000) = cb;
  GetScenePromptConfig(s + 89820, 4);
  PlaySoundEffect(s + 75180, 88);
  target_0219f010[0xd3] = 1;
}
