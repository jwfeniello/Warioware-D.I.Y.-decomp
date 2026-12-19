/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdIfStampSelected main_0204a1ec_usa_BranchOnSceneValue
#define gTypeInfoCGTGEditor target_020c27f8
#define CheckGraphicsSelectionBytes target_021f58e4
#define gScriptCommand target_021cc998
#define ReadScriptBoolean target_0204c52c
#define ReadScriptU8 target_0204c6d4
#define DynamicCast target_020b6384
#define gTypeInfoCDisplayObject target_020c0544
#define JumpToScriptLabel target_02034f04
#define gTutorialScript target_021cc990
/* NAMES END */
#include "generated/script_command.h"

extern "C" u8 gTypeInfoCGTGEditor[];
extern "C" int CheckGraphicsSelectionBytes(u8 *);

extern "C" int ScriptCmdIfStampSelected(u8 *script) {
  u8 *command = (u8 *)&gScriptCommand;
  u8 expected = 0, label = 0;
  ReadScriptBoolean(script, &expected, command + 4);
  ReadScriptU8(script, &label, command + 12);
  if (label != 255) {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = DynamicCast(object, gTypeInfoCDisplayObject, gTypeInfoCGTGEditor, -1);
    if (object && expected == CheckGraphicsSelectionBytes(object)) {
      JumpToScriptLabel(gTutorialScript, label, 0);
      return 0;
    }
  }
  return 1;
}
