/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectScriptObjectAtPoint main_02048254_usa_SelectScriptObjectAtPoint
#define ResolveScriptVariableOperandS16 target_0204c84c
#define SetControlVisibility target_0200ea20
#define ClearScriptObjectSlot target_0204ca2c
#define ReadScriptBoolean target_0204c52c
#define ResolveScriptVariableOperandS32 target_0204ce94
#define ResolveScriptVariableOperandU8 target_0204c6d4
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
struct SlotFlags {
  u8 active : 1, b : 1, locked : 1, d : 1, e : 1, f : 1, reserved : 2;
};
struct ObjectFlags {
  u8 lo : 7, active : 1;
  u8 first : 1, inactive : 1;
};
extern "C" {
short ResolveScriptVariableOperandS16(u8 *, short *, const void *);
void SetControlVisibility(u8 *, int), ClearScriptObjectSlot(u8 *, int);
}
typedef u8 *(*Lookup)(u8 *, int, int);

extern "C" int SelectScriptObjectAtPoint(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  int slot = 0;
  short x = 0, y = 0;
  u8 id = 0, active = 0, wait = 0;
  ResolveScriptVariableOperandS32(script, &slot, command + 4);
  ResolveScriptVariableOperandS16(script, &x, command + 12);
  ResolveScriptVariableOperandS16(script, &y, command + 20);
  ResolveScriptVariableOperandU8(script, &id, command + 28);
  ReadScriptBoolean(script, &active, command + 36);
  ReadScriptBoolean(script, &wait, command + 44);
  if (slot < 0 || slot >= 4)
    return 1;
  if (id == 255)
    return 1;
  if (x == -1 && y == -1) {
    if (!(*(u8 **)(script + slot * 8 + 0x128)))
      return 0;
    (script + slot * 8)[0x12c] = id;
    (*(SlotFlags *)(script + 0x12d + slot * 8)).active = active;
    ((ObjectFlags *)((*(u8 **)(script + slot * 8 + 0x128)) + 0x20))->active =
        active;
    ((ObjectFlags *)((*(u8 **)(script + slot * 8 + 0x128)) + 0x20))->inactive =
        !active;
    return 1;
  }
  SetControlVisibility(script, 0);
  u8 *scene = *(u8 **)(script + 8);
  u8 *found = (*(Lookup **)scene)[15](scene, x, y);
  SetControlVisibility(script, 1);
  if (found && !(*(SlotFlags *)(script + 0x12d + slot * 8)).locked) {
    ClearScriptObjectSlot(script, slot);
    (*(u8 **)(script + slot * 8 + 0x128)) = found;
    (script + slot * 8)[0x12c] = id;
    (*(SlotFlags *)(script + 0x12d + slot * 8)).active = active;
    (*(SlotFlags *)(script + 0x12d + slot * 8)).b = 0;
    (*(SlotFlags *)(script + 0x12d + slot * 8)).d = 0;
    (*(SlotFlags *)(script + 0x12d + slot * 8)).locked = 0;
    (*(SlotFlags *)(script + 0x12d + slot * 8)).e = 0;
    (*(SlotFlags *)(script + 0x12d + slot * 8)).f = 0;
    ((ObjectFlags *)((*(u8 **)(script + slot * 8 + 0x128)) + 0x20))->active =
        active;
    ((ObjectFlags *)((*(u8 **)(script + slot * 8 + 0x128)) + 0x20))->inactive =
        !active;
    script[0xd5] = 0;
    return 1;
  }
  if (wait)
    script[0xd5] = 1;
  return 0;
}
