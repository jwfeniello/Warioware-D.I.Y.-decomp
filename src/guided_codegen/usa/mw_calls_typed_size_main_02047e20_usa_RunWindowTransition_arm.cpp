/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunWindowTransition main_02047e20_usa_RunWindowTransition
#define gScreens target_020c94f4
#define DynamicCast target_020b6384
#define LoadUpperScoreBackground target_021ea640
#define OpenScriptTextWindow target_021ebde8
#define ResolveScriptVariableOperandS16 target_0204c84c
#define SetMenuControlsVisibility target_020463c0
#define RestoreDisplaySettings target_02046a2c
#define ReadScriptBoolean target_0204c52c
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
struct DisplayMasks {
  u8 pad[0x114];
  int main;
  u8 gap[0x124];
  int sub;
};
struct WindowFlags {
  u8 primary : 1, alternate : 1, enabled : 1, rest : 5;
};
extern "C" {
extern DisplayMasks gScreens;
extern u8 target_020c27c8[], target_020c2840[];
void LoadUpperScoreBackground(u8 *), OpenScriptTextWindow(u8 *, int);
short ResolveScriptVariableOperandS16(u8 *, short *, const void *);
void SetMenuControlsVisibility(u8 *, int, int, int), RestoreDisplaySettings(u8 *);
}

extern "C" int RunWindowTransition(u8 *script) {
  if (!(*(u8 **)(script + 0x124)))
    return 1;
  u8 *command = (u8 *)&target_021cc998;
  u8 open = 1;
  ReadScriptBoolean(script, &open, command + 4);
  if (!script[0xd5]) {
    script[0xd5] = 1;
    short first = 0, last = 1;
    u8 skip = 0;
    ResolveScriptVariableOperandS16(script, &first, command + 12);
    ResolveScriptVariableOperandS16(script, &last, command + 20);
    ReadScriptBoolean(script, &skip, command + 28);
    int mode = open ? 1 : 2;
    {
      u8 *object = *(u8 **)(script + 8);
      if (object)
        object = DynamicCast(object, target_020c0544, target_020c27c8, -1);
      if (object) {
        LoadUpperScoreBackground(object);
        OpenScriptTextWindow(object, 0);
      }
    }
    {
      u8 *object = *(u8 **)(script + 8);
      if (object)
        object = DynamicCast(object, target_020c0544, target_020c2840, -1);
      if (object)
        object[0x22458] = 0;
    }
    ((WindowFlags *)((*(u8 **)(script + 0x124)) + 0xc8))->enabled = !skip;
    SetMenuControlsVisibility((*(u8 **)(script + 0x124)), mode, first, last);
    if (!skip) {
      u8 *w = (*(u8 **)(script + 0x124));
      if (*(void **)(w + 0xd4)) {
        int bits = ((WindowFlags *)(w + 0xc8))->alternate ? 1 : 2;
        if (((WindowFlags *)(w + 0xc8))->primary)
          gScreens.main |= bits;
        else
          gScreens.sub |= bits;
      }
    }
  }
  u8 *w = (*(u8 **)(script + 0x124));
  if (w[0xc9])
    return 0;
  if (!open) {
    if (w && *(void **)(w + 0xd4)) {
      int bits = ((WindowFlags *)(w + 0xc8))->alternate ? 1 : 2;
      if (((WindowFlags *)(w + 0xc8))->primary)
        gScreens.main &= ~bits;
      else
        gScreens.sub &= ~bits;
      RestoreDisplaySettings((*(u8 **)(script + 0x124)));
    }
    {
      u8 *object = *(u8 **)(script + 8);
      if (object)
        object = DynamicCast(object, target_020c0544, target_020c27c8, -1);
      if (object) {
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
  script[0xd5] = 0;
  return 0;
}
