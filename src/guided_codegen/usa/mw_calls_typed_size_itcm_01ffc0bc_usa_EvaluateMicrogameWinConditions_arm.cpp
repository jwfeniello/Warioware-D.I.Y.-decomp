/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EvaluateMicrogameWinConditions itcm_01ffc0bc_usa_EvaluateMicrogameWinConditions
/* NAMES END */
// Wins the microgame once every condition of any one group holds (see
// WinCondition). Does nothing after the result is decided.
#include "wwdiy/microgame.h"

extern "C" void EvaluateMicrogameWinConditions(MicrogameRuntime *runtime) {
  if (runtime->won || runtime->lost)
    return;
  for (int group = 0; group < 6; ++group) {
    int pass = 1;
    for (int i = 0; i < 6; ++i) {
      int kind = runtime->winConditions[group][i].kind,
          object = runtime->winConditions[group][i].object;
      switch (kind) {
      case WIN_SWITCH_ON:
        if (object >= 0 && object < 15 && !runtime->objects[object].switchOn)
          pass = 0;
        break;
      case WIN_SWITCH_OFF:
        if (object >= 0 && object < 15 && runtime->objects[object].switchOn)
          pass = 0;
        break;
      default:
        // An empty first slot disables the entire group.
        if (!i)
          pass = 0;
        break;
      }
      if (!pass)
        break;
    }
    if (pass) {
      runtime->won = 1;
      runtime->wonThisTick = 1;
    }
  }
}
