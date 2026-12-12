/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneScriptParameters main_0204b790_usa_SetSceneScriptParameters
#define LoadSceneScriptTilemap target_0204f318
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define DynamicCast target_020b6384
#define ReadScriptBoolean target_0204c52c
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 target_020c2810[];
void LoadSceneScriptTilemap(u8 *, int, int, int);
}

extern "C" int SetSceneScriptParameters(u8 *script) {
  u8 *command;
  u8 *object = *(u8 **)(script + 8);
  if (object)
    object = DynamicCast(object, target_020c0544, target_020c2810, -1);
  if (object) {
    command = (u8 *)&target_021cc998;
    u8 enabled = 1, first = 0, second = 0;
    ReadScriptBoolean(script, &enabled, command + 4);
    ResolveScriptVariableOperandU8(script, &first, command + 12);
    ResolveScriptVariableOperandU8(script, &second, command + 20);
    LoadSceneScriptTilemap(object, enabled, first, second);
  }
  return 1;
}
