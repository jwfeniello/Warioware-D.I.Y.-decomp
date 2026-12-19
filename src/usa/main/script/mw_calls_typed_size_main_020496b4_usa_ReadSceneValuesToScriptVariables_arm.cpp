/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdReadRect main_020496b4_usa_ReadSceneValuesToScriptVariables
#define gTypeInfoCGTGEditor target_020c27f8
#define gTypeInfoCGTCEditor target_020c27b0
#define DynamicCast target_020b6384
#define gTypeInfoCDisplayObject target_020c0544
#define ReadScriptU8 target_0204c6d4
#define GetScriptVariableSlot target_02048db8
#define gTutorialScript target_021cc990
#define gScriptCommand target_021cc998
/* NAMES END */
#include "generated/script_command.h"
extern "C" {
extern u8 gTypeInfoCGTGEditor[], gTypeInfoCGTCEditor[];
}

extern "C" int ScriptCmdReadRect(u8 *script) {
  u8 *command = (u8 *)&gScriptCommand;
  {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = DynamicCast(object, gTypeInfoCDisplayObject, gTypeInfoCGTGEditor, -1);
    if (object) {
      for (int i = 0; i < 4; i++) {
        u8 slot = 0;
        ReadScriptU8(script, &slot, command + 4 + i * 8);
        if (slot < 8) {
          ScriptValue *out = GetScriptVariableSlot(gTutorialScript, slot);
          if (out) {
            out->kind = 0;
            switch (i) {
            case 0:
              out->data.integer = *(int *)(object + 0x1dda0);
              break;
            case 1:
              out->data.integer = *(int *)(object + 0x1dda4);
              break;
            case 2:
              out->data.integer = *(int *)(object + 0x1dda8);
              break;
            case 3:
              out->data.integer = *(int *)(object + 0x1ddac);
              break;
            }
          }
        }
      }
    }
  }
  {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = DynamicCast(object, gTypeInfoCDisplayObject, gTypeInfoCGTCEditor, -1);
    if (object) {
      for (int i = 0; i < 4; i++) {
        u8 slot = 0;
        ReadScriptU8(script, &slot, command + 4 + i * 8);
        if (slot < 8) {
          ScriptValue *out = GetScriptVariableSlot(gTutorialScript, slot);
          if (out) {
            out->kind = 0;
            switch (i) {
            case 0:
              out->data.integer = *(short *)(object + 0x2b82e);
              break;
            case 1:
              out->data.integer = *(short *)(object + 0x2b830);
              break;
            case 2:
              out->data.integer = *(short *)(object + 0x2b832);
              break;
            case 3:
              out->data.integer = *(short *)(object + 0x2b834);
              break;
            }
          }
        }
      }
    }
  }
  return 1;
}
