/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForScriptConditions main_020475ac_usa_WaitForScriptConditions
#define ReadScriptBoolean target_0204c52c
#define gTouchInput target_020c97d8
#define gKeyInput target_020c975c
#define GetInputStateByte810 target_020059d8
#define GetInputStateByte811 target_020059e0
#define ResolveScriptVariableOperandS32 target_0204ce94
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 gTouchInput[];
extern int gKeyInput[];
int GetInputStateByte810(u8 *), GetInputStateByte811(u8 *);
}

extern "C" int WaitForScriptConditions(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  if (!script[0xd5])
    *(int *)(script + 12) = 0;
  script[0xd5] = 1;
  u8 result = 0, press = 0, release = 0, animation = 0;
  int frames = 0;
  ReadScriptBoolean(script, &result, command + 4);
  ReadScriptBoolean(script, &press, command + 12);
  ReadScriptBoolean(script, &release, command + 20);
  ReadScriptBoolean(script, &animation, command + 28);
  ResolveScriptVariableOperandS32(script, &frames, command + 36);
  if (press && !GetInputStateByte810(gTouchInput) && !(gKeyInput[1] & 1))
    return 0;
  if (release && !GetInputStateByte811(gTouchInput))
    return 0;
  if (animation && *(u8 **)(script + 0x118) &&
      *(int *)(*(u8 **)(script + 0x118) + 0xcc))
    return 0;
  if (*(int *)(script + 12) >= (frames << 12)) {
    script[0xd5] = 0;
    return result;
  }
  return 0;
}
