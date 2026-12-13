/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BranchOnSceneSelection main_0204a338_usa_BranchOnSceneSelection
#define CompareTrackPhrase target_021ebf30
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define ReadScriptBoolean target_0204c52c
#define DynamicCast target_020b6384
#define JumpToScriptLabel target_02034f04
#define gTutorialScript target_021cc990
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 target_020c27c8[];
int CompareTrackPhrase(u8 *, int, int);
}

extern "C" int BranchOnSceneSelection(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  u8 enabled = 1;
  u8 expected = 0;
  u8 option = 0;
  u8 label = 0;
  ResolveScriptVariableOperandU8(script, &option, command + 4);
  ReadScriptBoolean(script, &enabled, command + 12);
  ReadScriptBoolean(script, &expected, command + 20);
  ResolveScriptVariableOperandU8(script, &label, command + 28);
  if (label != 255) {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = DynamicCast(object, target_020c0544, target_020c27c8, -1);
    if (object && expected == CompareTrackPhrase(object, option, enabled)) {
      JumpToScriptLabel(gTutorialScript, label, 0);
      return 0;
    }
  }
  return 1;
}
