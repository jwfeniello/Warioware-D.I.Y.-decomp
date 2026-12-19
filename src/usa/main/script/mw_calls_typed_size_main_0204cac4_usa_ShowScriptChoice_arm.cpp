/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdChoice main_0204cac4_usa_ShowScriptChoice
#define gNoCallback target_020bfc00
#define DynamicCast target_020b6384
#define gTypeInfoCDisplayObject target_020c0544
#define gScriptChoiceCallbacks target_020c2294
#define gTutorialScript target_021cc990
#define gTypeInfoCGTSEditor target_020c27c8
#define gTypeInfoCRTEditor target_020c2840
#define gTypeInfoIMenuBase target_020c165c
#define gMessageBank target_021a2760
#define LoadUpperScoreBackground target_021ea640
#define OpenScriptTextWindow target_021ebde8
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ReadScriptU8 target_0204c6d4
#define JumpToScriptLabel target_02034f04
#define ConfigureScoreWindow target_021ea214
#define ShowPromptChoice2 target_02038290
#define ShowPromptChoice3 target_02038340
#define gScriptOperands target_021cc99c
#define ShowPromptSingleA target_02038514
#define ScriptCmdWaitPrompt target_02049064
#define gScriptCommand target_021cc998
#define ReadScriptS32 target_0204ce94
/* NAMES END */
#include "generated/member_callback.h"
#include "generated/script_command.h"
extern "C" {
extern u8 gScriptOperands[], gTypeInfoCGTSEditor[], gTypeInfoCRTEditor[],
    gTypeInfoIMenuBase[], gMessageBank[];
void LoadUpperScoreBackground(u8 *), OpenScriptTextWindow(u8 *, int),
    SetSoundEditorPanelFlags_021e6f48(u8 *, int), ConfigureScoreWindow(u8 *);
const char *GetMessageString(u8 *, int);
void SizePromptToText(u8 *, u8 *, const char *, int, int, int, int, int);
void ShowPromptSingleA(u8 *, MemberCallbackRecord, MemberCallbackRecord);
extern MemberCallbackRecord gNoCallback;
void ScriptCmdWaitPrompt(u8 *);
}
extern "C" {
extern MemberCallbackRecord gScriptChoiceCallbacks[], target_020c22b4, target_020c22a4;
void ShowPromptChoice2(u8 *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                     MemberCallbackRecord, MemberCallbackRecord,
                     MemberCallbackRecord);
void ShowPromptChoice3(u8 *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                     MemberCallbackRecord, MemberCallbackRecord,
                     MemberCallbackRecord, MemberCallbackRecord);
}

extern "C" int ScriptCmdChoice(u8 *script) {
  u8 *command = (u8 *)&gScriptCommand;
  if (!script[0xd5]) {
    script[0xd5] = 1;
    int message = 0;
    ReadScriptS32(script, &message, command + 4);
    {
      u8 *object = *(u8 **)(script + 8);
      if (object)
        object = DynamicCast(object, gTypeInfoCDisplayObject, gTypeInfoCGTSEditor, -1);
      if (object) {
        LoadUpperScoreBackground(object);
        OpenScriptTextWindow(object, 0);
        SetSoundEditorPanelFlags_021e6f48(object, 1);
      }
    }
    {
      u8 *object = *(u8 **)(script + 8);
      if (object)
        object = DynamicCast(object, gTypeInfoCDisplayObject, gTypeInfoCRTEditor, -1);
      if (object)
        object[0x22458] = 0;
    }
    {
      u8 *object = *(u8 **)(script + 8);
      if (object)
        object = DynamicCast(object, gTypeInfoCDisplayObject, gTypeInfoIMenuBase, -1);
      if (object) {
        *(u8 **)(object + 0x154) = script;
        switch (*(int *)command) {
        case 23: {
          const char *text = GetMessageString(gMessageBank, message);
          SizePromptToText(object, *(u8 **)(script + 0x110), text,
                          *(unsigned short *)(script + 0xd8), 1, 11, 12, 20);
          ShowPromptChoice2(object, 0, target_020c22b4, gScriptChoiceCallbacks[1],
                          gNoCallback, gNoCallback, gNoCallback);
          break;
        }
        case 24: {
          const char *text = GetMessageString(gMessageBank, message);
          SizePromptToText(object, *(u8 **)(script + 0x110), text,
                          *(unsigned short *)(script + 0xd8), 1, 11, 12, 40);
          ShowPromptChoice3(object, 0, target_020c22a4, gScriptChoiceCallbacks[3],
                          gScriptChoiceCallbacks[0], gNoCallback, gNoCallback,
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
      object = DynamicCast(object, gTypeInfoCDisplayObject, gTypeInfoIMenuBase, -1);
    if (object)
      *(u8 **)(object + 0x154) = *(u8 **)(script + 8);
    script[0x21] &= ~1;
    return 0;
  }
  u8 first = 0, second = 0, third = 0;
  ReadScriptU8(script, &first, command + 12);
  ReadScriptU8(script, &second, command + 20);
  ReadScriptU8(script, &third, command + 28);
  switch (*(int *)(gTutorialScript + 0x50)) {
  case 0:
    JumpToScriptLabel(gTutorialScript, first, 0);
    break;
  case 1:
    JumpToScriptLabel(gTutorialScript, second, 0);
    break;
  case 2:
    JumpToScriptLabel(gTutorialScript, third, 0);
    break;
  }
  {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = DynamicCast(object, gTypeInfoCDisplayObject, gTypeInfoCGTSEditor, -1);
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
      object = DynamicCast(object, gTypeInfoCDisplayObject, gTypeInfoCRTEditor, -1);
    if (object)
      object[0x22458] = 1;
  }
  script[0xd5] = 0;
  return 0;
}
