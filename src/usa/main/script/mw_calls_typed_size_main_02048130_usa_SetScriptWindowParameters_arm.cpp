/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdMaskShape main_02048130_usa_SetScriptWindowParameters
#define ReadScriptU16 target_0204c790
#define gScriptCommand target_021cc998
#define ReadScriptU8 target_0204c6d4
/* NAMES END */
#include "wwdiy/script_commands.h"

/* Sets the half width and half height of the mask. */
static inline void setHalfSize(MenuMask *mask, unsigned short halfWidth, unsigned short halfHeight) {
  mask->halfWidth = halfWidth;
  mask->halfHeight = halfHeight;
}

/* SCRIPT_OP_MASK_SHAPE: sets the form of the spotlight. Operands: half width,
 * half height, corner radius, enum MaskShape; with a shape above 4 the radius
 * decides: a rectangle without one, else a circle. */
extern "C" int ScriptCmdMaskShape(EventProc *proc) {
  if (!proc->mask)
    return 1;
  u8 *command = (u8 *)&gScriptCommand;
  unsigned short halfWidth = 0, halfHeight = 0, radius = 0;
  u8 shape = MASK_SHAPE_ROUNDED_RECT;
  ReadScriptU16(proc, &halfWidth, SCRIPT_OPERAND(command, 0));
  ReadScriptU16(proc, &halfHeight, SCRIPT_OPERAND(command, 1));
  ReadScriptU16(proc, &radius, SCRIPT_OPERAND(command, 2));
  ReadScriptU8(proc, &shape, SCRIPT_OPERAND(command, 3));
  if (shape < MASK_SHAPE_NONE + 1)
    proc->mask->shape = shape;
  else if (!radius)
    proc->mask->shape = MASK_SHAPE_RECT;
  else
    proc->mask->shape = MASK_SHAPE_CIRCLE;
  setHalfSize(proc->mask, halfWidth, halfHeight);
  proc->mask->radius = radius;
  return 1;
}
