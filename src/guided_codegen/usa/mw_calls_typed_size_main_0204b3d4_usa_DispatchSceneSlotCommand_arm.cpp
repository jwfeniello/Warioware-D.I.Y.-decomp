/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DispatchSceneSlotCommand main_0204b3d4_usa_DispatchSceneSlotCommand
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define DynamicCast target_020b6384
#define LoadTwoResources target_0200136c
#define LoadRecordBackground target_021f593c
#define LoadRecordAnimationFrames target_021f5a00
#define LoadSoundPatternPreview target_021ebe4c
#define LoadRecordFrame target_021f5b10
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 target_020c28cc[], target_020c27f8[], target_020c27c8[];
extern int target_020ba054[];
void LoadTwoResources(u8 *), LoadRecordBackground(u8 *, int),
    LoadRecordAnimationFrames(u8 *, int, int, int), LoadSoundPatternPreview(u8 *, int),
    LoadRecordFrame(u8 *, int, int, int, int);
}

extern "C" int DispatchSceneSlotCommand(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  u8 slot = 0, mode = 0, first = 0, second = 0;
  ResolveScriptVariableOperandU8(script, &slot, command + 4);
  ResolveScriptVariableOperandU8(script, &mode, command + 12);
  ResolveScriptVariableOperandU8(script, &first, command + 20);
  ResolveScriptVariableOperandU8(script, &second, command + 28);
  if (slot >= 3)
    return 1;
  if (mode >= 4)
    return 1;
  LoadTwoResources(target_020c28cc);
  switch (mode) {
  case 0: {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = DynamicCast(object, target_020c0544, target_020c27f8, -1);
    if (object)
      LoadRecordBackground(object, target_020ba054[slot]);
    break;
  }
  case 1: {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = DynamicCast(object, target_020c0544, target_020c27f8, -1);
    if (object)
      LoadRecordAnimationFrames(object, target_020ba054[slot], first, second);
    break;
  }
  case 2: {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = DynamicCast(object, target_020c0544, target_020c27c8, -1);
    if (object)
      LoadSoundPatternPreview(object, target_020ba054[slot]);
    break;
  }
  case 3: {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = DynamicCast(object, target_020c0544, target_020c27f8, -1);
    if (object)
      LoadRecordFrame(object, target_020ba054[slot], first, second, 0);
    break;
  }
  }
  return 0;
}
