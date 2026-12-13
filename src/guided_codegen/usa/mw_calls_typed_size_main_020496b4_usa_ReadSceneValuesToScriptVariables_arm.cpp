/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadSceneValuesToScriptVariables main_020496b4_usa_ReadSceneValuesToScriptVariables
#define DynamicCast target_020b6384
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define GetScriptVariableSlot target_02048db8
#define gTutorialScript target_021cc990
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 target_020c27f8[], target_020c27b0[];
}

extern "C" int ReadSceneValuesToScriptVariables(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = DynamicCast(object, target_020c0544, target_020c27f8, -1);
    if (object) {
      for (int i = 0; i < 4; i++) {
        u8 slot = 0;
        ResolveScriptVariableOperandU8(script, &slot, command + 4 + i * 8);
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
      object = DynamicCast(object, target_020c0544, target_020c27b0, -1);
    if (object) {
      for (int i = 0; i < 4; i++) {
        u8 slot = 0;
        ResolveScriptVariableOperandU8(script, &slot, command + 4 + i * 8);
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
