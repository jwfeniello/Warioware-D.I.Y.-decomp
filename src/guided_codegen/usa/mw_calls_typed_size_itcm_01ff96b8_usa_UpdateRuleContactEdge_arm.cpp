/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRuleContactEdge itcm_01ff96b8_usa_UpdateRuleContactEdge
/* NAMES END */
#include "wwdiy/microgame.h"

// Records whether contact condition `condition` of `rule` holds now, and
// flags the tick on which the contact begins.
extern "C" void UpdateRuleContactEdge(MicrogameObject *object, int rule,
                                      int condition, unsigned status) {
  u8 *started = object->touchStarted[rule];
  started[condition] = 0;
  if (object->touching[rule][condition] != status) {
    object->touching[rule][condition] = status;
    if (object->touching[rule][condition])
      *(signed char *)(started + condition) = status;
  }
}
