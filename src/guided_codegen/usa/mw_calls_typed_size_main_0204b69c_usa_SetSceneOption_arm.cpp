/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneOption main_0204b69c_usa_SetSceneOption
#define ReadScriptBoolean target_0204c52c
#define SetUseLoadedGraphicsRecord target_021f5bf0
#define SetSoundPanelVisible target_021ebf10
#define DynamicCast target_020b6384
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 target_020c27f8[], target_020c27c8[];
void SetUseLoadedGraphicsRecord(u8 *, int), SetSoundPanelVisible(u8 *, int);
}

extern "C" int SetSceneOption(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  u8 value = 0;
  u8 first = 0;
  u8 second = 0;
  ReadScriptBoolean(script, &value, command + 4);
  ReadScriptBoolean(script, &first, command + 12);
  ReadScriptBoolean(script, &second, command + 20);
  u8 *object = *(u8 **)(script + 8);
  if (object)
    object = DynamicCast(object, target_020c0544, target_020c27f8, -1);
  if (object) {
    if (first)
      object[0x23e55] = value;
    else if (second)
      object[0x23e56] = value;
    else
      SetUseLoadedGraphicsRecord(object, value);
    return 1;
  }
  u8 *other = *(u8 **)(script + 8);
  if (other)
    other = DynamicCast(other, target_020c0544, target_020c27c8, -1);
  if (!other)
    return 1;
  SetSoundPanelVisible(other, value);
  return 1;
}
