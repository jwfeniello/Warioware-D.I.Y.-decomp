/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSceneModePrompt_021e66c8 ov012_021e66c8_usa_OpenSceneModePrompt
#define GetScenePromptConfig target_0203a2dc
#define gEditLock target_021a2c24
#define PickRandomSceneVariant_021e9da8 target_021e9da8
#define ConfigurePromptWindow_020386ec target_020386ec
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaySoundEffect target_02005ba4
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021ecd00[];
extern int gEditLock;
extern u8 target_0219f010[];
int PickRandomSceneVariant_021e9da8(u8 *);
void ConfigurePromptWindow_020386ec(u8 *, u8 *, MemberCallbackRecord),
    SetSpriteAnimationIndex(u8 *, int), GetScenePromptConfig(u8 *, int),
    PlaySoundEffect(u8 *, int);
}

extern "C" void OpenSceneModePrompt_021e66c8(u8 *s) {
  int msg = GetMessageString(gMessageBank, PickRandomSceneVariant_021e9da8(s));
  SizePromptToText(s, s + 0x27e4, msg, 608, 1, 11, 12, 20);
  ConfigurePromptWindow_020386ec(s, s + 0x1dd24, gNoCallback);
  SetSpriteAnimationIndex(s + 0x1ddec, 41);
  MemberCallbackRecord cb = target_021ecd00[52];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x1ddd8) = cb;
  switch (gEditLock) {
  case 0:
  case 4:
    GetScenePromptConfig(s + 0x1dd24, 2);
    break;
  case 2:
    GetScenePromptConfig(s + 0x1dd24, 4);
    break;
  case 3:
    GetScenePromptConfig(s + 0x1dd24, 3);
    break;
  }
  PlaySoundEffect(s + 0x285c, 88);
  target_0219f010[0xd3] = 1;
}
