/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowScriptMessage main_02048e68_usa_ShowScriptMessage
#define DynamicCast target_020b6384
#define LoadUpperScoreBackground target_021ea640
#define OpenScriptTextWindow target_021ebde8
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define ConfigureScoreWindow target_021ea214
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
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

extern "C" int ShowScriptMessage(u8 *script) {
  if (!script[0xd5]) {
    script[0xd5] = 1;
    int message = 0;
    ResolveScriptVariableOperandS32(script, &message, target_021cc99c);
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
        const char *text = GetMessageString(gMessageBank, message);
        SizePromptToText(object, *(u8 **)(script + 0x110), text,
                        *(unsigned short *)(script + 0xd8), 1, 11, 12, 20);
        ConfigurePromptWindow_02038514(object, gNoCallback, gNoCallback);
      }
    }
  }
  ScriptCmdCastObject(script);
  if (!script[0xd5]) {
    {
      u8 *object = *(u8 **)(script + 8);
      if (object)
        object = DynamicCast(object, target_020c0544, target_020c27c8, -1);
      if (object) {
        ConfigureScoreWindow(object);
        LoadUpperScoreBackground(object);
        OpenScriptTextWindow(object, 1);
      }
    }
    {
      u8 *object = *(u8 **)(script + 8);
      if (object)
        object = DynamicCast(object, target_020c0544, target_020c2840, -1);
      if (object)
        object[0x22458] = 1;
    }
  }
  return 0;
}
