/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowScriptChoice main_0204cac4_usa_ShowScriptChoice
#define gNoCallback target_020bfc00
#define DynamicCast target_020b6384
#define gMessageBank target_021a2760
#define LoadUpperScoreBackground target_021ea640
#define OpenScriptTextWindow target_021ebde8
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define JumpToScriptLabel target_02034f04
#define ConfigureScoreWindow target_021ea214
#define ConfigurePromptActions_02038290 target_02038290
#define ConfigurePromptActions_02038340 target_02038340
#define ConfigurePromptWindow_02038514 target_02038514
#define ScriptCmdCastObject target_02049064
#define ResolveScriptVariableOperandS32 target_0204ce94
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 target_021cc99c[], target_020c27c8[], target_020c2840[],
    target_020c165c[], gMessageBank[];
void LoadUpperScoreBackground(u8 *), OpenScriptTextWindow(u8 *, int),
    SetSoundEditorPanelFlags_021e6f48(u8 *, int), ConfigureScoreWindow(u8 *);
const char *GetMessageString(u8 *, int);
void SizePromptToText(u8 *, u8 *, const char *, int, int, int, int, int);
void ConfigurePromptWindow_02038514(u8 *, MemberCallbackRecord, MemberCallbackRecord);
extern MemberCallbackRecord gNoCallback;
void ScriptCmdCastObject(u8 *);
}
extern "C" {
extern MemberCallbackRecord target_020c2294[], target_020c22b4, target_020c22a4;
void ConfigurePromptActions_02038290(u8 *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                     MemberCallbackRecord, MemberCallbackRecord,
                     MemberCallbackRecord);
void ConfigurePromptActions_02038340(u8 *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                     MemberCallbackRecord, MemberCallbackRecord,
                     MemberCallbackRecord, MemberCallbackRecord);
}

extern "C" int ShowScriptChoice(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  if (!script[0xd5]) {
    script[0xd5] = 1;
    int message = 0;
    ResolveScriptVariableOperandS32(script, &message, command + 4);
    {
      u8 *object = *(u8 **)(script + 8);
      if (object)
        object = DynamicCast(object, target_020c0544, target_020c27c8, -1);
      if (object) {
        LoadUpperScoreBackground(object);
        OpenScriptTextWindow(object, 0);
        SetSoundEditorPanelFlags_021e6f48(object, 1);
      }
    }
    {
      u8 *object = *(u8 **)(script + 8);
      if (object)
        object = DynamicCast(object, target_020c0544, target_020c2840, -1);
      if (object)
        object[0x22458] = 0;
    }
    {
      u8 *object = *(u8 **)(script + 8);
      if (object)
        object = DynamicCast(object, target_020c0544, target_020c165c, -1);
      if (object) {
        *(u8 **)(object + 0x154) = script;
        switch (*(int *)command) {
        case 23: {
          const char *text = GetMessageString(gMessageBank, message);
          SizePromptToText(object, *(u8 **)(script + 0x110), text,
                          *(unsigned short *)(script + 0xd8), 1, 11, 12, 20);
          ConfigurePromptActions_02038290(object, 0, target_020c22b4, target_020c2294[1],
                          gNoCallback, gNoCallback, gNoCallback);
          break;
        }
        case 24: {
          const char *text = GetMessageString(gMessageBank, message);
          SizePromptToText(object, *(u8 **)(script + 0x110), text,
                          *(unsigned short *)(script + 0xd8), 1, 11, 12, 40);
          ConfigurePromptActions_02038340(object, 0, target_020c22a4, target_020c2294[3],
                          target_020c2294[0], gNoCallback, gNoCallback,
                          gNoCallback);
          break;
        }
        }
      }
    }
  }
  u8 *pending = *(u8 **)(script + 0x114);
  if (pending && (((unsigned)pending[0x20] << 28) >> 31)) {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = DynamicCast(object, target_020c0544, target_020c165c, -1);
    if (object)
      *(u8 **)(object + 0x154) = *(u8 **)(script + 8);
    script[0x21] &= ~1;
    return 0;
  }
  u8 first = 0, second = 0, third = 0;
  ResolveScriptVariableOperandU8(script, &first, command + 12);
  ResolveScriptVariableOperandU8(script, &second, command + 20);
  ResolveScriptVariableOperandU8(script, &third, command + 28);
  switch (*(int *)(target_021cc990 + 0x50)) {
  case 0:
    JumpToScriptLabel(target_021cc990, first, 0);
    break;
  case 1:
    JumpToScriptLabel(target_021cc990, second, 0);
    break;
  case 2:
    JumpToScriptLabel(target_021cc990, third, 0);
    break;
  }
  {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = DynamicCast(object, target_020c0544, target_020c27c8, -1);
    if (object) {
      ConfigureScoreWindow(object);
      LoadUpperScoreBackground(object);
      OpenScriptTextWindow(object, 1);
      SetSoundEditorPanelFlags_021e6f48(object, 0);
    }
  }
  {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = DynamicCast(object, target_020c0544, target_020c2840, -1);
    if (object)
      object[0x22458] = 1;
  }
  script[0xd5] = 0;
  return 0;
}
