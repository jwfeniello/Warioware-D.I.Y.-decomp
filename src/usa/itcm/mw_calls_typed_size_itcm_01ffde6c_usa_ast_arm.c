/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PropagateObjectRuleFlags itcm_01ffde6c_usa_ast
/* NAMES END */
#include "wwdiy/microgame_engine.h"

/* The recursive call goes through the retail symbol. */
void target_01ffde6c(MicrogameRuntime *runtime, int object, int flagObject);

#define OBJECT MICROGAME_SHIFTED_OBJECT(base)

/* If `object` is attached to a parent, sets the parent's bit in
 * ruleFlags[flagObject] and continues with the parent's own parent, so
 * ruleFlags[i] ends up holding i and every object it hangs from. Stops at a
 * bit that is already set (attachment loops). */
void PropagateObjectRuleFlags(MicrogameRuntime *runtime, int object, int flagObject)
{
  int parent;
  u8 *base;
  unsigned short bit;
  base = MICROGAME_SHIFTED_BASE(runtime, object);
  if (OBJECT->active == 0)
  {
    return;
  }
  if (OBJECT->motion != MOTION_ATTACHED)
  {
    return;
  }
  parent = OBJECT->parent;
  bit = 1 << parent;
  if (runtime->ruleFlags[flagObject] & bit)
  {
    return;
  }
  runtime->ruleFlags[flagObject] |= bit;
  target_01ffde6c(runtime, parent, flagObject);
}
