/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunMicrogameObjectRules itcm_01ffb374_usa_RunMicrogameObjectRules
/* NAMES END */
// One rule pass: test every object's rule triggers, then run the actions of
// the rules that fired, then check the win conditions.
#include "wwdiy/microgame.h"

#define CheckMicrogameRuleTriggers target_01ffb500
#define ExecuteMicrogameRuleActions target_01ffb8ac
#define EvaluateMicrogameWinConditions target_01ffc0bc
#define DrawMicrogameObjectFrame target_01ffdbdc
#define PropagateObjectRuleFlags target_01ffde6c
extern "C" {
int CheckMicrogameRuleTriggers(MicrogameRuntime *, int first, int object, int rule);
void ExecuteMicrogameRuleActions(MicrogameRuntime *, int object, int rule),
    EvaluateMicrogameWinConditions(MicrogameRuntime *),
    DrawMicrogameObjectFrame(MicrogameRuntime *, int object),
    PropagateObjectRuleFlags(MicrogameRuntime *, int object, int flagObject);
}

extern "C" void RunMicrogameObjectRules(MicrogameRuntime *runtime,
                                                          int tick) {
  // Sample all triggers before any object can change another object's switch.
  // Rule 0 holds the starting state and has no trigger.
  u8 triggered[15][6];
  for (int obj = 0; obj < 15; ++obj) {
    int rule;
    if (runtime->objects[obj].active) {
      for (rule = 1; rule < 6; ++rule)
        triggered[obj][rule] = CheckMicrogameRuleTriggers(runtime, tick, obj, rule);
      runtime->objects[obj].hitFlags = 0;
    }
  }
  runtime->wonThisTick = 0;
  runtime->lostThisTick = 0;
  runtime->screenTouched = 0;
  for (int i = 0; i < 15; ++i) {
    runtime->objects[i].previousSwitch = runtime->objects[i].switchOn;
    runtime->objects[i].tapped = 0;
    runtime->objects[i].reserved2 = 0;
  }
  if (!runtime->wasFrozen) {
    for (int obj = 0; obj < 15; ++obj) {
      if (!runtime->objects[obj].active)
        continue;
      for (int rule = 1; rule < 6; ++rule)
        if (triggered[obj][rule])
          ExecuteMicrogameRuleActions(runtime, obj, rule);
    }
  }
  EvaluateMicrogameWinConditions(runtime);
  for (int i = 0; i < 15; ++i)
    DrawMicrogameObjectFrame(runtime, i);
  for (int i = 0; i < 15; ++i)
    runtime->ruleFlags[i] = 1 << i;
  for (int i = 0; i < 15; ++i)
    PropagateObjectRuleFlags(runtime, i, i);
}
